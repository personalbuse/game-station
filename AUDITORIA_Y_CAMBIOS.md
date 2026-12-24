# Auditoría técnica y plan de cambios — Game-Station (Server-Side + TV)

Este documento recoge el **estado previo exacto** de cada módulo del repositorio, los **fallos detectados** en la auditoría y los **cambios sugeridos** archivo por archivo para transformar **Game-Station** en una consola web hermética donde:

1. **Todo el procesamiento y renderizado ocurren en el Ubuntu Server** (`./game-station`), incluyendo gráficos 3D completos con `paraLLEl-RDP` headless.
2. **El televisor (o cualquier dispositivo en red local)** solo abre `http://<IP-SERVIDOR>:8787` en su navegador, recibe vídeo y audio de baja latencia y envía entradas (teclado, mandos físicos o celulares).
3. **Se corrige el bloqueo al abrir múltiples juegos**, los fallos gráficos, la pérdida de guardados y el acoplamiento exclusivo a N64 para permitir futuros emuladores.

---

## 1. Diagnóstico del estado actual (antes de cambios)

### 1.1. ¿Por qué tras abrir un juego no se pueden abrir más?
El flujo actual mezcla estado mutado en el DOM, fugas de contexto WebGPU y bloqueos de estado en la UI:

- **Reutilización sucia de `<canvas id="screen">` y fuga de WebGPU:**
  - [crates/frontend/src/app.rs](crates/frontend/src/app.rs#L407) mantiene un único `<canvas id="screen">` durante toda la vida de la aplicación.
  - Cada llamada a `session::start` ([crates/frontend/src/session.rs](crates/frontend/src/session.rs#L120-L172)) destruye la `Session` anterior y construye en [crates/frontend/src/presenter.rs](crates/frontend/src/presenter.rs#L33-L51) una instancia nueva de `wgpu::Instance`, `Surface`, `Adapter` y `Device` sobre el **mismo `<canvas>`**.
  - `Presenter` no implementa `Drop`, y en `wgpu` 26 (`webgpu`), `WebSurface::drop` no desconfigura el contexto (`unconfigure()`) ni destruye el `GPUDevice` (`destroy()`). Además, `wgpu` ejecuta `.unwrap()` interno sobre `context.configure` y `context.get_current_texture`; si el canvas queda oculto o en mal estado tras la primera partida, **`frontend_bg.wasm` entra en pánico** y bloquea toda la interfaz hasta recargar la página.
- **Estado `active = true` bloqueado tras error o caída del Worker:**
  - En [crates/frontend/src/session.rs](crates/frontend/src/session.rs#L247-L264), cuando el worker reporta `error` o dispara `onerror` (por ejemplo, `No VI event within CPU/RSP instruction budget` en [emulators/gopher64/core/src/lib.rs](emulators/gopher64/core/src/lib.rs#L61-L63) o un `panic!` en [rsp_interface.rs](emulators/gopher64/core/src/device/rsp_interface.rs#L248-L250)), la UI pausa (`pause(paused, true)`) pero mantiene **`active = true`**, dejando el botón **Iniciar** deshabilitado ([app.rs](crates/frontend/src/app.rs#L409)).
  - Si se pulsa **Cerrar partida**, `session::close` ([session.rs](crates/frontend/src/session.rs#L98-L109)) envía `close` al worker y espera el mensaje `closed` ([emulation-worker.js](assets/emulation-worker.js#L123-L126)). Si el worker murió por pánico WASM o si `await save(true)` lanza una excepción, `closed` nunca llega y la sesión queda atascada en `"Guardando y cerrando…"`.
- **Navegación sin pausa al volver a Biblioteca:**
  - El botón `"Biblioteca"` en la vista de partida ([app.rs](crates/frontend/src/app.rs#L417)) cambia de página sin pausar ni detener la emulación; el worker sigue enviando frames a un canvas con `display: none !important` ([station.css](assets/station.css#L3)).
- **Acumulación de `AudioContext`:**
  - Cada partida crea un `AudioContext` nuevo y carga `/assets/audio-worklet.js`, mientras `Session::drop` ([session.rs](crates/frontend/src/session.rs#L32)) llama a `audio.close()` sin `await`.

### 1.2. ¿Por qué los gráficos se ven fatales?
- **El RDP en WASM es un *stub* sin 3D:**
  - [emulators/gopher64/core/src/rdp.rs](emulators/gopher64/core/src/rdp.rs#L1-L4) no implementa rasterización de triángulos, Z-buffer, shading, cobertura ni blender real. Todos los opcodes de triángulos (`0x08..=0x0f`) se descartan contando en `r.unsupported` ([rdp.rs](emulators/gopher64/core/src/rdp.rs#L152)).
  - `TextureRectangle` (`0x24`/`0x25`) solo acepta framebuffers de 16 bits (`self.size == 2`) y texturas `CI4`/`CI8` o `RGBA16` ([rdp.rs](emulators/gopher64/core/src/rdp.rs#L260-L263)); ignora `RGBA32`, `IA4`/`IA8`/`IA16`, `I4`/`I8`, `YUV`, *Color Combiner* (`0x3c`) y modos *wrap/mirror/clamp*.
- **Lectura VI y relación de aspecto incorrectas:**
  - `width()` y `height()` ([emulators/gopher64/core/src/lib.rs](emulators/gopher64/core/src/lib.rs#L78-L93)) ignoran `VI_X_SCALE_REG`, `VI_H_START_REG`, entrelazado `480i` y filtros VI, generando resoluciones deformadas (p. ej. `384x222`, `320x285`, `640x240`).
  - [assets/station.css](assets/station.css#L51) usa `aspect-ratio: auto` e `image-rendering: pixelated`, estirando esas resoluciones sin corregir a 4:3.

### 1.3. ¿Por qué hoy no sirve para Ubuntu Server + TV por IP?
- **Red cerrada a loopback:** [crates/launcher/src/main.rs](crates/launcher/src/main.rs#L20) hace bind a `127.0.0.1` y el middleware `guard` en [crates/server/src/lib.rs](crates/server/src/lib.rs#L74-L84) devuelve `403 Forbidden` a cualquier `Host`/`Origin` distinto de `127.0.0.1:<port>`.
- **APIs bloqueadas en `http://<IP>` plano:** El frontend actual exige `SharedArrayBuffer` (COOP/COEP + **Contexto Seguro**), `AudioWorklet` (**Contexto Seguro**) y `WebGPU` (**Contexto Seguro** + casi inexistente en Smart TVs). Abrir `http://192.168.x.x:8787` en una TV falla inmediatamente porque una IP LAN por HTTP plano no es contexto seguro.
- **Todo corre en el cliente:** El servidor hoy no ejecuta ni renderiza ningún juego.

---

## 2. Arquitectura objetivo recomendada (procesamiento 100% en servidor)

```text
[Ubuntu Server]                                            [Navegador de la TV (http://IP:8787)]
  ./game-station (axum + tokio)                              Frontend ligero (sin WASM emulador)
    ├── API REST (/api/games, /api/import, /api/saves)  <──>   Biblioteca / Ajustes / TV D-Pad UI
    ├── Session Manager (1 sesión activa o por sala)
    │     └── Runner Nativo (N64 hoy, extensible)       ──>    WebSocket /api/stream (puerto 8787)
    │           ├── CPU/RSP/PIF/AI (nativo)                    ├── Vídeo: JPEG/H.264 fMP4 -> <canvas>/<video>
    │           ├── paraLLEl-RDP Headless (Vulkan/fallback)    ├── Audio: PCM/Opus -> AudioBufferSourceNode
    │           └── Codificador (libturbojpeg / ffmpeg x264)   └── Inputs: Teclado / Gamepad / Celulares ──>
    └── Controller Bridge (móviles QR / WebSocket)
```

**Ventaja clave para la TV:** Al emitir por WebSocket en el mismo puerto `8787` usando `<canvas>` (JPEG/WebGL2) o `<video>` MSE + `AudioContext.createBufferSource()`, **funciona directamente sobre `http://<IP>:8787` plano** sin requerir `SharedArrayBuffer`, `WebGPU`, `AudioWorklet` ni certificados TLS obligatorios.

---

## 3. Cambios sugeridos por archivo (estado previo vs. cambio propuesto)

### 3.1. Workspace y compilación

#### [Cargo.toml](Cargo.toml)
- **Estado previo:** Workspace con `crates/*` y `emulators/gopher64`; excluye `research/upstream/gopher64` y `emulators/gopher64/core`.
- **Cambio sugerido:**
  - Añadir un nuevo crate nativo de ejecución headless en servidor (p. ej. `crates/native-runner` o `emulators/gopher64-native`) al workspace.
  - Habilitar en `crates/server` las dependencias necesarias (idealmente reutilizando `hyper` + `base64` ya presentes en `Cargo.lock` o añadiendo `axum` con feature `ws` y `tower-http` para compresión/caché).

#### [build.sh](build.sh)
- **Estado previo:**
  - Compila `gopher64-web` y `gopher64-core` (WASM) en `--release`.
  - Compila `frontend` ([build.sh](build.sh#L8)) y `launcher` ([build.sh](build.sh#L12)) en modo **debug** (sin `--release`).
- **Cambio sugerido:**
  - Compilar `launcher` (que incluye `server` y el runner nativo) y `frontend` con **`--release`** para eliminar sobrecarga de debug en CPU/WASM y reducir el tamaño de descarga en la TV.
  - Eliminar o volver opcional la compilación del núcleo WASM (`gopher64_core.wasm`) una vez que la emulación pase al servidor.

---

### 3.2. Motor de emulación nativo headless (Ubuntu Server)

#### [emulators/gopher64/core/src/rdp.rs](emulators/gopher64/core/src/rdp.rs) y [emulators/gopher64/core/src/lib.rs](emulators/gopher64/core/src/lib.rs)
- **Estado previo:**
  - Solo compilaba un *stub* RDP en Rust sin triángulos (`0x08..=0x0f` descartados) y leía píxeles crudos desde RDRAM en `video_frame()` sin escalado X ni desentrelazado.
- **Cambio sugerido:**
  - Integrar mediante FFI C++ el **`parallel-rdp-standalone`** ya existente en [research/upstream/gopher64/parallel-rdp/parallel-rdp-standalone](research/upstream/gopher64/parallel-rdp/parallel-rdp-standalone) en **modo headless** (sin SDL3 ni X11/Wayland):
    - Inicializar `Vulkan::Context::init_loader(nullptr)` + `init_instance_and_device(nullptr, 0, nullptr, 0)` ([context.hpp](research/upstream/gopher64/parallel-rdp/parallel-rdp-standalone/vulkan/context.hpp#L299)).
    - Instanciar `RDP::CommandProcessor` apuntando a `rdram.mem` y llamar a `processor->scanout_sync(...)` o `scanout_async_buffer(...)` ([rdp_device.hpp](research/upstream/gopher64/parallel-rdp/parallel-rdp-standalone/parallel-rdp/rdp_device.hpp#L187-L188)) en cada evento `update_screen`.
    - Mantener el RDP por software solo como *fallback* mejorado (o usar Mesa `lavapipe` en servidores sin GPU física) si `Vulkan::Context` no encuentra adaptador.
  - Implementar `save_state()` y `load_state()` (incluyendo estado RDP, RDRAM, CPU, RSP, AI/VI/PI/SI/PIF), ya que `vendor.py` los había recortado.
  - Reemplazar los `panic!` del núcleo en rutas de hardware ([rsp_interface.rs](emulators/gopher64/core/src/device/rsp_interface.rs#L249), [pif.rs](emulators/gopher64/core/src/device/pif.rs#L78), [events.rs](emulators/gopher64/core/src/device/events.rs#L109)) por errores controlados (`Result` / log) y ejecutar cada partida en un proceso hijo aislado o hilo supervisado para que un fallo en una ROM nunca tumbe el servidor.

#### [crates/emulator-api/src/lib.rs](crates/emulator-api/src/lib.rs)
- **Estado previo:**
  - Define `EmulatorCore`, `PlayerInput` (formato de botones específico) y `CoreDescriptor` con `N64.playable = false` y una sola entrada fija en `REGISTRY`.
- **Cambio sugerido:**
  - Extender `CoreDescriptor` con metadatos reales para múltiples sistemas (`system`: `"n64"`, `"snes"`, `"ps1"`, `"gba"`, etc., extensiones soportadas, relación de aspecto nativa, mapeo de botones por consola, tamaño máximo de ROM, capacidades de *savestate*).
  - Definir un protocolo IPC/runner uniforme (por ejemplo, stdin/stdout o memoria compartida / socket Unix con frames RGBA/codificados + audio PCM + entradas + comandos `pause`/`reset`/`savestate`/`stop`) para poder enchufar en el futuro núcleos nativos de otras consolas o procesos `libretro` sin cambiar el servidor web ni el frontend.

---

### 3.3. Servidor HTTP, sesiones, streaming y biblioteca

#### [crates/launcher/src/main.rs](crates/launcher/src/main.rs)
- **Estado previo:**
  - Enlaza obligatoriamente a `127.0.0.1` ([main.rs](crates/launcher/src/main.rs#L20)).
  - Lee `STATION_PORT` (8787), `PHONE_PORT` (8081) y `CONTROLLER_DIR` (`../controller`).
- **Cambio sugerido:**
  - Añadir variable `STATION_HOST` (por defecto `0.0.0.0` para LAN/Ubuntu Server, o `127.0.0.1` si se configura local).
  - Imprimir todas las URLs LAN detectadas al arrancar (`http://<IP-LAN>:8787`) para abrir directamente en la TV.
  - Hacer opcional la dependencia de `CONTROLLER_DIR` (si no existe en el Ubuntu Server, arrancar limpiamente avisando que los mandos por QR están desactivados o integrar un cliente web ligero dentro de `assets/`).

#### [crates/server/src/lib.rs](crates/server/src/lib.rs)
- **Estado previo:**
  - Middleware `guard` ([server/src/lib.rs](crates/server/src/lib.rs#L74-L102)) rechaza cualquier petición cuya cabecera `Host` u `Origin` no sea literalmente `127.0.0.1:<port>`.
  - Envía `cache-control: no-store` en todas las rutas, incluyendo assets estáticos.
  - Sirve `/api/rom/{id}` para descargar la ROM entera al navegador y `/assets/core/*` para descargar `gopher64_core.wasm`.
  - No tiene WebSocket de streaming ni gestión de partidas en ejecución.
- **Cambio sugerido:**
  - **Seguridad LAN configurable:** Sustituir el chequeo rígido de `127.0.0.1` por validación de `Origin`/`Sec-Fetch-Site` coherente con el `Host` de la petición (o una lista configurable `STATION_ALLOWED_ORIGINS`) para aceptar conexiones desde la IP del Ubuntu Server y proxies inversos.
  - **Gestor de sesiones de juego en servidor (`SessionManager`):**
    - Nuevos endpoints:
      - `POST /api/session/start` `{ game_id, core, ... }`: si había una partida activa o bloqueada, **la guarda y detiene limpiamente primero** (con timeout + `kill` garantizado), luego arranca el nuevo proceso emulador. Así **siempre** se puede abrir un segundo o tercer juego sin errores ni estados colgados.
      - `POST /api/session/pause`, `POST /api/session/save`, `POST /api/session/state/{slot}`, `POST /api/session/stop`.
      - `GET /api/stream` (**WebSocket**): envía al navegador frames de vídeo comprimidos (JPEG por `libturbojpeg` con calidad configurable, o H.264 fMP4 vía `ffmpeg`/`libx264` `-tune zerolatency` para TVs lentas) + bloques de audio PCM i16/f32 (o Opus), y recibe mensajes binarios de entrada de los 4 jugadores (`[port, buttons, x, y]`) desde el navegador de la TV.
    - Integrar en el servidor las entradas provenientes de `controller_bridge::Bridge` directamente hacia la sesión activa del emulador (eliminando el salto innecesario Server → SSE → Browser TV → Worker).
  - **Optimización HTTP:** Habilitar caché (`ETag` / `max-age`) para assets estáticos y compresión (`gzip`/`br`) para reducir tráfico en Wi-Fi.
  - **Seguridad en concurrencia:** Evitar `.unwrap()` sobre `Mutex<Library>` ([server/src/lib.rs](crates/server/src/lib.rs#L69)) para impedir que un error envenene el servidor.

#### [crates/server/src/library.rs](crates/server/src/library.rs)
- **Estado previo:**
  - Hardcodeado a `ROMS/N64`, extensiones `.z64/.v64/.n64`, `MAX = 64 MiB`, normalización de bytes N64 y lectura del byte `0x3e` para región PAL/NTSC.
  - `Library::scan()` ([library.rs](crates/server/src/library.rs#L111-L130)) re-lee del disco y calcula SHA-256 de **todas** las ROMs en cada `GET /api/games`.
- **Cambio sugerido:**
  - Escanear subcarpetas por sistema (`ROMS/N64`, `ROMS/SNES`, `ROMS/PS1`, etc.) según el registro de emuladores de `emulator-api`.
  - Guardar un índice en disco (`library-index.json` o SQLite) indexado por `(ruta, tamaño, mtime)` para evitar re-hashear gigabytes de ROMs en cada petición.
  - Ampliar `MAX` (o usar lectura por streaming en disco al importar) para soportar juegos grandes (CD/ISO en futuros emuladores) y añadir campo `system`/`core` a `Game`.

---

### 3.4. Frontend ligero y experiencia para TV

#### [crates/frontend/src/app.rs](crates/frontend/src/app.rs)
- **Estado previo:**
  - UI de Leptos pensada para ratón y teclado, textos fijos de N64 y carga local en Worker WASM.
  - Botón `"Biblioteca"` en Partida no pausa ni detiene la partida; solo cambia `page`.
  - `request_fullscreen()` ([app.rs](crates/frontend/src/app.rs#L419)) pone toda la página en fullscreen en vez del área de juego.
- **Cambio sugerido:**
  - **Ciclo de vida hermético de partidas:**
    - Al seleccionar un juego, consultar/iniciar la sesión en el servidor (`POST /api/session/start`); el botón **Iniciar / Reiniciar / Cambiar juego** nunca queda bloqueado si una partida previa falló.
    - Al pulsar **Cerrar partida** o cambiar de juego, el servidor realiza *auto-save* antes de cerrar el proceso y confirma inmediatamente el estado `inactive`.
  - **Modo TV / Navegación por mando y control remoto:**
    - Añadir navegación por foco espacial con Gamepad (`D-Pad` + `A` para abrir/iniciar, `B` para volver, `Start+Select` o combo configurable para menú de pausa/guardar/cerrar) y flechas del control remoto de la TV.
    - Hacer `request_fullscreen()` sobre un contenedor de juego dedicado (ocultando barras/botones con overlay invocable por botón Menú/combo).
  - **Soporte multi-emulador:** Mostrar filtros por consola (`N64`, etc.), controles dinámicos según el sistema seleccionado y pestaña de gestión de *save states* (ranuras rápida 1–4).

#### [crates/frontend/src/session.rs](crates/frontend/src/session.rs) y [crates/frontend/src/presenter.rs](crates/frontend/src/presenter.rs)
- **Estado previo:**
  - `session.rs` instancia `AudioContext` + `AudioWorkletNode` + `SharedArrayBuffer` (audio y controles) + `Worker` (`/assets/emulation-worker.js`), y copia bytes de cada frame desde JS a `frontend_bg.wasm`.
  - `presenter.rs` requiere `Backends::BROWSER_WEBGPU` exclusivamente y recrea `Instance`/`Surface`/`Device` por sesión.
- **Cambio sugerido:**
  - **Reemplazar el Worker local por cliente WebSocket (`/api/stream`):**
    - Conectar un único cliente WebSocket por sesión de visualización; reconexión/limpieza automática en `Drop` y al cambiar de juego.
    - Enviar entradas de teclado/Gamepad local al servidor por el WebSocket a 60 Hz (o en cada cambio) sin necesidad de `SharedArrayBuffer`.
  - **Presentación universal compatible con Smart TVs y `http://<IP>`:**
    - Reemplazar WebGPU obligatorio en `presenter.rs` por **Canvas 2D / WebGL2** (`createImageBitmap` + `drawImage` con relación de aspecto 4:3/16:9 exacta) o `<video>` MSE para flujo H.264.
    - Reemplazar `AudioWorklet` + `SharedArrayBuffer` por cola ligera sobre `AudioContext.createBufferSource()` (funciona en HTTP plano sobre IP LAN en prácticamente cualquier TV).
    - Inicializar el `<canvas>`/contexto gráfico y `AudioContext` **una sola vez** y reutilizarlos limpiamente entre juegos.

#### [assets/emulation-worker.js](assets/emulation-worker.js), [assets/audio-worklet.js](assets/audio-worklet.js) y [assets/station.css](assets/station.css)
- **Estado previo:**
  - `emulation-worker.js` carga `./core/gopher64_core.js` y ejecuta la emulación en el cliente con `setTimeout` y guardado parcial cada 1s.
  - `audio-worklet.js` lee del `SharedArrayBuffer` sin ajuste dinámico de frecuencia.
  - `station.css` fuerza `width: min(100%, 960px); aspect-ratio: auto; image-rendering: pixelated;` en `#screen`.
- **Cambio sugerido:**
  - Retirar `emulation-worker.js` y `audio-worklet.js` del flujo principal (al mover la emulación y el audio al servidor ya no son necesarios en la TV, eliminando la dependencia de `COOP/COEP` y `SharedArrayBuffer`).
  - En `station.css`: ajustar `#screen` para respetar relación de aspecto (`aspect-ratio: 4 / 3` configurable, centrado con barras negras en `:fullscreen`, `width: 100vw; height: 100vh; object-fit: contain`), y añadir estilos de foco visibles de alto contraste para navegación desde el sofá en TV.

#### [crates/frontend/Cargo.toml](crates/frontend/Cargo.toml)
- **Estado previo:** Incluye dependencia pesada `wgpu = "26"` compilada a WASM para el frontend.
- **Cambio sugerido:**
  - Eliminar `wgpu` del frontend WASM (reduciendo drásticamente el tamaño de `frontend_bg.wasm` y el tiempo de arranque en la TV) y usar `web-sys` (`WebSocket`, `CanvasRenderingContext2d` / `WebGl2RenderingContext`, `ImageBitmap`, `AudioBuffer`, `AudioBufferSourceNode`).

---

### 3.5. Mandos en red local y despliegue en Ubuntu Server

#### [crates/controller-bridge/src/lib.rs](crates/controller-bridge/src/lib.rs) y [crates/controller-bridge/adapter.py](crates/controller-bridge/adapter.py)
- **Estado previo:**
  - Lanza `../controller/.venv/bin/python` en un puerto separado (`8081`) y anuncia la URL de los QR según `MANDOS_IP` / detección local.
  - Si `../controller` no existe en el servidor, falla con error al pulsar "Conectar celulares".
- **Cambio sugerido:**
  - Permitir pasar los inputs de los celulares directamente al `SessionManager` del servidor (sin pasar por el navegador de la TV).
  - Asegurar que la IP anunciada en los QR coincida con la IP LAN accesible del Ubuntu Server (o hacer proxy de `/controller/` bajo el mismo puerto `8787` para simplificar firewall).

#### Despliegue recomendado en Ubuntu Server
- Ejecutar `./game-station` como servicio `systemd` con usuario dedicado.
- Abrir únicamente el puerto TCP `8787` (y `8081` si Controller corre aparte) en `ufw`.
- Si el Ubuntu Server es headless sin GPU física: instalar `mesa-vulkan-drivers` (incluye `lavapipe` por CPU) o usar GPU AMD/Intel/NVIDIA con drivers Vulkan para acelerar `paraLLEl-RDP` y la codificación de vídeo (`VAAPI`/`NVENC`/`libx264`).
- **Opcional (si luego quieres HTTPS):** colocar `Caddy` o `Nginx` delante en el puerto 443; con la arquitectura propuesta basada en WebSocket + Canvas/MSE + `AudioBufferSourceNode`, **no es obligatorio** para abrir por IP desde la TV.

---

## 4. Orden recomendado de implementación

1. **Runner nativo N64 headless** (`emulators/gopher64-core` + `parallel-rdp-standalone` offscreen Vulkan + salida RGBA/PCM + entrada por comando).
2. **Codificador + `SessionManager` + WebSocket `/api/stream` en `crates/server`** (soporte `0.0.0.0`, cierre/cambio limpio de juegos garantizado, caché de biblioteca, multi-sistema).
3. **Frontend ligero universal** (reproductor Canvas/MSE + AudioBufferSource + Gamepad/TV-Remote UI + fullscreen real 4:3, eliminando `wgpu`, `SharedArrayBuffer` y el worker WASM).
4. **Pruebas herméticas de extremo a extremo:** abrir juego A → jugar con gráficos 3D reales → cerrar/cambiar sin recargar → abrir juego B → probar desde navegador externo por IP LAN sin flags especiales.
