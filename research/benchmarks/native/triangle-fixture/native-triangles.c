// SPDX-License-Identifier: MIT
// Original diagnostic ROM for Game-Station's headless paraLLEl-RDP path.
#include <libdragon.h>

int main(void) {
    display_init(RESOLUTION_320x240, DEPTH_16_BPP, 2, GAMMA_NONE, FILTERS_RESAMPLE);
    rdpq_init();
    const float red[3][2] = {{20, 20}, {140, 120}, {20, 120}};
    const float green[3][2] = {{180, 30}, {300, 180}, {180, 180}};
    while (1) {
        rdpq_attach_clear(display_get(), NULL);
        rdpq_set_mode_standard();
        rdpq_mode_combiner(RDPQ_COMBINER_FLAT);
        rdpq_set_prim_color(RGBA32(255, 0, 0, 255));
        rdpq_triangle(&TRIFMT_FILL, red[0], red[1], red[2]);
        rdpq_set_prim_color(RGBA32(0, 255, 0, 255));
        rdpq_triangle(&TRIFMT_FILL, green[0], green[1], green[2]);
        rdpq_detach_show();
    }
}
