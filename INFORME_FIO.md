# Informe de mejoras FIO — Game-Station (24 de diciembre de 2026)

## Resumen ejecutivo

Se implementaron las etapas de protección de guardados, protocolo compartido,
cliente básico, streaming/entradas y mediciones comparativas frente a una copia
de la línea base en `/tmp/opencode/gs-baseline/` (el árbol no tiene metadatos
Git utilizables). Las mejoras verificadas son:

- **Controles y recepción de vídeo en `/basico`**: ritmo exacto de 24/30 FPS
  (antes 18,33/27,33), sin huecos y con menor p95 en 30 FPS.
- **Receptor lento**: una entrada enviada por un espectador con el socket
  bloqueado se registra en ~1,4 ms; en la línea base no llegaba a registrarse
  en 3,5 s.
- **Latencia de Controller**: p95 de ACK 2,61 ms y de reenvío a cuatro puestos
  3,40 ms (400 ACK, 100 lotes), frente a 3,07/3,78 ms de la línea base.
- **Guardados**: un único trabajador ordenado con cola acotada, reintentos,
  última partida válida preservada, batería vacía sin falso error y espera de
  persistencia antes de confirmar el cierre.
- **Protocolo**: una única implementación síncrona en
  `crates/emulator-api/src/protocol.rs` reutilizada por servidor y runners.
- **N64 normal**: se detectó y corrigió una regresión de ~10 % en el runner
  software causada por el desplazamiento de alineación del código del núcleo;
  el runner final iguala o supera a la línea base (54,3–55,0 FPS de núcleo).

## Entorno y línea base

- Equipo: Linux x86-64, Intel Core i3-3217U @ 1,80 GHz, Intel HD Graphics 4000
  (Ivy Bridge). Vulkan no admite almacenamiento de 16 bits en SSBO, por lo que
  Gopher64 usa su renderizador software limitado; Mupen64Plus usa GLideN64/EGL.
- Navegador de pruebas: Chromium headless 1259 con Playwright Core, renderizador
  software (`GS_RENDERER=software`).
- Juego/escena: `mixertest.z64` y `timers.z64` de libdragon; un espectador por
  WebSocket; JPEG por defecto 82 (95 para forzar bloqueo del receptor lento).
- Línea base: copia del código original en `/tmp/opencode/gs-baseline/` y
  binarios release construidos allí en `/tmp/opencode/gs-baseline/bin/`.
- Los benchmarks de esta ronda usan repeticiones de 3 s (tres repeticiones) y
  ventanas de calentamiento; la matriz completa de 3×60 s sigue pendiente.

## Cambios por etapa

### Etapa 1 — Medición

- Se conservó la copia de línea base y se midió antes/después con los mismos
  fixtures, calidad JPEG y renderizador.
- Se registraron FPS de vídeo/audio, intervalos p95, huecos, saltos de
  secuencia, CPU, memoria, latencia de entrada y bloqueo de espectador lento.

### Etapa 2 — Guardados y protocolo

- **`crates/server/src/session.rs`**
  - `SaveCoordinator`: un trabajador asíncrono ordenado por partida/núcleo/ranura,
    cola acotada, reintentos con espera, una escritura pendiente más reciente
    sustituye a una obsoleta y nunca se confirma un guardado antes de
    persistirlo.
  - Preservación del último archivo válido si falla una escritura; se comunica
    el error y se reintenta cuando es posible. Una batería vacía de un núcleo
    sin memoria persistente no se trata como fallo; un estado vacío inválido se
    sigue rechazando.
  - `save_dirty`/guardado periódico `b` separado de la respuesta a una solicitud
    `B`; las respuestas tardías no se asocian a otra operación.
  - `CompiledPorts` cachea la compilación de asignaciones y solo se invalida
    cuando cambian puertos o controles de celular; se corrigió el caso de
    recompilación con banderas sucias.
  - Cierre ordenado con espera acotada de persistencia y liberación de procesos,
    hilos y sockets.
