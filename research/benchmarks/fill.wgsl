// Integer aligned RGBA16 FillRectangle in fill mode. Store one u32 per pixel
// for readback. This diagnostic excludes VI filtering and RDRAM aliasing.
@group(0) @binding(0) var<storage,read> commands: array<vec2u>;
@group(0) @binding(1) var<storage,read_write> output_pixels: array<u32>;
fn xy(word: u32) -> vec2u {
    return vec2u((word >> 14u) & 1023u, (word >> 2u) & 1023u);
}
@compute @workgroup_size(8,8)
fn fill(@builtin(global_invocation_id) gid: vec3u) {
    let pos = gid.xy;
    var color = 0u;
    var pixel = 0u;
    var lo = vec2u(0u);
    var hi = vec2u(320u,240u);
    for(var i=0u; i<arrayLength(&commands); i++) {
        let cmd = commands[i];
        switch (cmd.x >> 24u) & 63u {
            case 45u: { lo = xy(cmd.x); hi = xy(cmd.y); }
            case 55u: { color = cmd.y; }
            case 54u: {
                if all(pos >= max(lo,xy(cmd.y))) && all(pos < min(hi,xy(cmd.x)+vec2u(1u))) {
                    pixel = (color >> select(0u,16u,(pos.x & 1u)==0u)) & 65535u;
                }
            }
            default: {}
        }
    }
    output_pixels[pos.y*320u+pos.x] = pixel;
}
