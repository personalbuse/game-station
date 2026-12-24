use controller_bridge::Bridge;
use std::{env, io, net::{IpAddr,Ipv4Addr,SocketAddr}, path::PathBuf};
use tokio::{net::TcpListener, signal};
fn port(key: &str, default: u16) -> io::Result<u16> {
    match env::var(key) {
        Ok(s) => s.parse().map_err(io::Error::other),
        Err(_) => Ok(default),
    }
}

fn ipv4_addresses()->Vec<IpAddr>{
    let mut ips=vec![IpAddr::V4(Ipv4Addr::LOCALHOST)];
    unsafe{
        let mut list=std::ptr::null_mut();
        if libc::getifaddrs(&mut list)==0{
            let mut p=list;
            while !p.is_null(){
                let iface=&*p;
                if !iface.ifa_addr.is_null() && (*iface.ifa_addr).sa_family as i32==libc::AF_INET && iface.ifa_flags & libc::IFF_UP as u32!=0{
                    let addr=*(iface.ifa_addr as *const libc::sockaddr_in);
                    let ip=IpAddr::V4(Ipv4Addr::from(addr.sin_addr.s_addr.to_ne_bytes()));
                    if !ip.is_unspecified() && !ips.contains(&ip){ips.push(ip)}
                }
                p=iface.ifa_next;
            }
            libc::freeifaddrs(list);
        }
    }
    ips
}

#[tokio::main]
async fn main() -> io::Result<()> {
    let root = env::current_dir()?.canonicalize()?;
    if !root.join("assets/frontend_bg.wasm").is_file() || !root.join("bin/native-runner").is_file(){
        return Err(io::Error::other("Ejecuta ./build.sh desde Game-Station"));
    }
    if !root.join("bin/mupen64plus-runner").is_file() {
        eprintln!("Mupen64Plus no está compilado; ejecuta ./build.sh. Gopher64 sigue disponible.");
    }
    if !root.join("bin/libretro-runner").is_file() {
        eprintln!("libretro-runner no está compilado; ejecuta ./build.sh para usar NES, GBA y el resto de consolas.");
    }
    let missing_cores: Vec<_> = emulator_api::REGISTRY
        .iter()
        .filter(|core| core.playable)
        .filter_map(|core| core.library.map(|lib| (core.name, lib)))
        .filter(|(_, lib)| !root.join("bin/cores").join(lib).is_file())
        .collect();
    if !missing_cores.is_empty() {
        let names: Vec<String> = missing_cores
            .iter()
            .map(|(name, _)| name.to_string())
            .collect();
        eprintln!(
            "Faltan núcleos libretro ({}); ejecuta sh scripts/install-cores.sh.",
            names.join(", ")
        );
    }
    let _ = std::fs::create_dir_all(root.join("bios"));
    let controller = env::var_os("CONTROLLER_DIR").map(PathBuf::from)
        .unwrap_or_else(|| root.join("../controller"));
    if !controller.join(".venv/bin/python").is_file(){
        eprintln!("Controller no disponible. Se puede usar teclado o mando USB/Bluetooth.");
    }
    let bridge = Bridge::new(controller, root.join("config"), port("PHONE_PORT", 8081)?);
    let host:IpAddr=env::var("STATION_HOST").unwrap_or_else(|_|"0.0.0.0".into()).parse().map_err(io::Error::other)?;
    let listener = TcpListener::bind(SocketAddr::new(host,port("STATION_PORT",8787)?)).await?;
    let addr = listener.local_addr()?;
    let mut local=if host.is_unspecified(){ipv4_addresses()} else{vec![host]};
    if host.is_loopback()&&!local.contains(&IpAddr::V4(Ipv4Addr::LOCALHOST)){local.push(IpAddr::V4(Ipv4Addr::LOCALHOST))}
    let mut hosts:Vec<String>=local.iter().map(|ip|SocketAddr::new(*ip,addr.port()).to_string()).collect();
    if host.is_unspecified()||host.is_loopback(){hosts.push(format!("localhost:{}",addr.port()));}
    if let Ok(extra)=env::var("STATION_ALLOWED_HOSTS"){
        hosts.extend(extra.split(',').map(str::trim).filter(|s|!s.is_empty()).map(str::to_owned));
    }
    let sessions=server::SessionManager::new(root.clone(),bridge.clone());
    let app=server::router_with_sessions(root,bridge.clone(),addr.port(),hosts,sessions.clone())?;
    println!("Game-Station  http://{}",SocketAddr::new(local[0],addr.port()));
    for ip in &local[1..]{eprintln!("LAN  http://{}",SocketAddr::new(*ip,addr.port()));}
    let mut terminate=signal::unix::signal(signal::unix::SignalKind::terminate())?;
    let result=tokio::select!{
        res=axum::serve(listener,app.into_make_service_with_connect_info::<SocketAddr>())=>res,
        res=signal::ctrl_c()=>res,
        _=terminate.recv()=>Ok(()),
    };
    sessions.shutdown().await;
    bridge.stop().await;
    result
}