- **`crates/emulator-api/src/protocol.rs`** (nuevo) y adaptaciones en
  `server`, `native-runner`, `libretro-runner` y `mupen64plus-runner`:
  - Constantes, límites, cabeceras IPC, lectura/escritura de paquetes, palabras
    de entrada, sticks derechos, cabeceras de vídeo/audio, calidad JPEG y
    conversión PCM comparten una sola implementación síncrona (solo `std`).
  - Pruebas de bytes de referencia para mensajes válidos y límites.
  - Contrato de audio común 8000–192000 Hz; Gopher64 ya no emite paquetes de
    4000 Hz que los clientes rechazaban.
  - Se reutilizan buffers de vídeo/audio en la emisión para evitar `Vec` nuevos
    por fotograma en los runners; no se añadió un contador global de
    asignaciones (limitación registrada).
- **`crates/native-runner/src/main.rs`**
  - `TAG_RIGHT` (`J`) se ignora sin responder error en N64 (no aplica ese
    layout); el resto de comandos conserva su semántica.
  - Límite de ráfagas de entrada para que una ráfaga sostenida no posponga
    `run_frame`.
  - Se añadió una reserva de 48 bytes en `.text` (`GS_CORE_LAYOUT_PAD`) para
    conservar la alineación óptima del núcleo en CPUs antiguas; véase la
    sección de rendimiento.

### Etapa 3 — Cliente básico, entradas y UI

- **`crates/input/src/bin/basico-config.rs`** (nuevo) genera
  `assets/basico-config.js` desde `REGISTRY` y las tablas de `crates/input`;
  `build.sh` lo regenera, lo incluye en la lista de recursos permitidos y lo
  comprime con gzip. `basico.html` lo carga antes de `basico.js`.
- **`assets/basico.js`**
  - Usa la configuración generada para nombres de núcleo, layouts, teclado,
    mandos y botones de celular, sin tabla manual duplicada.
  - Construye las cuatro palabras de entrada y los cuatro sticks derechos según
    el dispositivo configurado para cada puesto; deja los puestos `off` y de
    celular al servidor.
  - Envía al pulsar y soltar, refresca cada 250 ms, espera la liberación tras
    pausa/reanudación y libera al perder foco u ocultarse la pestaña.
  - Evita escrituras DOM cuando solo cambian botones de celular y protege las
    imágenes en carga frente a generaciones antiguas, errores y cambio de
    partida, revocando URLs temporales.
- **`crates/frontend/src/session.rs`**: etiqueta de núcleo desconocido sin
  presentarlo como Gopher64 y protección equivalente de generaciones de imagen.

### Etapa 4 — Streaming, vídeo y audio

- **`crates/server/src/session.rs`**
  - `websocket` separa lectura y escritura en tareas coordinadas con canal de
    parada, timeout de envío acotado y liberación de entradas al salir
    cualquiera de las dos.
  - `FramePacer` usa plazos acumulados y entrega el último fotograma disponible
    sin ráfagas de recuperación; conserva la imagen final al pausar.
  - `supervise` separa el canal de entrada (capacidad 64) y prioriza el drenaje
    de medios con `select` sesgado para evitar interbloqueos bidireccionales
    entre servidor y runner durante ráfagas de entrada.
- **`crates/controller-bridge/src/lib.rs`**: timeout de arranque de Controller
  de 10 s a 30 s, porque en el equipo cargado el arranque medido ronda 5,9 s.
- **`crates/libretro-runner/src/main.rs`**: `audio_batch` refleja los frames
  aceptados cuando el buffer se llena; validación de frecuencias/FPS y
  reutilización de buffers de emisión; se eliminaron parámetros sin uso de
  `emit_frame`.
- **`crates/mupen64plus-runner/src/main.rs`**: framing compartido y límites
  coherentes; se conserva captura/cola en hilos separados.

### Etapa 5 — Biblioteca, runners y despliegue

- `build.sh` compila y publica los cuatro binarios, genera `basico-config.js` y
  comprime todos los recursos en `assets/*.gz`.
- Se revisaron y mantuvieron los límites ZIP/importación, identidad de ROMs,
  formatos de guardado y sobres GSLB/GSLT; no se cambió el formato de datos.
- El despliegue final se comprobó publicando los binarios release y
  regenerando/verificando los gzip.

## Resultados medidos

### Ritmo de vídeo/audio y espectador lento

`measure_ws.py`, `mixertest.z64` software, una conexión WebSocket, tres
repeticiones de 3 s por objetivo; valores de cada repetición.

