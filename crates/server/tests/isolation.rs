use axum::{
    body::{Body, to_bytes},
    http::{Request, StatusCode},
};
use controller_bridge::Bridge;
use tower::ServiceExt;

#[tokio::test]
async fn host_only_and_save_roundtrip() {
    let dir = tempfile::tempdir().unwrap();
    let bridge = Bridge::new("unused".into(), dir.path().join("config"), 0);
    let app = server::router(dir.path().into(), bridge, 8787).unwrap();
    const HOST: &str = "127.0.0.1:8787";
    const ORIGIN: &str = "http://127.0.0.1:8787";
    let req = |method: &str, url: &str| {
        Request::builder()
            .method(method)
            .uri(url)
            .header("host", HOST)
    };
    for r in [
        Request::builder()
            .uri("/api/games")
            .header("host", "evil.test:8787"),
        req("GET", "/api/games").header("sec-fetch-site", "same-site"),
        req("GET", "/api/inputs").header("origin", "null"),
        req("POST", "/api/phones"),
        req("POST", "/api/import/x.z64").header("origin", "http://localhost:8081"),
    ] {
        let result = app
            .clone()
            .oneshot(r.body(Body::empty()).unwrap())
            .await
            .unwrap();
        assert_eq!(result.status(), StatusCode::FORBIDDEN);
    }
    let mut bytes = vec![0u8; 4096];
    bytes[..4].copy_from_slice(&[128, 55, 18, 64]);
    let imported = app
        .clone()
        .oneshot(
            req("POST", "/api/import/rom.z64")
                .header("origin", ORIGIN)
                .body(Body::from(bytes))
                .unwrap(),
        )
        .await
        .unwrap();
    assert_eq!(imported.status(), 200);
    assert!(
        !imported
            .headers()
            .contains_key("cross-origin-embedder-policy")
    );
    let json: serde_json::Value =
        serde_json::from_slice(&to_bytes(imported.into_body(), 4096).await.unwrap()).unwrap();
    let id = json["game"]["id"].as_str().unwrap();
    let save = format!("/api/save/{id}/battery");
    let result = app
        .clone()
        .oneshot(
            req("PUT", &save)
                .header("origin", ORIGIN)
                .body(Body::from("abc"))
                .unwrap(),
        )
        .await
        .unwrap();
    assert_eq!(result.status(), 204);
    for path in [&save, &format!("/api/rom/{id}")] {
        let res = app
            .clone()
            .oneshot(
                req("GET", path)
                    .header("origin", "http://127.0.0.1:8081")
                    .body(Body::empty())
                    .unwrap(),
            )
            .await
            .unwrap();
        assert_eq!(res.status(), 403);
    }
    let res = app
        .oneshot(req("GET", &save).body(Body::empty()).unwrap())
        .await
        .unwrap();
    assert_eq!(to_bytes(res.into_body(), 10).await.unwrap(), "abc");
}

#[tokio::test]
async fn lan_origin_and_private_data() {
    use axum::extract::ConnectInfo;
    use std::net::SocketAddr;
    let dir = tempfile::tempdir().unwrap();
    let bridge = Bridge::new("unused".into(), dir.path().join("config"), 0);
    let manager = server::SessionManager::new(dir.path().into(), bridge.clone());
    let app = server::router_with_sessions(
        dir.path().into(),
        bridge,
        8787,
        vec!["192.168.1.5:8787".into()],
        manager,
    )
    .unwrap();
    for (path, origin, code) in [
        ("/api/games", "http://192.168.1.5:8787", 200),
        ("/api/games", "http://malicious.test", 403),
        ("/api/rom/test", "http://192.168.1.5:8787", 403),
        ("/api/save/test/battery", "http://192.168.1.5:8787", 403),
        (
            "/assets/core/gopher64_core_bg.wasm",
            "http://192.168.1.5:8787",
            403,
        ),
    ] {
        let request = Request::builder()
            .uri(path)
            .header("host", "192.168.1.5:8787")
            .header("origin", origin)
            .extension(ConnectInfo(
                "192.168.1.9:12345".parse::<SocketAddr>().unwrap(),
            ))
            .body(Body::empty())
            .unwrap();
        assert_eq!(
            app.clone()
                .oneshot(request)
                .await
                .unwrap()
                .status()
                .as_u16(),
            code
        );
    }
}
