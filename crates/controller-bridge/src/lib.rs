//! Own exactly one external Controller process per bridge. Only its stdin,
//! stdout and process handle are used for supervision, never a PID file.
use serde_json::{Value, json};
use std::{io, path::PathBuf, process::Stdio, sync::Arc, time::Duration};
use tokio::{
    io::{AsyncBufReadExt, AsyncWriteExt, BufReader, Lines},
    process::{Child, ChildStdin, ChildStdout, Command},
    sync::{Mutex, mpsc, oneshot, watch},
    task::JoinHandle,
    time::timeout,
};

#[derive(Clone)]
pub struct Bridge {
    controller: PathBuf,
    config_dir: PathBuf,
    port: u16,
    state: watch::Sender<Value>,
    process: Arc<Mutex<Option<Session>>>,
}

struct Session {
    shutdown: oneshot::Sender<()>,
    reader: JoinHandle<()>,
    commands: mpsc::UnboundedSender<String>,
}

fn offline() -> Value {
    json!({
        "running":false, "address":"", "connected":[false,false,false,false],
        "controls":[[],[],[],[]], "qr":["","","",""],
        "home_request":0, "escape_request":0
    })
}

impl Bridge {
    /// Pass port zero for an automatically allocated port.
    pub fn new(controller: PathBuf, config_dir: PathBuf, port: u16) -> Self {
        Self {
            controller,
            config_dir,
            port,
            state: watch::channel(offline()).0,
            process: Arc::default(),
        }
    }

    /// Always contains the current full state, including four QR data URIs.
    /// Strip qr before streaming frequent input updates to the browser.
    pub fn subscribe(&self) -> watch::Receiver<Value> {
        self.state.subscribe()
    }

    pub async fn start(&self) -> io::Result<()> {
        self.start_with_address(None).await
    }

    pub async fn start_with_address(&self, address: Option<std::net::Ipv4Addr>) -> io::Result<()> {
        let mut guard = self.process.lock().await;
        if let Some(session) = guard.as_ref() {
            if !session.reader.is_finished() && self.state.borrow()["running"] == true {
                return Ok(());
            }
        }
        if let Some(session) = guard.as_mut() {
            let _ = (&mut session.reader).await;
            *guard = None;
        }
        let root = self.controller.canonicalize().map_err(|err| {
            io::Error::new(
                err.kind(),
                format!("Directorio de Controller no disponible: {err}"),
            )
        })?;
        // -I isolates Python's module path and -B prevents bytecode writes
        // in Controller. Embed the adapter for relocation of the binary.
        let mut command = Command::new(root.join(".venv/bin/python"));
        if let Some(address) = address.filter(|ip| !ip.is_loopback() && !ip.is_unspecified()) {
            if std::env::var_os("MANDOS_IP").is_none() {
                command.env("MANDOS_IP", address.to_string());
            }
        }
        let mut child = command
            .args(["-IBu", "-c", include_str!("../adapter.py")])
            .arg(root)
            .arg(&self.config_dir)
            .arg(self.port.to_string())
            .arg(include_str!("../phone-menu.js"))
            .stdin(Stdio::piped())
            .stdout(Stdio::piped())
            .kill_on_drop(true)
            .spawn()?;
        let mut lines = BufReader::new(child.stdout.take().unwrap()).lines();
        // Python/uvicorn startup can take several seconds on a loaded host.
        let first = timeout(Duration::from_secs(30), lines.next_line())
            .await??
            .ok_or_else(|| io::Error::other("Controller exited before reporting readiness"))?;
        let snapshot: Value = serde_json::from_str(&first)?;
        if let Some(reason) = snapshot["error"].as_str() {
            return Err(io::Error::other(reason.to_owned()));
        }
        if snapshot["running"] != true || snapshot["qr"].as_array().map(Vec::len) != Some(4) {
            return Err(io::Error::other("Invalid Controller handshake"));
        }
        self.state.send_replace(snapshot);
        let stdin = child
            .stdin
            .take()
            .ok_or_else(|| io::Error::other("Controller stdin unavailable"))?;
        let (shutdown, signal) = oneshot::channel();
        let (commands, commands_rx) = mpsc::unbounded_channel();
        let reader = tokio::spawn(supervise(
            child,
            stdin,
            lines,
            self.state.clone(),
            signal,
            commands_rx,
        ));
        *guard = Some(Session {
            shutdown,
            reader,
            commands,
        });
        Ok(())
    }

    /// Send the automatic game profile to the running Controller adapter.
    pub async fn set_profile(&self, profile: &str) -> io::Result<()> {
        let guard = self.process.lock().await;
        let Some(session) = guard.as_ref().filter(|session| !session.reader.is_finished()) else {
            return Ok(());
        };
        let line = json!({"profile": profile}).to_string();
        session
            .commands
            .send(line)
            .map_err(|_| io::Error::new(io::ErrorKind::BrokenPipe, "Controller no disponible"))
    }

    pub async fn stop(&self) {
        let mut guard = self.process.lock().await;
        if let Some(session) = guard.take() {
            let _ = session.shutdown.send(());
            let _ = session.reader.await;
        }
    }
}

async fn supervise(
    mut child: Child,
    mut stdin: ChildStdin,
    mut lines: Lines<BufReader<ChildStdout>>,
    state: watch::Sender<Value>,
    mut shutdown: oneshot::Receiver<()>,
    mut commands: mpsc::UnboundedReceiver<String>,
) {
    loop {
        let line = tokio::select! {
            _ = &mut shutdown => break,
            Some(command) = commands.recv() => {
                if stdin.write_all(command.as_bytes()).await.is_err()
                    || stdin.write_all(b"\n").await.is_err()
                {
                    break;
                }
                continue;
            }
            line = lines.next_line() => line,
        };
        let Ok(Some(line)) = line else { break };
        let Ok(mut update) = serde_json::from_str::<Value>(&line) else {
            break;
        };
        state.send_modify(|snapshot| {
            for key in ["controls", "connected", "home_request", "escape_request"] {
                snapshot[key] = update[key].take();
            }
        });
    }
    state.send_replace(offline());
    // EOF tells the adapter to gracefully release every button and close
    // sockets. Bound the wait in case the server has stalled.
    drop(stdin);
    if timeout(Duration::from_secs(3), child.wait()).await.is_err() {
        let _ = child.kill().await;
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[tokio::test]
    async fn missing_controller_stays_offline() {
        let bridge = Bridge::new("nonexistent-directory".into(), "config".into(), 0);
        let observer = bridge.subscribe();
        assert!(bridge.start().await.is_err());
        bridge.stop().await;
        assert_eq!(*observer.borrow(), offline());
    }
}
