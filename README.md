# Game-Station

Consola web local para televisores y navegadores. El servidor Linux ejecuta los emuladores en procesos nativos aislados y transmite vídeo JPEG y audio PCM estéreo por WebSocket. Admite teclado, mandos físicos y celulares mediante Controller.

Consolas incluidas:

| Sistema | Núcleo | Carpeta de ROMs | Formatos |
|---|---|---|---|
| Nintendo 64 | Gopher64 v1.2.6 (Vulkan paraLLEl-RDP o software) y Mupen64Plus (OpenGL GLideN64) | `ROMS/N64` | `.z64`, `.v64`, `.n64` |
| NES | Nestopia UE | `ROMS/NES` | `.nes` |
| SNES | bsnes | `ROMS/SNES` | `.sfc`, `.smc` |
| Game Boy / Color / Advance | mGBA | `ROMS/GB`, `ROMS/GBC`, `ROMS/GBA` | `.gb`, `.gbc`, `.gba` |
| Mega Drive / Genesis | BlastEm | `ROMS/Genesis` | `.md`, `.gen`, `.smd` |
| Master System / Game Gear | Gearsystem | `ROMS/Master System`, `ROMS/Game Gear` | `.sms`, `.gg` |
| PC Engine (HuCard) | Beetle PCE Fast | `ROMS/PC Engine` | `.pce` |
| Neo Geo Pocket / Color | Beetle NGP | `ROMS/Neo Geo Pocket`, `ROMS/Neo Geo Pocket Color` | `.ngp`, `.ngc` |
| WonderSwan / Color | Beetle WonderSwan | `ROMS/WonderSwan`, `ROMS/WonderSwan Color` | `.ws`, `.wsc` |
| PlayStation 1 | Beetle PSX (render software) | `ROMS/PS1` | `.chd`, `.cue`+`.bin`, `.m3u` |

Nintendo 64 conserva sus runners, el renderizado Vulkan de Gopher64, el mapa de entradas y el formato de guardados. Se recomienda Mupen64Plus en equipos sin soporte Vulkan completo para paraLLEl-RDP. No están incluidas Nintendo DS, Saturn, Dreamcast, GameCube/Wii, arcade ni los add-ons Sega CD, PC Engine CD o Famicom Disk System.

Para preparar un clon en otro servidor, consultar [CONTEXT.md](CONTEXT.md).

## Iniciar

Desde el directorio de Game-Station:

```sh
./build.sh
./game-station
```

`./build.sh` compila el frontend WebAssembly y los runners nativos, regenera los recursos de `assets/` y publica `bin/game-station`, `bin/native-runner`, `bin/mupen64plus-runner` y `bin/libretro-runner`. También ejecuta `scripts/install-cores.sh`, que descarga los núcleos libretro fijados por SHA-256 desde Libretro Buildbot a `bin/cores/` (solo necesita Internet la primera vez o si falta algún núcleo).

Abre una de las URLs LAN que imprime el servidor, por ejemplo `http://192.168.1.50:8787`, desde un navegador de la misma red. El navegador solo necesita WebAssembly para la interfaz, WebSocket, imágenes JPEG y Web Audio. En el propio servidor también puedes abrir `http://127.0.0.1:8787`. Para navegadores de TV sin WebAssembly está el cliente ligero `/basico`, con biblioteca, portadas, importación ZIP, controles y cambio de disco.

Para usar el puerto 8087 en una sesión, ejecuta `STATION_PORT=8087 ./game-station` y abre `http://IP-DE-LA-CONSOLA:8087` en la TV. Escanea el QR de inicio desde un celular conectado a la misma red. J1 mueve la selección con la cruceta, elige con **A** y vuelve con **B**. Desde **Jugadores** puedes invitar a J2–J4 y cambiar el dispositivo asignado a cada jugador. La TV recuerda las asignaciones personalizadas.

