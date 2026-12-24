//! MANDOS_IP=127.0.0.1 CONTROLLER_DIR=/absolute/path/to/controller cargo test -p controller-bridge --test loopback -- --ignored
use controller_bridge::Bridge;
use serde_json::json;
use std::{path::PathBuf, process::Stdio, time::Duration};
use tokio::{io::AsyncWriteExt, process::Command, time::timeout};

#[tokio::test]
#[ignore = "requires Controller, its Python environment and loopback sockets"]
async fn four_phones_disconnect_and_reconnect() {
    assert_eq!(std::env::var("MANDOS_IP").unwrap(), "127.0.0.1");
    let controller = PathBuf::from(std::env::var_os("CONTROLLER_DIR").unwrap());
    let config = tempfile::tempdir().unwrap();
    let bridge = Bridge::new(controller.clone(), config.path().into(), 0);
    let mut state = bridge.subscribe();
    bridge.start().await.unwrap();
    let initial = state.borrow().clone();
    bridge.start().await.unwrap();
    assert_eq!(initial, *state.borrow());
    for qr in initial["qr"].as_array().unwrap() {
        assert!(qr
            .as_str()
            .unwrap()
            .starts_with("data:image/svg+xml;base64,"));
    }

    let mut client = Command::new(controller.join(".venv/bin/python"))
        .args([
            "-IBc",
            include_str!("phones.py"),
            initial["address"].as_str().unwrap(),
        ])
        .stdin(Stdio::piped())
        .kill_on_drop(true)
        .spawn()
        .unwrap();
    timeout(Duration::from_secs(10), async {
        let held = json!(["A", "right", "up"]);
        state
            .wait_for(|s| s["controls"] == json!([held, held, held, held]))
            .await
            .unwrap();
        let next = client.stdin.as_mut().unwrap();
        next.write_all(b"\n").await.unwrap();
        state
            .wait_for(|s| {
                s["connected"] == json!([false, true, true, true])
                    && s["controls"] == json!([[], held, held, held])
            })
            .await
            .unwrap();
        next.write_all(b"\n").await.unwrap();
        state
            .wait_for(|s| {
                s["connected"] == json!([true, true, true, true])
                    && s["controls"][0] == json!(["R2", "Select"])
            })
            .await
            .unwrap();
        next.write_all(b"\n").await.unwrap();
        assert!(client.wait().await.unwrap().success());
        state
            .wait_for(|s| s["controls"] == json!([[], [], [], []]))
            .await
            .unwrap();
    })
    .await
    .unwrap();
    bridge.stop().await;
    assert_eq!(state.borrow()["running"], false);
    bridge.start().await.unwrap();
    assert_ne!(state.borrow()["qr"], initial["qr"]);
    bridge.stop().await;
}
