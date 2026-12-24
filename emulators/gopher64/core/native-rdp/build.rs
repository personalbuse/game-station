use std::{env, fs, path::PathBuf};

fn part<'a>(source: &'a str, start: &str, end: &str) -> &'a str {
    let start = source.find(start).expect("Pinned Gopher64 marker");
    let end = source[start..]
        .find(end)
        .expect("Pinned Gopher64 end marker");
    &source[start..start + end]
}

fn main() {
    let root = env::var_os("GOPHER64_UPSTREAM")
        .map(PathBuf::from)
        .unwrap_or_else(|| {
            PathBuf::from(env::var_os("CARGO_MANIFEST_DIR").unwrap())
                .join("../../../../research/upstream/gopher64")
        });
    let root = root
        .canonicalize()
        .expect("Locate pinned Gopher64 v1.2.6 checkout");
    let par = root.join("parallel-rdp");
    let standalone = par.join("parallel-rdp-standalone");
    let out = PathBuf::from(env::var_os("OUT_DIR").unwrap());
    let original = fs::read_to_string(par.join("interface.cpp")).unwrap();
    let pieces = [
        part(
            &original,
            "#define DP_STATUS_XBUS_DMA",
            "enum user_event_codes",
        ),
        part(
            &original,
            "typedef struct {\n  uint32_t depthbuffer_address;",
            "typedef struct {\n  uint32_t fps;",
        ),
        part(
            &original,
            "// RDRAM handed to parallel-rdp",
            "static TTF_Font",
        ),
        part(
            &original,
            "static const unsigned cmd_len_lut[64]",
            "static void add_joystick_event",
        ),
        part(
            &original,
            "void rdp_check_rdram(",
            "static void push_onscreen_message",
        ),
        part(
            &original,
            "static const uint64_t RDP_PRIMITIVE_SETUP_CLOCKS",
            "static void rdp_set_fps_callback",
        ),
    ];
    let source = format!(
        "{}\n{}\n{}\n{}\n{}\n{}\n{}\n{}",
        include_str!("headless_prefix.hpp"),
        pieces[0],
        pieces[1],
        include_str!("headless_globals.hpp"),
        pieces[2],
        pieces[3],
        pieces[4],
        pieces[5].replace("SDL_Swap32BE(", "be32(")
    );
    fs::write(
        out.join("headless.cpp"),
        format!("{source}\n{}", include_str!("headless.cpp")),
    )
    .unwrap();

    // The adapted Rust RDRAM is a Vec; avoid importing potentially unaligned
    // host pages. Staging uses the upstream per-page write mask and tracker.
    // Single-threaded enqueue avoids concurrent reads of emulator-owned bytes.
    let rdp_device = fs::read_to_string(standalone.join("parallel-rdp/rdp_device.cpp")).unwrap();
    assert!(rdp_device.contains("bool allow_memory_host = true;"));
    let rdp_device = rdp_device.replace(
        "bool allow_memory_host = true;\n\t\tif (const char *env = getenv(\"PARALLEL_RDP_ALLOW_EXTERNAL_HOST\"))\n\t\t\tallow_memory_host = strtol(env, nullptr, 0) > 0;",
        "bool allow_memory_host = false;");
    assert!(rdp_device.contains("bool allow_memory_host = false;"));
    let from = rdp_device
        .find("\tif (const char *env = getenv(\"PARALLEL_RDP_SINGLE_THREADED_COMMAND\"))")
        .unwrap();
    let to = from
        + rdp_device[from..]
            .find("\n\tif (!single_threaded_processing)")
            .unwrap();
    let rdp_device = format!(
        "{}\tsingle_threaded_processing = true;\n{}",
        &rdp_device[..from],
        &rdp_device[to..]
    );
    fs::write(out.join("rdp_device.cpp"), rdp_device).unwrap();

    let mut volk = cc::Build::new();
    volk.std("c17")
        .include(standalone.join("vulkan-headers/include"))
        .file(standalone.join("volk/volk.c"))
        .compile("gs_volk");

    let mut build = cc::Build::new();
    build
        .cpp(true)
        .std("c++20")
        .flag_if_supported("-Wno-unused-parameter")
        .flag_if_supported("-Wno-missing-field-initializers")
        .flag_if_supported("-Wno-unused-function")
        .flag_if_supported("-O3");
    for dir in [
        "parallel-rdp",
        "volk",
        "vulkan",
        "vulkan-headers/include",
        "util",
    ] {
        build.include(standalone.join(dir));
    }
    build
        .include(&par)
        .file(out.join("headless.cpp"))
        .file(out.join("rdp_device.cpp"));
    for source in [
        "parallel-rdp/command_ring.cpp",
        "parallel-rdp/rdp_dump_write.cpp",
        "parallel-rdp/rdp_renderer.cpp",
        "parallel-rdp/video_interface.cpp",
        "vulkan/breadcrumbs.cpp",
        "vulkan/buffer.cpp",
        "vulkan/buffer_pool.cpp",
        "vulkan/command_buffer.cpp",
        "vulkan/command_pool.cpp",
        "vulkan/context.cpp",
        "vulkan/cookie.cpp",
        "vulkan/descriptor_set.cpp",
        "vulkan/device.cpp",
        "vulkan/event_manager.cpp",
        "vulkan/fence.cpp",
        "vulkan/fence_manager.cpp",
        "vulkan/image.cpp",
        "vulkan/indirect_layout.cpp",
        "vulkan/memory_allocator.cpp",
        "vulkan/pipeline_cache.cpp",
        "vulkan/pipeline_event.cpp",
        "vulkan/query_pool.cpp",
        "vulkan/render_pass.cpp",
        "vulkan/rtas.cpp",
        "vulkan/sampler.cpp",
        "vulkan/semaphore.cpp",
        "vulkan/semaphore_manager.cpp",
        "vulkan/shader.cpp",
        "vulkan/texture/texture_format.cpp",
        "vulkan/wsi.cpp",
        "vulkan/wsi_pacer.cpp",
        "util/arena_allocator.cpp",
        "util/logging.cpp",
        "util/thread_id.cpp",
        "util/aligned_alloc.cpp",
        "util/timer.cpp",
        "util/timeline_trace_file.cpp",
        "util/environment.cpp",
        "util/thread_name.cpp",
        "util/slab_allocator.cpp",
    ] {
        build.file(standalone.join(source));
    }
    build.compile("gs_parallel_rdp");
    // Volk follows its callers in the link order.
    println!("cargo:rustc-link-lib=static=gs_volk");
    println!("cargo:rustc-link-lib=dl");
    println!("cargo:rustc-link-lib=pthread");
    println!("cargo:rerun-if-changed={}", par.display());
    println!("cargo:rerun-if-changed=headless.cpp");
    println!("cargo:rerun-if-changed=headless_prefix.hpp");
    println!("cargo:rerun-if-changed=headless_globals.hpp");
    println!("cargo:rerun-if-env-changed=GOPHER64_UPSTREAM");
}