En **Biblioteca**, **Importar juegos** muestra un QR para elegir archivos desde el celular. También permite arrastrar archivos o elegir varios a la vez en el dispositivo. La TV actualiza el catálogo al terminar cada importación. Puedes buscar por nombre con el teclado en pantalla, filtrar por consola o región y marcar favoritos con la estrella de cada juego. Las carátulas se muestran en un grid 3:4 con portada de reserva si no hay imagen.

En el celular de J1, abre **☰ → Volver al menú principal** para regresar a Inicio en la TV. Si hay una partida, queda en pausa. Selecciona el mismo juego para retomarla.

En el mismo menú ☰ de J1 están **Escape · Pausar juego**, que pausa la partida y abre el menú de pausa igual que `Esc` en la TV, y **Perfil de juego**, con los perfiles NES, SNES, GB/GBC, GBA, PS1, N64 y N64 Pokémon Stadium. Al iniciar una partida se elige automáticamente el perfil de su consola; J1 puede cambiarlo a mano con una advertencia y el perfil automático se restaura al iniciar otro juego.

Durante la partida, **Start + Select** en J1 o **Esc** en la TV abre la pausa. Desde ahí puedes continuar, ajustar el volumen, guardar el cartucho, guardar o cargar una de cuatro ranuras, cambiar de disco en juegos PS1 multidisco, cambiar a pantalla completa y cerrar la partida. El vídeo ocupa la ventana y conserva la relación de aspecto del juego. Si el navegador exige un gesto local para el sonido o la pantalla completa nativa, usa **Activar audio** o **Pantalla completa** desde la pausa en la TV. En **Más → Diagnóstico** puedes consultar FPS, cola de audio y latencia de entrada.

## Importación

- **ROMs sueltas**: se validan y guardan en la subcarpeta del sistema correspondiente. Los formatos admitidos aparecen en la pantalla de importación.
- **Importación masiva**: sube un único archivo `.zip` desde la interfaz o `/importar`. Se extraen únicamente las extensiones compatibles y sus archivos acompañantes, y la biblioteca agrupa automáticamente ROMs, paquetes CUE/BIN y listas M3U. El resumen muestra importados, duplicados y fallidos.
- **Límites del ZIP**: ZIP clásico de 32 bits (sin ZIP64), compresión almacenada o deflate, hasta 4 GiB−1 y 4096 entradas. Se rechazan ZIP cifrados, rutas con traversal, enlaces simbólicos, rutas duplicadas, CRC incorrecto y compresión no soportada. Los ZIP con más de 4 GiB no se admiten; usa CHD o divide la colección.
- **PlayStation 1**: sube un `.chd` suelto o incluye los paquetes `.cue`+`.bin` o `.m3u` con todos sus discos dentro del ZIP. Las listas M3U pueden combinar CUE/BIN y CHD; en la pausa aparecen los botones **Disco anterior** y **Disco siguiente**. Un CUE/BIN/M3U suelto necesita sus archivos acompañantes, por lo que debe ir en un ZIP o copiarse como paquete completo.
- **BIOS de PlayStation 1**: se recomienda copiar tu propia BIOS (obtenida legalmente de tu consola) en `bios/scph5501.bin` (NTSC-U), `bios/scph5500.bin` (NTSC-J) o `bios/scph5502.bin` (PAL). El núcleo incluye OpenBIOS como respaldo, pero algunos juegos necesitan la BIOS original. Game-Station no distribuye BIOS ni ROMs.

La biblioteca identifica cada juego por el SHA-256 de su contenido (o del paquete de disco y sus imágenes); el índice en `config/library-index.json` evita recalcular hashes innecesariamente. Los guardados de cartucho y las cuatro ranuras de estado se encuentran en `saves/`. Los núcleos libretro usan sobres versionados `GSLB`/`GSLT` con suma de comprobación y separación por núcleo; N64 conserva su formato y sus slots históricos. En PS1 las tarjetas de memoria y el RTC se guardan en el sobre de batería del núcleo.

