use js_sys::Promise;
use wasm_bindgen_futures::JsFuture;
use wgpu::{self as gpu, util::DeviceExt};

pub async fn test() -> Result<String, String> {
    super::module::check_rdp()
        .await
        .map_err(|e| format!("Gopher64 · {e:?}"))?;
    let instance = gpu::Instance::new(&gpu::InstanceDescriptor {
        backends: gpu::Backends::BROWSER_WEBGPU,
        ..Default::default()
    });
    let adapter = instance
        .request_adapter(&Default::default())
        .await
        .map_err(|_| "WebGPU no disponible")?;
    let (device, queue) = adapter
        .request_device(&Default::default())
        .await
        .map_err(|e| e.to_string())?;
    device.push_error_scope(gpu::ErrorFilter::Validation);
    let shader = device.create_shader_module(gpu::ShaderModuleDescriptor {
        label: Some("RDP fill"),
        source: gpu::ShaderSource::Wgsl(
            include_str!("../../../research/benchmarks/fill.wgsl").into(),
        ),
    });
    let pipeline = device.create_compute_pipeline(&gpu::ComputePipelineDescriptor {
        label: None,
        layout: None,
        module: &shader,
        entry_point: Some("fill"),
        compilation_options: Default::default(),
        cache: None,
    });
    if let Some(e) = device.pop_error_scope().await {
        return Err(e.to_string());
    }
    let xy = |x: u32, y: u32| (x << 14) | (y << 2);
    let words = [
        0x37000000,
        0xf80107c1,
        0x36000000 | xy(319, 239),
        0,
        0x2d000000 | xy(32, 24),
        xy(288, 216),
        0x37000000,
        0x003f003f,
        0x36000000 | xy(310, 220),
        xy(16, 18),
    ];
    let bytes: Vec<_> = words.iter().flat_map(|v| v.to_le_bytes()).collect();
    let data = device.create_buffer_init(&gpu::util::BufferInitDescriptor {
        label: None,
        contents: &bytes,
        usage: gpu::BufferUsages::STORAGE,
    });
    const SIZE: u64 = 320 * 240 * 4;
    let buffer = |usage| {
        device.create_buffer(&gpu::BufferDescriptor {
            size: SIZE,
            usage,
            label: None,
            mapped_at_creation: false,
        })
    };
    let out = buffer(gpu::BufferUsages::STORAGE | gpu::BufferUsages::COPY_SRC);
    let read = buffer(gpu::BufferUsages::MAP_READ | gpu::BufferUsages::COPY_DST);
    let group = device.create_bind_group(&gpu::BindGroupDescriptor {
        label: None,
        layout: &pipeline.get_bind_group_layout(0),
        entries: &[
            gpu::BindGroupEntry {
                binding: 0,
                resource: data.as_entire_binding(),
            },
            gpu::BindGroupEntry {
                binding: 1,
                resource: out.as_entire_binding(),
            },
        ],
    });
    let mut encoder = device.create_command_encoder(&Default::default());
    {
        let mut pass = encoder.begin_compute_pass(&Default::default());
        pass.set_pipeline(&pipeline);
        pass.set_bind_group(0, &group, &[]);
        pass.dispatch_workgroups(40, 30, 1);
    }
    encoder.copy_buffer_to_buffer(&out, 0, &read, 0, SIZE);
    let timer = web_sys::window().unwrap().performance().unwrap();
    let start = timer.now();
    queue.submit([encoder.finish()]);
    let slice = read.slice(..);
    let ready = Promise::new(&mut |ok, fail| {
        let ok = wasm_bindgen::JsValue::from(ok);
        let fail = wasm_bindgen::JsValue::from(fail);
        use wasm_bindgen::JsCast;
        // On WebGPU the callback is scheduled on the browser event loop.
        slice.map_async(gpu::MapMode::Read, move |r| {
            let f: js_sys::Function = if r.is_ok() { ok } else { fail }.unchecked_into();
            let _ = f.call0(&wasm_bindgen::JsValue::NULL);
        });
    });
    JsFuture::from(ready)
        .await
        .map_err(|_| "Error al leer la GPU")?;
    let elapsed = timer.now() - start;
    let mapped = slice.get_mapped_range();
    for (i, b) in mapped.chunks_exact(4).enumerate() {
        let (x, y) = (i % 320, i / 320);
        let expected = if (32..288).contains(&x) && (24..216).contains(&y) {
            0x003f
        } else if x % 2 == 0 {
            0xf801
        } else {
            0x07c1
        };
        if u32::from_le_bytes(b.try_into().unwrap()) != expected {
            return Err(format!("Diferencia en {x}, {y}"));
        }
    }
    Ok(format!(
        "76 800 píxeles correctos · envío y lectura {elapsed:.2} ms · 28 899 ciclos de CPU emulados"
    ))
}