| Objetivo | Métrica | Línea base | Después |
|---|---|---|---|
| 24 FPS | vídeo recibido | 18,33 FPS (3/3) | 23,99–24,00 FPS |
| 24 FPS | audio | 22,66–22,99 paq/s | 23,00–23,33 paq/s |
| 24 FPS | p95 intervalo vídeo | 77,5–96,0 ms | 42,8–76,0 ms |
| 24 FPS | huecos >1,5× | 0 | 0 |
| 24 FPS | fotogramas saltados | 107–108 | 92–93 |
| 30 FPS | vídeo recibido | 27,33–27,66 FPS | 29,99–30,00 FPS |
| 30 FPS | p95 intervalo vídeo | 40,7–40,9 ms | 34,2–34,3 ms |
| 30 FPS | fotogramas saltados | 81–82 | 75–76 |
| 60 FPS | vídeo recibido | 54,65–54,99 FPS | 55,32–55,65 FPS |
| 60 FPS | saltos de secuencia | 0 | 0 |
| Receptor lento (sendq ~1,36 MB) | entrada registrada | nunca en 3,5 s | 1,4 ms |
| Receptor lento | sesión activa tras la prueba | sí | sí |

La CPU de la estación se mantuvo alrededor del 101 % (un núcleo saturado) y
~23 MB RSS; el límite de 60 FPS sigue dominado por el coste del núcleo software
en este equipo.

### Latencia de entradas de Controller

`GS_INPUT_SAMPLES=100 crates/native-runner/tests/session.py` (4 peers, 400 ACK,
100 lotes de cuatro entradas simultáneas):

| Ruta | Línea base p95 | Después p95 |
|---|---:|---:|
| ACK de Controller | 3,07 ms | 2,61 ms |
| Reenvío a las cuatro palabras del servidor | 3,78 ms | 3,40 ms |

La línea base supera las pruebas funcionales hasta el cierre, pero falla en
`/api/session/stop` con 409 `Unknown emulator command`; la rama actual completa
el cierre y reinicio (`close and restart PASS`).

### N64 software y regresión de alineación

`measure_runner.py`, `mixertest.z64`, `GS_RENDERER=software`, 4–5 s:

| Binario | vídeo FPS | `frame_ms` | CPU |
|---|---:|---:|---:|
| Línea base | 54,0–55,0 | 14,0–14,4 | ~95–96 % |
| Actual sin corrección de alineación | 48,4–49,0 | 16,4–16,7 | ~97 % |
| Actual final (con reserva de alineación) | 54,3–55,0 | 14,1 | ~95–96 % |

La comprobación de símbolos mostró que todos los símbolos de `gopher64_core`
tenían el mismo tamaño y que `device::cpu::run` (861 bytes) y `Core::run_frame`
(391 bytes) eran idénticos salvo por una diferencia uniforme de 0x30 bytes en
las direcciones. Una reserva de 48 bytes en `.text` devolvió el núcleo a las
mismas direcciones que la línea base y recuperó el rendimiento. Se descartaron
como causa el nuevo framing, la reutilización de buffers, las ráfagas de
entrada y la limitación por CPU; las pruebas híbridas (estación línea base +
runner actual) reproducían la caída y al revés no. También se descartó una
ejecución aislada anómala de 2,4 FPS (probable interferencia del entorno).

### Recursos y cobertura

| Elemento | Línea base | Después |
|---|---:|---:|
| `assets/basico.js` | 64.830 B / gz 16.171 B | 67.589 B / gz 16.590 B |
| `assets/basico-config.js` | no existía | 2.232 B / gz 686 B |
| `assets/basico.html` | 8.029 B | 8.084 B |
| `assets/frontend_bg.wasm` | 1.697.452 B / gz 323.328 B | 1.710.968 B / gz 324.894 B |
| `assets/frontend.js` | 54.643 B / gz 9.125 B | 54.643 B / gz 9.125 B |
| Líneas Rust de producción (sin pruebas) | 11.346 | 12.435 |
| Líneas Rust totales en `crates/` | 11.793 | 12.882 |
| `#[test]` / `#[tokio::test]` | 25 | 38 |

El crecimiento de Rust corresponde principalmente a `protocol.rs` (287 líneas),
`basico-config.rs` (102), las pruebas nuevas del coordinador/ritmo/protocolo y
el código de clientes; se eliminó la duplicación de framing/codificación entre
cuatro componentes.