## Portadas

`scripts/fetch_covers.py` descarga portadas de Libretro Thumbnails (`Named_Boxarts` y, como respaldo, `Named_Snaps`) y las guarda como `assets/covers/<sha256>.png`. Traduce etiquetas GoodTools a No-Intro (`(J)` → `(Japan)`, quita `[!]`, etc.). Se ejecuta automáticamente al importar y al actualizar la biblioteca, o manualmente:

```sh
python3 scripts/fetch_covers.py --root . --force
```

En la interfaz, **Biblioteca → Buscar portadas** actualiza todas las carátulas en segundo plano. Si un juego no tiene portada se muestra una portada de reserva generada por la interfaz. Las portadas descargadas y las ROMs están ignoradas por Git.

## Controles

- **N64**: se conserva el mapa histórico: `WASD` para cruceta, `IJKL` para C, `Espacio`/`Z`/`X` para botones, `Q`/`E` para L/R, `Enter` para Start y flechas para la palanca.
- **RetroPad** (NES, SNES, GB/GBC/GBA, Mega Drive, Master System, Game Gear, PC Engine, NGP/NGPC, WonderSwan/WSC y botones de PS1): flechas para dirección, `Z` = B, `X` = A, `A` = Y, `S` = X, `Q`/`E` = L/R, `Enter` = Start y `Shift derecho` = Select.
- **PlayStation 1**: además de lo anterior, un mando físico usa la palanca izquierda y la palanca derecha como analógicas. En el celular, los controles táctiles envían los botones RetroPad; el mando físico aporta los ejes analógicos.
- **Pausa**: `Esc`/Atrás en la TV o `Start + Select` en J1. La sesión es compartida y hay un solo juego activo a la vez. Las consolas de un jugador ignoran los puertos adicionales.

## Servidor y configuración

- `STATION_HOST` (predeterminado `0.0.0.0`): escucha en la LAN. Para uso exclusivamente local, usa `127.0.0.1`.
- `STATION_PORT` (8787) y `PHONE_PORT` (8081): puertos TCP; 0 solicita un puerto libre.
- `STATION_ALLOWED_HOSTS`: autoridades HTTP adicionales separadas por comas, incluyendo el puerto si corresponde. Útil para un nombre DNS local o proxy inverso que conserva Host.
- `CONTROLLER_DIR`: ruta a Controller y su entorno Python existente. Si está ausente, siguen disponibles teclado y mandos físicos.
- `GS_RENDERER`: se aplica a Gopher64. Por defecto intenta Vulkan con fallback al renderizador software limitado; `vulkan` exige Vulkan y `software` fuerza el renderizador software. Mupen64Plus usa OpenGL GLideN64 y se selecciona en **Ajustes** para N64.
- `GS_JPEG_QUALITY`: calidad de compresión JPEG, de 40 a 95 (82 por defecto).
- `GS_STREAM_FPS`: límite de fotogramas por segundo enviados a cada cliente WebSocket (5 a 60, 60 por defecto). El cliente ligero `/basico` pide 30 FPS por defecto y permite `/basico?fps=24` o `/basico?fps=60`.
- `GS_MUPEN64PLUS_RESOLUTION`: resolución de captura de Mupen64Plus (`320x240` por defecto para reducir CPU y latencia; por ejemplo `640x480` para más nitidez).

El renderizador headless no necesita un escritorio gráfico. Para compilar necesitas Rust (con el objetivo `wasm32-unknown-unknown`), `wasm-bindgen` 0.2.129, un compilador C++, Python 3 para instalar núcleos y portadas, y las fuentes y dependencias locales de paraLLEl-RDP bajo `research/upstream/gopher64`. Para N64 con Vulkan se requiere una GPU con soporte de almacenamiento de 16 bits en SSBO; Mesa también ofrece lavapipe por CPU, con rendimiento dependiente del hardware. Mupen64Plus usa EGL/OpenGL.

