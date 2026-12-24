/* Minimal Mupen64Plus audio plugin embedded in the Game-Station runner.
 * It copies AI DMA buffers into a bounded lock-free SPSC ring as interleaved
 * signed 16-bit little-endian stereo PCM. Overflow is dropped, never blocked. */
#include <stddef.h>
#include <stdint.h>
#include <stdatomic.h>

#define EXPORT __attribute__((visibility("default")))
#define CALL

typedef void *m64p_dynlib_handle;
typedef int m64p_error;
typedef int m64p_plugin_type;

typedef struct {
    unsigned char *RDRAM;
    unsigned char *DMEM;
    unsigned char *IMEM;
    unsigned int *MI_INTR_REG;
    unsigned int *AI_DRAM_ADDR_REG;
    unsigned int *AI_LEN_REG;
    unsigned int *AI_CONTROL_REG;
    unsigned int *AI_STATUS_REG;
    unsigned int *AI_DACRATE_REG;
    unsigned int *AI_BITRATE_REG;
    void (*CheckInterrupts)(void);
} AUDIO_INFO;

/* 512 KiB ring = ~2.7 seconds at 48 kHz stereo s16. */
#define RING_BYTES (1u << 19)
#define RING_MASK (RING_BYTES - 1u)

static AUDIO_INFO g_info;
static _Atomic int g_have_info;
static unsigned char g_ring[RING_BYTES];
static _Atomic size_t g_head;
static _Atomic size_t g_tail;
static _Atomic uint32_t g_rate = 44100;

static unsigned int vi_clock_from_system_type(int system_type) {
    switch (system_type) {
    case 1: return 49656530u; /* SYSTEM_PAL */
    case 2: return 48628316u; /* SYSTEM_MPAL */
    default: return 48681812u; /* SYSTEM_NTSC */
    }
}

EXPORT m64p_error CALL PluginGetVersion(m64p_plugin_type *type, int *version, int *api,
                                        const char **name, int *caps) {
    if (type) *type = 3; /* M64PLUGIN_AUDIO */
    if (version) *version = 0x020000;
    if (api) *api = 0x020000;
    if (name) *name = "Game-Station Audio";
    if (caps) *caps = 0;
    return 0;
}

EXPORT m64p_error CALL PluginStartup(m64p_dynlib_handle core, void *context,
                                     void (*debug)(void *, int, const char *)) {
    (void)core;
    (void)context;
    (void)debug;
    return 0;
}

EXPORT m64p_error CALL PluginShutdown(void) {
    return 0;
}

EXPORT void CALL AiDacrateChanged(int system_type) {
    if (!atomic_load_explicit(&g_have_info, memory_order_acquire) ||
        !g_info.AI_DACRATE_REG) {
        return;
    }
    uint32_t dacrate = *g_info.AI_DACRATE_REG;
    uint32_t freq = vi_clock_from_system_type(system_type) / (dacrate + 1u);
    if (freq >= 4000u && freq <= 192000u) {
        atomic_store_explicit(&g_rate, freq, memory_order_release);
    }
}

EXPORT void CALL AiLenChanged(void) {
    if (!atomic_load_explicit(&g_have_info, memory_order_acquire) ||
        !g_info.RDRAM || !g_info.AI_DRAM_ADDR_REG || !g_info.AI_LEN_REG) {
        return;
    }
    uint32_t addr = *g_info.AI_DRAM_ADDR_REG & 0x00ffffffu;
    uint32_t len = *g_info.AI_LEN_REG;
    const uint32_t rdram_limit = 8u * 1024u * 1024u;
    if (addr >= rdram_limit) return;
    if (len > rdram_limit - addr) len = rdram_limit - addr;
    len &= ~3u;
    if (len == 0) return;

    const unsigned char *src = g_info.RDRAM + addr;
    size_t head = atomic_load_explicit(&g_head, memory_order_relaxed);
    size_t tail = atomic_load_explicit(&g_tail, memory_order_acquire);
    size_t used = head - tail;
    size_t free_bytes = RING_BYTES - used;
    size_t take = len < free_bytes ? len : (free_bytes & ~3u);
    if (take == 0) return;

    /* Native little-endian RDRAM stores each N64 stereo word as
     * [Rl Rh Ll Lh]; output PCM16 LE expects [Ll Lh Rl Rh]. */
    for (size_t i = 0; i < take; i += 4) {
        size_t pos = (head + i) & RING_MASK;
        g_ring[pos + 0] = src[i + 2];
        g_ring[pos + 1] = src[i + 3];
        g_ring[pos + 2] = src[i + 0];
        g_ring[pos + 3] = src[i + 1];
    }
    atomic_store_explicit(&g_head, head + take, memory_order_release);
}

EXPORT int CALL InitiateAudio(AUDIO_INFO info) {
    g_info = info;
    atomic_store_explicit(&g_have_info, 1, memory_order_release);
    return 1;
}

EXPORT void CALL ProcessAList(void) {}

EXPORT int CALL RomOpen(void) {
    atomic_store_explicit(&g_tail, atomic_load_explicit(&g_head, memory_order_acquire),
                          memory_order_release);
    return 1;
}

EXPORT void CALL RomClosed(void) {
    atomic_store_explicit(&g_tail, atomic_load_explicit(&g_head, memory_order_acquire),
                          memory_order_release);
}

EXPORT void CALL SetSpeedFactor(int percent) { (void)percent; }
EXPORT void CALL VolumeUp(void) {}
EXPORT void CALL VolumeDown(void) {}
EXPORT int CALL VolumeGetLevel(void) { return 100; }
EXPORT void CALL VolumeSetLevel(int level) { (void)level; }
EXPORT void CALL VolumeMute(void) {}
EXPORT const char *CALL VolumeGetString(void) { return "100%"; }

/* Rust-side helpers. */
EXPORT size_t CALL gs_audio_read(void *dest, size_t capacity, uint32_t *rate_out) {
    if (!dest || capacity == 0) return 0;
    size_t head = atomic_load_explicit(&g_head, memory_order_acquire);
    size_t tail = atomic_load_explicit(&g_tail, memory_order_relaxed);
    size_t available = head - tail;
    size_t take = available < capacity ? available : capacity;
    take &= ~3u;
    if (take == 0) return 0;
    unsigned char *out = (unsigned char *)dest;
    for (size_t i = 0; i < take; i++) {
        out[i] = g_ring[(tail + i) & RING_MASK];
    }
    atomic_store_explicit(&g_tail, tail + take, memory_order_release);
    if (rate_out) *rate_out = atomic_load_explicit(&g_rate, memory_order_acquire);
    return take;
}

EXPORT void CALL gs_audio_reset(void) {
    atomic_store_explicit(&g_tail, atomic_load_explicit(&g_head, memory_order_acquire),
                          memory_order_release);
}
