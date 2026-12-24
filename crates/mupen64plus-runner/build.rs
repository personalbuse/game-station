use std::{env, path::PathBuf, process::Command};

fn compile(name: &str) {
    let out = PathBuf::from(env::var_os("OUT_DIR").expect("OUT_DIR"));
    let source = PathBuf::from("src/plugins").join(format!("{name}.c"));
    println!("cargo:rerun-if-changed={}", source.display());
    let output = out.join(format!("lib{name}.so"));
    let cc = env::var_os("CC").unwrap_or_else(|| "cc".into());
    let status = Command::new(cc)
        .args(["-shared", "-fPIC", "-O2", "-std=c11", "-Wall", "-Wextra"])
        .arg(&source)
        .arg("-o")
        .arg(&output)
        .status()
        .expect("failed to invoke C compiler for internal Mupen64Plus plugin");
    assert!(status.success(), "failed to compile {}", source.display());
    // The shared object is embedded in the Rust executable, so make it visible
    // to the compiler output directory only; no runtime symlink is required.
}

fn main() {
    compile("gs_input");
    compile("gs_audio");
}