Game-Station está pensado para una LAN de confianza. El servidor valida Host y Origin y restringe la descarga directa de ROMs y guardados a loopback. Un proceso emulador aislado se supervisa y reemplaza al cambiar de partida. El guardado de cartucho periódico y al cierre reduce el riesgo de perder progreso si falla un juego. Ctrl+C o SIGTERM detiene la partida y el Controller creado por Game-Station.

En Ubuntu Server, puedes usar un servicio systemd con un usuario que tenga acceso al directorio de Game-Station, a `bin/cores`, a `bios/` y al dispositivo de renderizado. Configura tu firewall para permitir 8787/TCP desde la LAN y 8081/TCP si usas Controller. No hace falta HTTPS para la reproducción por IP.

## Pruebas

```sh
cargo test --locked --offline -p server -p input -p controller-bridge -p libretro-runner -p emulator-api
cargo check --locked --offline -p frontend --target wasm32-unknown-unknown
../controller/.venv/bin/python crates/native-runner/tests/session.py
python3 -I tests/libretro-cores.py
PLAYWRIGHT_CORE=/ruta/a/playwright-core BRAVE=/ruta/a/chromium GS_RENDERER=software node tests/basico-input.cjs
PLAYWRIGHT_CORE=/ruta/a/playwright-core BRAVE=/ruta/a/chromium GS_RENDERER=software node tests/basico-ps1.cjs
PLAYWRIGHT_CORE=/ruta/a/playwright-core BRAVE=/ruta/a/chromium GS_RENDERER=software node tests/basico-dom-image.cjs
STATION_PORT=8087 PLAYWRIGHT_CORE=/ruta/a/playwright-core node tests/browser.cjs
TEST_LAN=1 PLAYWRIGHT_CORE=/ruta/a/playwright-core node tests/play.cjs
VULKAN_STATE=1 sh emulators/gopher64/core/test_state.sh
python3 tests/homebrew.py
node tests/parity.mjs
```

Las pruebas del servidor incluyen extracción ZIP real, límites y rechazo de archivos maliciosos, importación HTTP de NES/GBA/CHD/CUE/BIN/M3U, deduplicación, guardados cualificados por núcleo y los mapeos N64/RetroPad/DualAnalog. `tests/libretro-cores.py` valida los 14 descriptores libretro con ROMs sintéticas legales (vídeo JPEG, audio PCM, estados, batería, pausa y cierre); PS1 usa CUE/BIN sintético sin BIOS externa. Los scripts `tests/basico-*.cjs` cubren los cuatro puestos, blur/liberación, PS1 DualAnalog, guardas de imagen y escrituras DOM. La prueba de mandos usa Controller, Brave/Chromium, Playwright y `zbarimg` para leer los QR renderizados a 720p y 1080p. Las pruebas de integración crean bibliotecas temporales con ROMs homebrew libres de `research/tools/libdragon/examples`. Para repetir las mediciones de inputs usa `GS_INPUT_SAMPLES=100`; para la prueba continua usa `GS_SOAK_SECONDS=1800` con `tests/play.cjs`. Los resultados de la ronda FIO están en [INFORME_FIO.md](INFORME_FIO.md) y los históricos en [research/benchmarks/native/README.md](research/benchmarks/native/README.md). Los registros nativos y las evidencias de ingeniería inversa se conservan en `research/benchmarks/native`, `research/rea` y `research/decompilation`. Las pruebas históricas del núcleo WASM siguen disponibles en el árbol de investigación. La compatibilidad depende de cada juego, el backend y la capacidad del hardware. Los estados guardados completos son específicos del núcleo, la ROM y el backend.

Los componentes derivados de Gopher64 conservan GPLv3 y procedencia en `LICENSE` y sus fuentes. Los núcleos libretro descargados conservan sus licencias respectivas; los ejemplos y herramientas mantienen sus licencias originales.
