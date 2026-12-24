/* Minimal Mupen64Plus input plugin embedded in the Game-Station runner.
 * It exposes four packed N64 controller words and a render callback hook.
 * No external headers are needed so the shared object is self-contained. */
#include <stdint.h>
#include <stdatomic.h>

#define EXPORT __attribute__((visibility("default")))
#define CALL

typedef void *m64p_dynlib_handle;
typedef int m64p_error;
typedef int m64p_plugin_type;
typedef void (*render_hook_t)(void);

typedef struct {
    int Present;
    int RawData;
    int Plugin;
    int Type;
} CONTROL;

typedef struct {
    CONTROL *Controls;
} CONTROL_INFO;

typedef struct {
    uint32_t Value;
} BUTTONS;

static _Atomic uint32_t g_inputs[4];
static _Atomic(render_hook_t) g_render_hook;

EXPORT void CALL gs_set_inputs(const uint32_t *words) {
    for (int i = 0; i < 4; i++) {
        atomic_store_explicit(&g_inputs[i], words ? words[i] : 0u, memory_order_release);
    }
}

EXPORT void CALL gs_release_inputs(void) {
    for (int i = 0; i < 4; i++) {
        atomic_store_explicit(&g_inputs[i], 0u, memory_order_release);
    }
}

EXPORT void CALL gs_set_render_hook(render_hook_t hook) {
    atomic_store_explicit(&g_render_hook, hook, memory_order_release);
}

EXPORT m64p_error CALL PluginGetVersion(m64p_plugin_type *type, int *version, int *api,
                                        const char **name, int *caps) {
    if (type) *type = 4; /* M64PLUGIN_INPUT */
    if (version) *version = 0x020101;
    if (api) *api = 0x020101;
    if (name) *name = "Game-Station Input";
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

EXPORT void CALL ControllerCommand(int control, unsigned char *command) {
    (void)control;
    (void)command;
}

EXPORT void CALL GetKeys(int control, BUTTONS *keys) {
    if (!keys) return;
    keys->Value = (control >= 0 && control < 4)
        ? atomic_load_explicit(&g_inputs[control], memory_order_acquire)
        : 0u;
}

EXPORT void CALL InitiateControllers(CONTROL_INFO info) {
    if (!info.Controls) return;
    for (int i = 0; i < 4; i++) {
        info.Controls[i].Present = 1;
        info.Controls[i].RawData = 0;
        info.Controls[i].Plugin = 1; /* PLUGIN_NONE */
        info.Controls[i].Type = 0;   /* CONT_TYPE_STANDARD */
    }
}

EXPORT void CALL ReadController(int control, unsigned char *command) {
    (void)control;
    (void)command;
}

EXPORT int CALL RomOpen(void) {
    return 1;
}

EXPORT void CALL RomClosed(void) {
    gs_release_inputs();
}

EXPORT void CALL SDL_KeyDown(int keymod, int keysym) {
    (void)keymod;
    (void)keysym;
}

EXPORT void CALL SDL_KeyUp(int keymod, int keysym) {
    (void)keymod;
    (void)keysym;
}

EXPORT void CALL RenderCallback(void) {
    render_hook_t hook = atomic_load_explicit(&g_render_hook, memory_order_acquire);
    if (hook) hook();
}

EXPORT void CALL SendVRUWord(uint16_t length, uint16_t *word, uint8_t lang) {
    (void)length; (void)word; (void)lang;
}
EXPORT void CALL SetMicState(int state) { (void)state; }
EXPORT void CALL ReadVRUResults(uint16_t *error_flags, uint16_t *num_results,
                                uint16_t *mic_level, uint16_t *voice_level,
                                uint16_t *voice_length, uint16_t *matches) {
    (void)error_flags; (void)num_results; (void)mic_level;
    (void)voice_level; (void)voice_length; (void)matches;
}
EXPORT void CALL ClearVRUWords(uint8_t length) { (void)length; }
EXPORT void CALL SetVRUWordMask(uint8_t length, uint8_t *mask) { (void)length; (void)mask; }
