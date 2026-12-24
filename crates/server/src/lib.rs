mod archive;
mod library;
mod session;
use axum::{
    Json, Router,
    body::Bytes,
    extract::{ConnectInfo, DefaultBodyLimit, Path, Request, State},
    http::{HeaderMap, Method, StatusCode},
    middleware::{self, Next},
    response::{
        IntoResponse, Response,
        sse::{Event, KeepAlive, Sse},
    },
    routing::{get, post},
};
use controller_bridge::Bridge;
use library::Library;
use serde_json::{Value, json};
pub use session::SessionManager;
use std::{
    convert::Infallible,
    io,
    net::SocketAddr,
    path::PathBuf,
    sync::{
        Arc, Mutex,
        atomic::{AtomicBool, Ordering},
    },
};
use tokio_stream::{StreamExt, wrappers::WatchStream};

#[derive(Debug)]
enum Error {
    Invalid,
    Bad(String),
    Missing,
    Controller(String),
    Io(io::Error),
}
type Result<T> = std::result::Result<T, Error>;
impl From<io::Error> for Error {
    fn from(err: io::Error) -> Self {
        if err.kind() == io::ErrorKind::NotFound {
            Self::Missing
        } else {
            Self::Io(err)
        }
    }
}
impl IntoResponse for Error {
    fn into_response(self) -> Response {
        match self {
            Error::Controller(reason) => (StatusCode::SERVICE_UNAVAILABLE, reason),
            Error::Invalid => (
                StatusCode::BAD_REQUEST,
                "Archivo o parámetro no válido".to_string(),
            ),
            Error::Bad(reason) => (StatusCode::BAD_REQUEST, reason),
            Error::Missing => (
                StatusCode::NOT_FOUND,
                "No se encontró el recurso".to_string(),
            ),
            Error::Io(e) => {
                eprintln!("{e}");
                (
                    StatusCode::INTERNAL_SERVER_ERROR,
                    "Error de lectura o escritura".to_string(),
                )
            }
        }
        .into_response()
    }
}
#[derive(Clone)]
struct App {
    library: Arc<Mutex<Library>>,
    bridge: Bridge,
    root: PathBuf,
    sessions: SessionManager,
    catalog: tokio::sync::watch::Sender<u64>,
    lan_host: Option<String>,
    covers_started: Arc<AtomicBool>,
}
impl App {
    async fn run<T: Send + 'static>(
        &self,
        f: impl FnOnce(&mut Library) -> Result<T> + Send + 'static,
    ) -> Result<T> {
        let lib = self.library.clone();
        tokio::task::spawn_blocking(move || {
            let mut library = lib
                .lock()
                .map_err(|_| io::Error::other("Library lock poisoned"))?;
            f(&mut library)
        })
        .await
        .map_err(io::Error::other)?
    }
}
#[derive(Clone)]
struct AllowedHosts {
    hosts: Vec<String>,
}
async fn guard(State(allowed): State<AllowedHosts>, req: Request, next: Next) -> Response {
    let h = req.headers();
    let Some(host) = h.get("host").and_then(|v| v.to_str().ok()) else {
        return StatusCode::FORBIDDEN.into_response();
    };
    let expected = format!("http://{host}");
    let https = format!("https://{host}");
    let origin = h.get("origin").and_then(|v| v.to_str().ok());
    let path = req.uri().path();
    let private_files = path.starts_with("/api/rom/")
        || path.starts_with("/api/save/")
        || path.starts_with("/assets/core/");
    let local = req
        .extensions()
        .get::<ConnectInfo<SocketAddr>>()
        .is_none_or(|info| info.0.ip().is_loopback());
    if !allowed.hosts.iter().any(|v| v.eq_ignore_ascii_case(host))
        || h.get("sec-fetch-site")
            .is_some_and(|v| v != "same-origin" && v != "none")
        || origin.is_some_and(|v| v != expected && v != https)
        || ((!matches!(*req.method(), Method::GET | Method::HEAD) || path == "/api/stream")
            && origin.is_none())
        || (private_files && !local)
    {
        return StatusCode::FORBIDDEN.into_response();
    }
    let mut response = next.run(req).await;
    for (header, value) in [
        ("cross-origin-resource-policy", "same-origin"),
        ("x-content-type-options", "nosniff"),
        (
            "content-security-policy",
            "default-src 'self'; script-src 'self' 'wasm-unsafe-eval'; img-src 'self' data: blob:; connect-src 'self' ws: wss:; style-src 'self' 'unsafe-inline'; frame-ancestors 'none'; base-uri 'none'; object-src 'none'",
        ),
    ] {
        response
            .headers_mut()
            .insert(header, value.parse().unwrap());
    }
    if !response.headers().contains_key("cache-control") {
        response
            .headers_mut()
            .insert("cache-control", "no-store".parse().unwrap());
    }
    response
}
pub fn router(root: PathBuf, bridge: Bridge, port: u16) -> io::Result<Router> {
    let sessions = SessionManager::new(root.clone(), bridge.clone());
    router_with_sessions(
        root,
        bridge,
        port,
        vec![format!("127.0.0.1:{port}"), format!("localhost:{port}")],
        sessions,
    )
}
pub fn router_with_sessions(
    root: PathBuf,
    bridge: Bridge,
    _port: u16,
    hosts: Vec<String>,
    sessions: SessionManager,
) -> io::Result<Router> {
    let app = App {
        library: Arc::new(Mutex::new(Library::new(&root)?)),
        catalog: tokio::sync::watch::channel(0).0,
        lan_host: hosts
            .iter()
            .find(|h| h.parse::<SocketAddr>().is_ok_and(|a| !a.ip().is_loopback()))
            .cloned(),
        bridge,
        root,
        sessions,
        covers_started: Arc::new(AtomicBool::new(false)),
    };
    Ok(Router::new()
        .route(
            "/",
            get(|| async { axum::response::Html(include_str!("../../../assets/index.html")) }),
        )
        .route(
            "/importar",
            get(|| async { axum::response::Html(include_str!("../../../assets/index.html")) }),
        )
        .route(
            "/basico",
            get(|| async { axum::response::Html(include_str!("../../../assets/basico.html")) }),
        )
        .route("/api/import-qr", get(import_qr))
        .route("/api/catalog-events", get(catalog_events))
        .route("/assets/{file}", get(asset))
        .route("/assets/core/{file}", get(core_asset))
        .route("/api/games", get(list))
        .route("/api/covers/refresh", post(refresh_covers))
        .route("/api/settings", get(get_settings).put(put_settings))
        .route(
            "/api/import/{name}",
            post(import).layer(DefaultBodyLimit::disable()),
        )
        .route(
            "/api/import-archive/{name}",
            post(import_archive).layer(DefaultBodyLimit::disable()),
        )
        .route("/api/rom/{id}", get(rom))
        .route(
            "/api/cover/{id}",
            get(cover).put(upload_cover).delete(delete_cover).layer(DefaultBodyLimit::max(8 * 1024 * 1024)),
        )
        .route(
            "/api/save/{id}/{slot}",
            get(load)
                .put(save)
                .layer(DefaultBodyLimit::max(library::SAVE_MAX)),
        )
        .route("/api/phones", get(phones).post(connect).delete(disconnect))
        .route("/api/inputs", get(events))
        .merge(session::router())
        .with_state(app)
        .layer(middleware::from_fn_with_state(
            AllowedHosts { hosts },
            guard,
        )))
}
async fn asset(
    State(app): State<App>,
    Path(file): Path<String>,
    headers: HeaderMap,
) -> Result<Response> {
    let kind = match file.as_str() {
        "frontend.js" | "start.js" | "navigation.js" | "detect.js" | "basico-config.js" | "basico.js" => "text/javascript",
        "frontend_bg.wasm" => "application/wasm",
        "station.css" | "basico.css" => "text/css",
        _ => return Err(Error::Missing),
    };
    let path = app.root.join("assets").join(&file);
    let accepts_gzip = headers
        .get("accept-encoding")
        .and_then(|h| h.to_str().ok())
        .is_some_and(|value| {
            value.split(',').any(|item| {
                let mut parts = item.trim().split(';');
                parts.next().is_some_and(|n| n.trim() == "gzip")
                    && parts.all(|p| {
                        p.trim()
                            .strip_prefix("q=")
                            .is_none_or(|q| q.parse::<f32>().is_ok_and(|q| q > 0.))
                    })
            })
        });
    let compressed = if accepts_gzip {
        tokio::fs::read(app.root.join("assets").join(format!("{file}.gz")))
            .await
            .ok()
    } else {
        None
    };
    let (bytes, gzip) = match compressed {
        Some(bytes) => (bytes, true),
        None => (tokio::fs::read(path).await?, false),
    };
    use sha2::{Digest, Sha256};
    let etag = format!("\"{:x}\"", Sha256::digest(&bytes));
    let unchanged = headers
        .get("if-none-match")
        .and_then(|h| h.to_str().ok())
        .is_some_and(|v| {
            v.split(',')
                .any(|tag| tag.trim() == etag || tag.trim() == "*")
        });
    let mut response = if unchanged {
        StatusCode::NOT_MODIFIED.into_response()
    } else {
        bytes.into_response()
    };
    let h = response.headers_mut();
    h.insert("etag", etag.parse().unwrap());
    h.insert(
        "cache-control",
        "public, max-age=0, must-revalidate".parse().unwrap(),
    );
    h.insert("vary", "Accept-Encoding".parse().unwrap());
    h.insert("content-type", kind.parse().unwrap());
    if gzip {
        h.insert("content-encoding", "gzip".parse().unwrap());
    }
    Ok(response)
}
async fn core_asset(State(app): State<App>, Path(file): Path<String>) -> Result<impl IntoResponse> {
    let kind = match file.as_str() {
        "gopher64_core.js" => "text/javascript",
        "gopher64_core_bg.wasm" => "application/wasm",
        _ => return Err(Error::Missing),
    };
    Ok((
        [("content-type", kind)],
        tokio::fs::read(app.root.join("assets/core").join(file)).await?,
    ))
}
async fn list(State(app): State<App>) -> Result<Json<Vec<library::Game>>> {
    let games = app.run(Library::scan).await?;
    let auto = app.run(|l| Ok(l.settings().auto_covers)).await.unwrap_or(true);
    if auto && !app.covers_started.swap(true, Ordering::AcqRel) {
        spawn_cover_fetch(app.clone(), Vec::new(), false);
    }
    Ok(Json(games))
}
fn spawn_cover_fetch(app: App, ids: Vec<String>, force: bool) {
    let script = app.root.join("scripts/fetch_covers.py");
    if !script.is_file() {
        return;
    }
    tokio::spawn(async move {
        let mut command = tokio::process::Command::new(
            std::env::var_os("PYTHON").unwrap_or_else(|| "python3".into()),
        );
        command
            .arg(&script)
            .arg("--root")
            .arg(&app.root)
            .stdin(std::process::Stdio::null())
            .stdout(std::process::Stdio::piped())
            .stderr(std::process::Stdio::null());
        if !ids.is_empty() {
            command.arg("--only").arg(ids.join(","));
        }
        if force {
            command.arg("--force");
        }
        match command.output().await {
            Ok(output) if output.status.success() => {
                let text = String::from_utf8_lossy(&output.stdout);
                let changed = text
                    .lines()
                    .find_map(|line| line.strip_prefix("COVERS "))
                    .and_then(|rest| rest.split_whitespace().next())
                    .and_then(|n| n.parse::<u32>().ok())
                    .unwrap_or(0);
                if changed > 0 {
                    app.catalog.send_modify(|revision| *revision += 1);
                }
            }
            Ok(output) => eprintln!("Buscador de portadas terminó con {}", output.status),
            Err(error) => eprintln!("No se pudo iniciar el buscador de portadas: {error}"),
        }
    });
}
async fn refresh_covers(State(app): State<App>) -> Result<Json<Value>> {
    // Force a fresh lookup for all games; the catalog event refreshes the UI.
    let _ = app.run(Library::scan).await?;
    spawn_cover_fetch(app, Vec::new(), true);
    Ok(Json(json!({"started":true})))
}
async fn get_settings(State(app): State<App>) -> Result<Json<library::Settings>> {
    app.run(|library| Ok(library.settings())).await.map(Json)
}
async fn put_settings(
    State(app): State<App>,
    Json(next): Json<library::Settings>,
) -> Result<Json<library::Settings>> {
    app.run(move |library| library.save_settings(next))
        .await
        .map(Json)
}
/// Stream an upload to a private temp file beside the library so large disc
/// images or archives never have to fit in memory.
async fn stream_to_temp(
    app: &App,
    ext: &str,
    max: usize,
    body: axum::body::Body,
) -> Result<tempfile::NamedTempFile> {
    use std::io::Write as _;
    let mut temp = tempfile::Builder::new()
        .prefix(".upload-")
        .suffix(&format!(".{ext}"))
        .tempfile_in(app.root.join("ROMS"))?;
    let mut stream = body.into_data_stream();
    let mut size = 0usize;
    while let Some(chunk) = stream.next().await {
        let chunk = chunk.map_err(|_| Error::Invalid)?;
        size = size.checked_add(chunk.len()).ok_or(Error::Invalid)?;
        if size > max {
            return Err(Error::Invalid);
        }
        temp.write_all(&chunk).map_err(Error::Io)?;
    }
    temp.as_file().sync_all().map_err(Error::Io)?;
    Ok(temp)
}
async fn import(
    State(app): State<App>,
    Path(name): Path<String>,
    body: axum::body::Body,
) -> Result<Json<Value>> {
    let max = library::max_upload(&name).ok_or(Error::Invalid)?;
    let ext = std::path::Path::new(&name)
        .extension()
        .and_then(|e| e.to_str())
        .unwrap_or("rom");
    let temp = stream_to_temp(&app, ext, max, body).await?;
    let size = temp.as_file().metadata().map_err(Error::Io)?.len() as usize;
    let name_for_lib = name.clone();
    let path = temp.path().to_path_buf();
    let (game, duplicate) = app
        .run(move |l| l.import_file(name_for_lib, &path, size))
        .await?;
    drop(temp);
    if !duplicate {
        app.catalog.send_modify(|revision| *revision += 1);
        spawn_cover_fetch(app.clone(), vec![game.id.clone()], false);
    }
    Ok(Json(json!({"game":game,"duplicate":duplicate})))
}
async fn import_archive(
    State(app): State<App>,
    Path(name): Path<String>,
    body: axum::body::Body,
) -> Result<Json<library::ImportReport>> {
    if !name.to_ascii_lowercase().ends_with(".zip")
        || name.contains(['/', '\\', '\0'])
        || name.len() > 180
        || name.trim().is_empty()
    {
        return Err(Error::Invalid);
    }
    let temp = stream_to_temp(
        &app,
        "zip",
        archive::MAX_ARCHIVE_BYTES as usize,
        body,
    )
    .await?;
    let staging = tempfile::Builder::new()
        .prefix(".archive-")
        .tempdir_in(app.root.join("ROMS"))?;
    let zip_path = temp.path().to_path_buf();
    let staging_path = staging.path().to_path_buf();
    let files = tokio::task::spawn_blocking(move || {
        let allowed = archive::archive_extensions();
        archive::extract_zip(&zip_path, &staging_path, &allowed)
    })
    .await
    .map_err(io::Error::other)?
    .map_err(Error::Bad)?;
    let staging_for_import = staging.path().to_path_buf();
    let report = app
        .run(move |library| Ok(library.import_archive(&staging_for_import, &files)))
        .await?;
    drop(temp);
    drop(staging);
    if !report.imported.is_empty() {
        app.catalog.send_modify(|revision| *revision += 1);
        let ids: Vec<String> = report.imported.iter().map(|g| g.id.clone()).collect();
        spawn_cover_fetch(app.clone(), ids, false);
    }
    Ok(Json(report))
}
async fn catalog_events(State(app): State<App>) -> impl IntoResponse {
    Sse::new(
        WatchStream::new(app.catalog.subscribe())
            .map(|revision| Ok::<_, Infallible>(Event::default().data(revision.to_string()))),
    )
    .keep_alive(KeepAlive::default())
}