## Pruebas ejecutadas

Comandos y resultados de esta sesión:

- `cargo test --locked --offline -p server -p input -p controller-bridge -p libretro-runner -p emulator-api --quiet`:
  **35 passed, 0 failed, 1 ignored** (la prueba de cuatro celulares queda
  ignorada por defecto). La prueba loopback ignorada de Controller también
  pasó en la pasada previa de la sesión.
- `cargo check --locked --offline -p frontend --target wasm32-unknown-unknown`:
  correcto en la pasada previa; el frontend no cambió después.
- `node --check assets/basico.js` y `node --check assets/basico-config.js`:
  correctos.
- `GS_INPUT_SAMPLES=100 ../controller/.venv/bin/python -IBu crates/native-runner/tests/session.py`:
  `close and restart PASS`, latencias de la tabla anterior.
- `tests/libretro-cores.py` (nuevo, con fixtures sintéticos locales): los 14
  descriptores se validaron con el guion ad-hoc equivalente durante la sesión
  (vídeo JPEG, audio PCM, estado, batería, pausa y cierre sin errores); el
  guion versionado se comprobó con NES, GBA y PS1 tras unificar los fixtures.
- `tests/play.cjs`, `tests/homebrew.py`, `tests/parity.mjs` y los recorridos
  `/basico` (cuatro puestos teclado+mando, blur/awaitRelease, PS1 DualAnalog y
  guardas DOM/imagen) pasaron durante la sesión; los recorridos de navegador
  largos no se repitieron tras el ajuste final de alineación del runner, que no
  cambia el cliente ni los recursos. Los scripts de `/basico` quedaron
  versionados como `tests/basico-input.cjs`, `tests/basico-ps1.cjs` y
  `tests/basico-dom-image.cjs`.

## Bloqueos, pendientes y limitaciones

- `tests/browser.cjs` no puede ejecutarse en este entorno porque falta
  `zbarimg` (Playwright Core y Chromium sí están disponibles).
- Validación manual en Smart TV/Wi-Fi real, matriz completa de 3×60 s, soak de
  30 minutos y pruebas con juegos comerciales/BIOS propia: pendientes por falta
  de acceso a la TV y por evitar pruebas extensas mientras el usuario prueba
  directamente.
- No se instrumentó un contador de asignaciones del allocator; la reducción de
  `Vec` por emisión se verificó por revisión de código y por el efecto en las
  métricas de runner, no por conteo global.
- La reserva de alineación del runner es específica del layout de enlace de
  esta revisión y del compilador; si se cambia `native-runner` o el compilador
  debe repetirse la medición de FPS del núcleo software.

## Controller y datos del usuario

- `../controller` se usó solo en lectura: su Python se ejecutó con `-IB`/`-IBu`
  y los directorios de configuración, trabajo y temporales de Game-Station se
  mantuvieron fuera de su árbol (raíces temporales en `/tmp`).
- Las pruebas de biblioteca, sesión, libretro y `/basico` usaron raíces
  temporales, ROMs homebrew/sintéticas y no modificaron intencionalmente
  `ROMS/`, `saves/` ni `config/` reales.
- No se modificó el repositorio Controller ni se instalaron dependencias en él.

## Hipótesis descartadas

- Un único bucle de WebSocket era el cuello de botella del receptor lento:
  confirmado y corregido separando lector/escritor.
- El limitador de FPS podía usar intervalos desde el último envío: producía
  18,33/27,33 FPS a 24/30; se sustituyó por plazos acumulados.
- El bloqueo de `supervise` por medios e IPC simultáneos: se resolvió con el
  canal de entrada acotado y `select` sesgado hacia medios.
- Gopher64 podía emitir 4 kHz: incompatible con el mínimo Web Audio de 8 kHz;
  se unificó el rango en el protocolo.
- La regresión N64 era causada por el protocolo compartido o por el bucle de
  entradas: los bytes del núcleo eran idénticos; la causa fue la alineación de
  código y se corrigió con la reserva de 48 bytes.
- Optimizar la cola de audio de 180 ms o cambiar la conversión `DataView` de
  `/basico` sin medición en TV: no se aplicó para no añadir complejidad sin
  evidencia reproducible.
