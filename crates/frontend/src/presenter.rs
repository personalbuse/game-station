use web_sys::HtmlCanvasElement;
use wgpu as gpu;

const SHADER: &str = r"
@group(0) @binding(0) var image: texture_2d<f32>;
@group(0) @binding(1) var image_sampler: sampler;
struct VertexOut {
    @builtin(position) position: vec4f,
    @location(0) tex: vec2f,
}
@vertex fn vs(@builtin(vertex_index) i: u32) -> VertexOut {
    let uv = vec2f(f32((i << 1u) & 2u), f32(i & 2u));
    return VertexOut(vec4f(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0, 0.0, 1.0), uv);
}
@fragment fn fs(v: VertexOut) -> @location(0) vec4f {
    return textureSample(image, image_sampler, v.tex);
}
";

/// Displays the VI output at the emulated resolution. The canvas is scaled by CSS.
pub struct Presenter {
    canvas: HtmlCanvasElement,
    surface: gpu::Surface<'static>,
    device: gpu::Device,
    queue: gpu::Queue,
    adapter: gpu::Adapter,
    pipeline: gpu::RenderPipeline,
    sampler: gpu::Sampler,
    frame: Option<(gpu::Texture, gpu::BindGroup, gpu::SurfaceConfiguration)>,
}

impl Presenter {
    pub async fn new(canvas: HtmlCanvasElement) -> Result<Self, String> {
        let instance = gpu::Instance::new(&gpu::InstanceDescriptor {
            backends: gpu::Backends::BROWSER_WEBGPU,
            ..Default::default()
        });
        let surface = instance
            .create_surface(gpu::SurfaceTarget::Canvas(canvas.clone()))
            .map_err(|e| e.to_string())?;
        let adapter = instance
            .request_adapter(&gpu::RequestAdapterOptions {
                compatible_surface: Some(&surface),
                ..Default::default()
            })
            .await
            .map_err(|_| "WebGPU no disponible")?;
        let (device, queue) = adapter
            .request_device(&Default::default())
            .await
            .map_err(|e| e.to_string())?;
        let config = surface
            .get_default_config(&adapter, 320, 240)
            .ok_or("Configuración WebGPU no disponible")?;
        let shader = device.create_shader_module(gpu::ShaderModuleDescriptor {
            label: Some("VI framebuffer"),
            source: gpu::ShaderSource::Wgsl(SHADER.into()),
        });
        let pipeline = device.create_render_pipeline(&gpu::RenderPipelineDescriptor {
            label: Some("VI scanout"),
            layout: None,
            vertex: gpu::VertexState {
                module: &shader,
                entry_point: Some("vs"),
                compilation_options: Default::default(),
                buffers: &[],
            },
            fragment: Some(gpu::FragmentState {
                module: &shader,
                entry_point: Some("fs"),
                compilation_options: Default::default(),
                targets: &[Some(gpu::ColorTargetState {
                    format: config.format,
                    blend: None,
                    write_mask: gpu::ColorWrites::ALL,
                })],
            }),
            primitive: Default::default(),
            depth_stencil: None,
            multisample: Default::default(),
            multiview: None,
            cache: None,
        });
        let sampler = device.create_sampler(&gpu::SamplerDescriptor {
            mag_filter: gpu::FilterMode::Nearest,
            min_filter: gpu::FilterMode::Nearest,
            ..Default::default()
        });
        Ok(Self {
            canvas,
            surface,
            device,
            queue,
            adapter,
            pipeline,
            sampler,
            frame: None,
        })
    }

    pub fn present(&mut self, image: &[u8], width: u32, height: u32) -> Result<(), String> {
        if width == 0
            || height == 0
            || width > 1024
            || height > 1024
            || image.len() != (width * height * 4) as usize
        {
            return Err("Dimensiones del fotograma inválidas".into());
        }
        if !self
            .frame
            .as_ref()
            .is_some_and(|(_, _, cfg)| cfg.width == width && cfg.height == height)
        {
            self.canvas.set_width(width);
            self.canvas.set_height(height);
            let config = self
                .surface
                .get_default_config(&self.adapter, width, height)
                .ok_or("Configuración WebGPU no disponible")?;
            self.surface.configure(&self.device, &config);
            let texture = self.device.create_texture(&gpu::TextureDescriptor {
                label: Some("VI RGBA"),
                size: gpu::Extent3d {
                    width,
                    height,
                    depth_or_array_layers: 1,
                },
                mip_level_count: 1,
                sample_count: 1,
                dimension: gpu::TextureDimension::D2,
                format: if config.format.is_srgb() {
                    gpu::TextureFormat::Rgba8UnormSrgb
                } else {
                    gpu::TextureFormat::Rgba8Unorm
                },
                usage: gpu::TextureUsages::TEXTURE_BINDING | gpu::TextureUsages::COPY_DST,
                view_formats: &[],
            });
            let view = texture.create_view(&Default::default());
            let bind = self.device.create_bind_group(&gpu::BindGroupDescriptor {
                label: None,
                layout: &self.pipeline.get_bind_group_layout(0),
                entries: &[
                    gpu::BindGroupEntry {
                        binding: 0,
                        resource: gpu::BindingResource::TextureView(&view),
                    },
                    gpu::BindGroupEntry {
                        binding: 1,
                        resource: gpu::BindingResource::Sampler(&self.sampler),
                    },
                ],
            });
            self.frame = Some((texture, bind, config));
        }
        let (texture, bind, config) = self.frame.as_ref().unwrap();
        self.queue.write_texture(
            texture.as_image_copy(),
            image,
            gpu::TexelCopyBufferLayout {
                offset: 0,
                bytes_per_row: Some(width * 4),
                rows_per_image: Some(height),
            },
            texture.size(),
        );
        let surface = match self.surface.get_current_texture() {
            Ok(frame) => frame,
            Err(gpu::SurfaceError::Lost | gpu::SurfaceError::Outdated) => {
                self.surface.configure(&self.device, config);
                return Ok(());
            }
            Err(gpu::SurfaceError::Timeout) => return Ok(()),
            Err(error) => return Err(error.to_string()),
        };
        let view = surface.texture.create_view(&Default::default());
        let mut encoder = self.device.create_command_encoder(&Default::default());
        {
            let mut pass = encoder.begin_render_pass(&gpu::RenderPassDescriptor {
                label: None,
                color_attachments: &[Some(gpu::RenderPassColorAttachment {
                    view: &view,
                    depth_slice: None,
                    resolve_target: None,
                    ops: gpu::Operations {
                        load: gpu::LoadOp::Clear(gpu::Color::BLACK),
                        store: gpu::StoreOp::Store,
                    },
                })],
                ..Default::default()
            });
            pass.set_pipeline(&self.pipeline);
            pass.set_bind_group(0, bind, &[]);
            pass.draw(0..3, 0..1);
        }
        self.queue.submit([encoder.finish()]);
        surface.present();
        Ok(())
    }
}