async fn import_qr(State(app): State<App>, headers: HeaderMap) -> Result<impl IntoResponse> {
    let host = headers
        .get("host")
        .and_then(|v| v.to_str().ok())
        .ok_or(Error::Invalid)?;
    let authority = host
        .parse::<axum::http::uri::Authority>()
        .map_err(|_| Error::Invalid)?;
    let local = authority.host().eq_ignore_ascii_case("localhost")
        || host
            .parse::<SocketAddr>()
            .is_ok_and(|a| a.ip().is_loopback());
    let host = if local {
        app.lan_host.as_deref().unwrap_or(host)
    } else {
        host
    };
    let qr = qrcode::QrCode::new(format!("http://{host}/importar")).map_err(|_| Error::Invalid)?;
    Ok((
        [("content-type", "image/svg+xml")],
        qr.render::<qrcode::render::svg::Color>()
            .min_dimensions(360, 360)
            .build(),
    ))
}
async fn rom(State(app): State<App>, Path(id): Path<String>) -> Result<Vec<u8>> {
    app.run(move |l| l.rom(&id)).await
}
async fn cover(State(app): State<App>, Path(id): Path<String>) -> Result<Response> {
    use sha2::{Digest, Sha256};
    let (bytes, mime) = app.run(move |l| l.cover(&id)).await?;
    let etag = format!("\"{:x}\"", Sha256::digest(&bytes));
    Ok((
        [
            ("content-type", mime),
            ("etag", etag.as_str()),
            ("cache-control", "no-cache"),
        ],
        bytes,
    )
        .into_response())
}
async fn upload_cover(
    State(app): State<App>,
    Path(id): Path<String>,
    data: Bytes,
) -> Result<Json<Value>> {
    let cover_id = id.clone();
    app.run(move |l| {
        l.scan()?;
        l.set_cover(&cover_id, &data)
    })
    .await?;
    app.catalog.send_modify(|revision| *revision += 1);
    Ok(Json(json!({"cover":true})))
}
async fn delete_cover(State(app): State<App>, Path(id): Path<String>) -> Result<StatusCode> {
    let cover_id = id.clone();
    app.run(move |l| {
        l.scan()?;
        l.remove_cover(&cover_id)
    })
    .await?;
    app.catalog.send_modify(|revision| *revision += 1);
    Ok(StatusCode::NO_CONTENT)
}
async fn load(State(app): State<App>, Path((id, slot)): Path<(String, String)>) -> Result<Vec<u8>> {
    app.run(move |l| l.load(&id, &slot)).await
}
async fn save(
    State(app): State<App>,
    Path((id, slot)): Path<(String, String)>,
    data: Bytes,
) -> Result<StatusCode> {
    app.run(move |l| l.save(&id, &slot, &data)).await?;
    Ok(StatusCode::NO_CONTENT)
}
async fn phones(State(app): State<App>) -> Json<Value> {
    Json(app.bridge.subscribe().borrow().clone())
}
async fn connect(state: State<App>, headers: HeaderMap) -> Result<Json<Value>> {
    let ip = headers
        .get("host")
        .and_then(|value| value.to_str().ok())
        .and_then(|host| host.parse::<axum::http::uri::Authority>().ok())
        .and_then(|authority| authority.host().parse::<std::net::Ipv4Addr>().ok());
    state
        .bridge
        .start_with_address(ip)
        .await
        .map_err(|err| Error::Controller(format!("No se pudo iniciar Controller. {err}")))?;
    let status = state.sessions.status();
    let profile = if status.active {
        if let Some(id) = status.game_id {
            state
                .run(move |library| {
                    Ok::<_, Error>(
                        library
                            .game(&id)
                            .map(|game| session::phone_profile(game.system, &game.name))
                            .unwrap_or("Game-Station"),
                    )
                })
                .await
                .unwrap_or("Game-Station")
        } else {
            "Game-Station"
        }
    } else {
        "Game-Station"
    };
    let _ = state.bridge.set_profile(profile).await;
    Ok(phones(state).await)
}
async fn disconnect(State(app): State<App>) -> StatusCode {
    app.bridge.stop().await;
    StatusCode::NO_CONTENT
}
async fn events(State(app): State<App>) -> impl IntoResponse {
    Sse::new(
        WatchStream::new(app.bridge.subscribe()).map(|mut snapshot| {
            if let Some(map) = snapshot.as_object_mut() {
                map.remove("qr");
            }
            Ok::<_, Infallible>(Event::default().data(snapshot.to_string()))
        }),
    )
    .keep_alive(KeepAlive::default())
}
