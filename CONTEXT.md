# Contexto de Game-Station

Documento de referencia para continuar el desarrollo, integrar nuevas consolas y desplegar el repositorio en otro equipo.

## Estado actual

Game-Station es una consola web para una red local de confianza. El servidor Linux ejecuta los emuladores en procesos nativos aislados y transmite vídeo JPEG y PCM estéreo por WebSocket. El cliente principal es Rust/Leptos compilado a WebAssembly; `/basico` ofrece un cliente ligero sin WebAssembly para navegadores de TV. Controller se ejecuta opcionalmente como otro proceso, usando su propia configuración y enviando inputs directamente al servidor.

Consolas integradas: N64 (Gopher64 v1.2.6 con paraLLEl-RDP Vulkan/software y Mupen64Plus con OpenGL GLideN64, sin cambios en sus runners, entradas ni guardados), NES (Nestopia UE), SNES (bsnes), GB/GBC/GBA (mGBA), Mega Drive/Genesis (BlastEm), Master System/Game Gear (Gearsystem), PC Engine HuCard (Beetle PCE Fast), Neo Geo Pocket/Color (Beetle NGP), WonderSwan/Color (Beetle WonderSwan) y PlayStation 1 (Beetle PSX software). Nintendo DS, Saturn, Dreamcast, GameCube/Wii, arcade y los add-ons Sega CD, PC Engine CD y Famicom Disk System quedan fuera de alcance.

- La sesión es compartida y hay un juego activo a la vez.
- Se admiten hasta cuatro jugadores según el descriptor de cada consola, guardado de cartucho automático y cuatro ranuras de estado.
- Las ROMs, paquetes de disco y guardados permanecen en disco del servidor. La biblioteca identifica el contenido mediante SHA-256 de la ROM normalizada o del paquete PS1 (descriptor, muestras o hash completo de sus imágenes).
- El cliente funciona en HTTP sobre una IP LAN. La API Gamepad depende de la disponibilidad del navegador.
- N64 conserva el mapa de 14 bits y los ejes en los bytes altos. Los sistemas RetroPad usan los bits estándar de libretro 0–15; PS1 añade palanca izquierda y derecha (`DualAnalog`) mediante cuatro bytes extra en la entrada WebSocket y el paquete IPC `J`.
- Los núcleos libretro genéricos se cargan con `bin/libretro-runner` desde `bin/cores/*.so`; los binarios se fijan por SHA-256 en `scripts/install-cores.sh`.
- La importación masiva acepta un único ZIP mediante un extractor Rust propio con `flate2` y cola de trabajos en segundo plano. Los paquetes PS1 CUE/BIN/M3U se agrupan en `ROMS/PS1/<paquete>/`; el cambio de disco usa los callbacks `DISK_CALLBACKS` del núcleo, el comando `D` y el evento `M`.
- Las portadas se descargan de Libretro Thumbnails con `scripts/fetch_covers.py` y se guardan como `assets/covers/<sha256>.png`; la biblioteca usa grid 3:4 y portada de reserva.
- En el equipo de desarrollo con Intel HD 4000 se validó N64 con Mupen64Plus/GLideN64; Gopher64 Vulkan requiere una GPU con almacenamiento de 16 bits en SSBO (en ese equipo cae al renderizador software limitado, demasiado lento para uso normal). Los núcleos libretro se validaron con ROMs sintéticas legales y homebrew: vídeo, audio, estados, batería, pausa y cierre; PS1 se probó con CUE/BIN sintético, M3U multidisco y cambio de disco.
- Consulta [los resultados históricos de N64](research/benchmarks/native/README.md), incluida la cobertura y las limitaciones, y el [informe de la ronda FIO](INFORME_FIO.md) para cambios, medidas antes/después y pendientes.
- El protocolo IPC y la codificación de medios comunes viven en `crates/emulator-api/src/protocol.rs`; `/basico` carga `assets/basico-config.js`, generado desde `REGISTRY` y `crates/input` por `crates/input/src/bin/basico-config.rs`.
- Controller es un proyecto independiente. Game-Station usa su entorno Python, su interfaz existente y un adaptador aislado. Las ampliaciones de consolas no requieren modificar su repositorio.

El diseño vigente es el de [AUDITORIA_Y_CAMBIOS.md](AUDITORIA_Y_CAMBIOS.md). Los experimentos WASM del núcleo y la ingeniería inversa original se conservan para consulta y pruebas de paridad.

## Mapa de código

| Ruta | Responsabilidad |
|---|---|
| `crates/launcher` | Arranque HTTP, configuración LAN y cierre coordinado de procesos. |
| `crates/server/src/library.rs` | Registro, validadores por sistema, paquetes PS1, importación ZIP/archivo, índice, carátulas y persistencia. |
| `crates/server/src/archive.rs` | Extractor ZIP acotado (ZIP32 almacenado/deflate, rechazo de traversal/enlaces/cifrado/ZIP64). |
| `crates/server/src/session.rs` | Selección del runner, supervisión, comandos de partida, cambio de disco, inputs y streaming. |
| `crates/server/src/lib.rs` | API HTTP, subidas en streaming, `/api/import-archive`, validación de Host/Origin y recursos estáticos. |
| `crates/emulator-api/src/lib.rs` y `protocol.rs` | Contrato de emulación, 16 descriptores de consolas, layouts de entrada y protocolo IPC/codificación de medios compartidos. |
| `crates/native-runner` | Implementación del runner N64 y codificación JPEG/PCM. |
| `crates/libretro-runner` | Frontend libretro headless común: carga `.so`, vídeo/audio, input_state, guardados GSLB/GSLT, discos y estados. |
| `crates/mupen64plus-runner` | Runner N64 con OpenGL GLideN64. |
| `emulators/gopher64/core` | Emulación CPU, RSP, periféricos, audio y estados N64. |
| `emulators/gopher64/core/native-rdp` | Adaptador C++ al renderizador Vulkan de referencia. |
| `crates/input` | Conversión de teclado, Gamepad y botones de Controller a entradas del núcleo. |
| `crates/controller-bridge` | Supervisión de Controller y recepción de los cuatro celulares. |
| `crates/frontend` y `assets` | Biblioteca, grid de portadas, importación ZIP, controles, pausa con discos, navegación TV y diagnóstico; `basico.*` es el cliente ligero. |
| `scripts/install-cores.sh` y `scripts/fetch_covers.py` | Instalación de núcleos Buildbot fijados por SHA-256 y descarga de portadas de Libretro Thumbnails. |
| `research` y `tests` | Evidencias, procedimientos de reproducción, pruebas y benchmarks. |

## Consolas y núcleos

| Sistema | Núcleo / `.so` | Carpeta | Layout de entrada | Extensiones |
|---|---|---|---|---|
| N64 | Gopher64 / Mupen64Plus (`native-runner`, `mupen64plus-runner`) | `N64` | N64 | `z64`, `v64`, `n64` |
| NES | Nestopia UE (`nestopia_libretro.so`) | `NES` | RetroPad | `nes` |
| SNES | bsnes (`bsnes_libretro.so`) | `SNES` | RetroPad | `sfc`, `smc` |
| GB / GBC / GBA | mGBA (`mgba_libretro.so`) | `GB`, `GBC`, `GBA` | RetroPad | `gb`, `gbc`, `gba` |
| Mega Drive | BlastEm (`blastem_libretro.so`) | `Genesis` | RetroPad | `md`, `gen`, `smd` |
| Master System / Game Gear | Gearsystem (`gearsystem_libretro.so`) | `Master System`, `Game Gear` | RetroPad | `sms`, `gg` |
| PC Engine | Beetle PCE Fast (`mednafen_pce_fast_libretro.so`) | `PC Engine` | RetroPad | `pce` |
| NGP / NGPC | Beetle NGP (`mednafen_ngp_libretro.so`) | `Neo Geo Pocket`, `Neo Geo Pocket Color` | RetroPad | `ngp`, `ngc` |
| WonderSwan / WSC | Beetle WonderSwan (`mednafen_wswan_libretro.so`) | `WonderSwan`, `WonderSwan Color` | RetroPad | `ws`, `wsc` |
| PS1 | Beetle PSX (`mednafen_psx_libretro.so`) | `PS1` | DualAnalog | `chd`, `cue`, `m3u` |

Los núcleos se instalan en `bin/cores/` mediante `scripts/install-cores.sh` con URL y SHA-256 fijados. `libretro-runner` recibe `GS_CORE_LIBRARY`, `GS_CORE_ID`, `GS_CORE_SYSTEM`, `GS_SYSTEM_DIR` (`bios/`), `GS_SAVE_DIR`, `GS_PLAYERS` y `GS_INPUT_LAYOUT`, y habla el mismo protocolo IPC que el runner N64. Guarda la batería y los estados en sobres versionados `GSLB`/`GSLT` con FNV-64 y nombre de núcleo; el servidor los persiste con slot cualificado (`battery.<core>`, `state1.<core>`). N64 mantiene `battery`, `state1…state4` sin cualificar.

PS1 usa `RomSource::File` y nunca carga el disco en RAM para lanzar la sesión; `/api/rom/{id}` rechaza PS1. Los paquetes se guardan en `ROMS/PS1/<nombre>/` con CUE/BIN/M3U/CHD aplanados y el escaneo oculta CUE/CHD referenciados por una M3U. `ps1_paths` recorre un nivel de subcarpetas; la identidad combina el descriptor con muestras cabeza/cola de imágenes y hash completo para CHD suelto. El núcleo Beetle PSX usa OpenBIOS integrado si no hay BIOS; se recomienda copiar una BIOS propia (`scph5501.bin`, `scph5500.bin` o `scph5502.bin`) en `bios/`. No se distribuyen BIOS ni ROMs.

## Importación masiva y portadas

- Las subidas se transmiten en streaming a un temporal privado dentro de `ROMS/` (`stream_to_temp`), por lo que un disco o ZIP grande no se carga entero en memoria. Límite de `/api/import-archive`: 4 GiB−1 y 4096 entradas; `/api/import` aplica el tamaño máximo del descriptor.
- `archive::extract_zip` solo acepta ZIP32 clásico con entradas almacenadas (0) o deflate (8), comprueba CRC y tamaño, rechaza ZIP64, cifrado, enlaces simbólicos, traversal, rutas duplicadas y métodos no soportados, ignora `__MACOSX`/archivos ocultos y extrae extensiones compatibles más acompañantes (`bin`, `img`, `iso`, audio, `sub`, `ccd`) a un directorio temporal oculto que se elimina al terminar.
- `Library::import_archive` procesa primero M3U, después CUE y finalmente ROMs/CHD sueltos; los miembros de un paquete consumido no se reimportan; las listas incompletas se marcan como fallidas. Los duplicados se detectan por identidad y sobreviven a la reapertura. Cada importación actualiza `config/library-index.json` antes de lanzar la búsqueda de portada.
- Portadas: `fetch_covers.py` deduce el sistema desde la ruta relativa a `ROMS/` (también para paquetes PS1 en subcarpeta), prueba variantes GoodTools→No-Intro y `Named_Boxarts`/`Named_Snaps`, valida PNG y escribe con permisos 0644. El servidor lo lanza al importar/listar o con **Buscar portadas** (`--force`).

## Incorporar otra consola

## Incorporar otra consola

### 1. Seleccionar y validar el núcleo

Elige un emulador compatible con la licencia del proyecto. Identifica versión, commit, licencia de código y licencias de sus dependencias. Conserva la procedencia y, cuando sea necesario adaptar o reconstruir componentes, registra la investigación en `research/`. Para núcleos existentes, utiliza fuentes fijadas y una referencia nativa para comparar CPU, gráficos, audio, entradas y persistencia.

Cada núcleo debe poder funcionar en Linux headless y tener un camino de ejecución sin depender del navegador, del escritorio gráfico ni de los dispositivos de entrada globales. Verifica primero juegos homebrew libres y/o ROMs propias suministradas por el usuario.

### 2. Implementar el núcleo y registrarlo

Para núcleos libretro, reutiliza `crates/libretro-runner`: añade el `.so` a `scripts/install-cores.sh` con su SHA-256 y crea un `CoreDescriptor` en `REGISTRY` con `library = Some("..._libretro.so")` y `runner = "libretro-runner"`. Solo los núcleos nativos con contrato propio (como N64) necesitan código bajo `emulators/<sistema>/` y un crate runner específico; también pueden participar procesos compatibles con el protocolo IPC.

Añade el `CoreDescriptor` con identificador estable, sistema, subcarpeta de ROMs, runner, librería, layout de entrada, relación de aspecto, número de jugadores, controles, capacidades de guardado, extensiones y versión. Mantén `playable = false` hasta validar la implementación.

`build.sh` compila y publica los runners en `bin/` y llama a `scripts/install-cores.sh` para instalar los `.so` en `bin/cores/`. El servidor selecciona el runner y la librería registrados; `STATION_RUNNER` es una opción de diagnóstico para sustituir el ejecutable. `launcher` comprueba la presencia de `libretro-runner`, `bin/cores/` y avisa de los núcleos que falten.

### 3. Biblioteca y guardados

Amplía `identify` en `library.rs` para validar y normalizar los formatos de cada sistema y detectar su temporización sin reutilizar posiciones de cabecera propias de N64. El escaneo ya recorre las subcarpetas declaradas por `REGISTRY`. La importación utiliza las extensiones registradas. Si varios sistemas comparten extensiones, incorpora una selección inequívoca por sistema o identificación de formato.

Mantén la identidad por contenido, rechaza tamaños o formatos inválidos y conserva la escritura atómica de guardados. Los nuevos núcleos libretro ya usan sobres versionados `GSLB`/`GSLT` con identificación de núcleo; N64 conserva su formato. Las partidas de cartucho tienen una ruta independiente de las ranuras de estado. Para discos grandes existen `stream_to_temp`, `RomSource::File`, paquetes PS1 y el extractor ZIP; si añades otro formato de disco, reutiliza ese camino y añade un validador/paquete en `library.rs`.

### 4. Protocolo de runner

El contrato real se documenta en `crates/emulator-api/src/lib.rs` y se implementa en `crates/native-runner/src/main.rs`. El runner arranca con tres argumentos en orden: ruta de socket Unix privado, ruta de ROM normalizada y ruta de batería opcional. Se conecta al socket creado por el servidor. Los mensajes tienen etiqueta de un byte, longitud u32 little-endian y carga útil.

| Dirección | Etiquetas y significado |
|---|---|
| Servidor → runner | `I` cuatro palabras de entrada (16 bytes), `J` palancas derechas para cuatro jugadores (8 bytes), `P` pausa/reanuda, `B` exporta batería, `S` captura estado, `L` restaura estado, `D` cambia disco (u32), `X` guarda y termina. |
| Runner → servidor | `R` backend listo, `V` JPEG, `A` PCM, `T` métricas, `K` confirmación, `B` respuesta de batería, `b` guardado periódico, `S` estado, `M` índice y total de discos, `E` error de comando y `F` error fatal. |

El servidor envía al navegador por `/api/stream` los mensajes de estado JSON y los datos binarios de medios. Vídeo: tipo 1, secuencia u32, ancho y alto u16, bytes JPEG. Audio: tipo 2, secuencia u32, frecuencia u32 y PCM estéreo i16 intercalado. Los valores multibyte están en little-endian. El cliente reutiliza este transporte y la relación de aspecto declarada por cada juego.

El runner supervisado debe responder a comandos en límites de fotograma, guardar al cerrar, evitar colas ilimitadas y devolver errores controlados. El servidor aplica tiempos de espera y puede terminar y reemplazar un runner que falle.

### 5. Entradas e interfaz

`PlayerInput` contiene `buttons: u16`, `x/y` (palanca izquierda) y `rx/ry` (palanca derecha) como `i8`. En el navegador se envían 24 bytes por WebSocket: las cuatro palabras RetroPad/N64 (16 bytes) y cuatro pares x/y para las palancas derechas (8 bytes). El servidor valida y almacena `right` por jugador; solo lo reenvía al runner con `J` cuando el layout es `DualAnalog` y el puerto pertenece a un mando físico (`padN`). Los acoplamientos digitales de celular usan las etiquetas RetroPad/N64 en `crates/input`; los ejes de mando se convierten con zona muerta y signo libretro (Y positiva hacia abajo). En N64 se conserva la máscara de 14 bits y los ejes en los dos bytes altos; en PS1 el dispositivo se expone como Analog Controller (`0x105`) y Beetle PSX decide por base de datos si degrada a mando digital.

Las etiquetas e instrucciones de la interfaz se generan desde `REGISTRY`: selector de sistemas, extensiones, número de jugadores, relación de aspecto y fila de controles. Tanto el cliente WASM como `/basico` comparten la API, el WebSocket y el CSS de biblioteca. El launcher comprueba `assets/frontend_bg.wasm`, los runners y los núcleos declarados.

No dupliques la UI ni el servidor completo para cada consola. El cliente de vídeo, la biblioteca, el supervisor, la navegación de TV y la conexión de celulares se comparten.

### 6. Pruebas de aceptación para nuevos núcleos

- Arranque de fixtures libres con comparación de vídeo, audio, temporización e inputs frente a una referencia.
- Identificación, importación, rechazo de archivos inválidos, deduplicación, renombre y conservación de los guardados.
- Uso de todos los tipos de control compatibles y liberación de entradas al desconectar.
- Guardado periódico/al cierre, estados válidos y corruptos, restauración a partir de un proceso nuevo.
- Cambio entre varios juegos y consolas, sin recargar el navegador; recuperación tras un error del runner.
- Reproducción por IP LAN, fullscreen adecuado, sonido, FPS y latencia medidos. Prueba continua de 30 minutos.

## Desplegar en Ubuntu Server desde un clon limpio

El repositorio contiene el código adaptado y los manifiestos necesarios. El `.gitignore` excluye ROMs, guardados, configuración local, carátulas, binarios compilados, herramientas descargadas y el checkout externo de Gopher64. Esos archivos pueden mantenerse en el equipo de desarrollo o trasladarse por separado. El primer arranque necesita compilar, y la primera instalación de dependencias requiere acceso a Internet.

### Dependencias

En un servidor Ubuntu con Linux x86-64 y una GPU compatible con Vulkan, instala las herramientas de compilación y el controlador apropiado. Para AMD/Intel con Mesa, los paquetes siguientes proporcionan las herramientas básicas, el cargador Vulkan y los drivers Mesa, incluido lavapipe.

```sh
sudo apt update
sudo apt install -y build-essential git curl pkg-config gzip python3 libvulkan1 mesa-vulkan-drivers vulkan-tools
```

Instala Rust mediante rustup (https://rustup.rs/) y utiliza un toolchain estable actualizado que sea compatible con las dependencias fijadas en `Cargo.lock`. Los crates propios declaran Rust 1.92 como mínimo; una dependencia puede exigir una versión superior. Con Rust disponible:

```sh
rustup target add wasm32-unknown-unknown
cargo install wasm-bindgen-cli --version 0.2.129 --locked
```

El usuario que ejecuta Game-Station necesita poder acceder a su dispositivo de renderizado Vulkan. Se puede comprobar el adaptador con `vulkaninfo --summary`. Para NVIDIA utiliza su controlador Vulkan adecuado. En servidores sin GPU, lavapipe puede renderizar por CPU con rendimiento dependiente del equipo.

### Recuperar la dependencia de paraLLEl-RDP

Desde la raíz del clon de Game-Station, en el servidor:

```sh
mkdir -p research/upstream
git clone --branch v1.2.6 --depth 1 --recurse-submodules \
  --shallow-submodules https://github.com/gopher64/gopher64.git \
  research/upstream/gopher64
test "$(git -C research/upstream/gopher64 rev-parse HEAD)" = 511f261f3a014eafb59db77e623594d0b4d12bab
git -C research/upstream/gopher64 submodule status --recursive
```

El commit de paraLLEl-RDP standalone es `15a327d636f9c975faa2380eec2b3394993f9086`. El resto de submódulos y su procedencia están en [research/upstream/README.md](research/upstream/README.md). El checkout debe conservar esos commits: el adaptador C++ extrae secciones concretas del fuente original durante el build. Si ya tienes un checkout compatible en otra carpeta, puedes indicar su ruta absoluta mediante `GOPHER64_UPSTREAM`.

### Compilar y comprobar

```sh
./build.sh
GS_RENDERER=vulkan STATION_HOST=0.0.0.0 STATION_PORT=8787 ./game-station
```

El script genera `bin/game-station`, `bin/native-runner`, `bin/mupen64plus-runner`, `bin/libretro-runner` y los recursos frontend en `assets/`, y llama a `scripts/install-cores.sh` para descargar los núcleos libretro fijados por SHA-256 en `bin/cores/` (requiere Internet la primera vez). El lanzador imprime las URLs LAN. Abre en la TV la dirección correspondiente a la IP del servidor con el puerto 8787. Las rutas de datos se crean al iniciar. Para una comprobación desde otra terminal en el propio servidor:

```sh
curl --fail http://127.0.0.1:8787/api/games
curl --fail http://127.0.0.1:8787/api/session
```

La biblioteca estará vacía en un clon nuevo. Importa ROMs propias desde la interfaz o `/importar` (incluyendo un ZIP masivo) o copia archivos compatibles a la subcarpeta correspondiente de `ROMS/` (`N64`, `NES`, `SNES`, `GB`, `GBC`, `GBA`, `Genesis`, `Master System`, `Game Gear`, `PC Engine`, `Neo Geo Pocket`, `Neo Geo Pocket Color`, `WonderSwan`, `WonderSwan Color` o `PS1`). Para PS1, copia tu BIOS legal en `bios/` si quieres usar la BIOS original en vez de OpenBIOS. Para migrar tus partidas copia también `saves/` y, si necesitas sus carátulas o configuración, `assets/covers/` y la configuración local pertinente. Mantén esos datos fuera de Git. Los archivos de guardado requieren la misma identidad de ROM y, para estados completos, el mismo núcleo/backend compatible; los guardados libretro llevan además el nombre del núcleo en el sobre.

Para usar celulares, prepara Controller con su entorno Python y sus archivos web en una carpeta independiente. Establece `CONTROLLER_DIR=/ruta/a/controller` al lanzar Game-Station. Su puerto predeterminado es 8081. Sin Controller siguen disponibles los controles locales del navegador.

Permite el puerto TCP 8787 desde tu LAN y, si usas celulares, el 8081. Game-Station valida Host y Origin y permite configurar nombres de host adicionales con `STATION_ALLOWED_HOSTS`. Para instalarlo como servicio systemd, utiliza el directorio del clon como `WorkingDirectory`, el lanzador `game-station` como `ExecStart` y un usuario con permisos sobre los datos y Vulkan. Consulta [README.md](README.md) para las variables de configuración.

### Pruebas en el clon

```sh
cargo test --locked --offline -p server -p input -p controller-bridge -p libretro-runner -p emulator-api
cargo check --locked --offline -p frontend --target wasm32-unknown-unknown
python3 -I tests/libretro-cores.py
```

Las pruebas del servidor incluyen `archive::tests` (ZIP real con entradas almacenadas/deflate, rechazo de traversal, cifrado, enlaces, ZIP64, CRC y límites), `tests/archive_http.rs` (importación HTTP de NES/GBA/CUE/BIN/M3U, deduplicación, rechazo de nombres y ZIP maliciosos) y `tests/isolation.rs`. La biblioteca usa `ROMS/`, `saves/`, `config/` y `assets/covers/`; un clon nuevo crea estas carpetas al arrancar. Para validar los núcleos libretro se usaron ROMs sintéticas legales y homebrew con el runner y con la app completa: se comprobaron vídeo JPEG, audio PCM, pausa, estados, batería y cierre en las 14 entradas libretro (incluidos GB/GBC/GBA, SNES, Genesis, SMS/GG, PCE, NGP/NGPC, WS/WSC y PS1). PS1 se probó con CUE/BIN sintético y M3U de dos discos, cambio de disco y guardado de estado de 16 MiB. En el despliegue temporal se validaron además `/`, `/importar`, `/basico`, portadas reales de los 8 juegos N64, importación ZIP por HTTP y sesiones NES/GBA/PS1/N64 Mupen64Plus.

Las pruebas históricas con ROMs homebrew usan cinco binarios libres que se compilaron localmente desde libdragon, commit `e356bf3f56f7afbf7e5246329562f145965cfdfc`. La carpeta ignorada `research/tools/libdragon/examples` puede reconstruirse con el toolchain de libdragon, o copiarse por separado desde el equipo donde se ejecutaron las pruebas. Se necesitan `helloworld/helloworld.z64`, `joypadtest/joypadtest.z64`, `rdpqdemo/rdpqdemo.z64`, `timers/timers.z64` y `mixertest/mixertest.z64`. No es necesario instalar Ghidra, rust-anything ni libdragon para compilar Game-Station o para jugar ROMs propias.

Con esos fixtures, ejecuta `python3 tests/homebrew.py`. Para reproducir las pruebas de sesión y LAN de [README.md](README.md), instala también las dependencias de prueba indicadas allí (Python con websockets, Brave/Chromium y Playwright Core); las pruebas de los cuatro celulares requieren el Controller independiente. Para las pruebas históricas de WASM, recompila primero el artefacto correspondiente, pues los binarios generados quedan fuera de Git.

### Comprobación de portabilidad realizada

Se preparó una copia temporal con todos los archivos que Git admite según el `.gitignore`, sin ROMs, configuración, partidas, recursos generados ni binarios del proyecto. Se compiló correctamente con la caché de Cargo, la versión fijada de Gopher64 y wasm-bindgen 0.2.129 disponibles en el equipo de desarrollo. En esa copia, la biblioteca vacía respondió por HTTP, se importó el homebrew libre helloworld, se recibió vídeo JPEG mediante Vulkan headless a 59,19 FPS de núcleo y se comprobó el guardado de cartucho y el cierre.

Sobre la build actual se validó además un despliegue temporal con biblioteca nueva: se sirvieron `/`, `/importar`, `/basico`, `/assets/*` y `/api/import-qr`; se comprobaron las 8 portadas reales de N64 y la descarga manual (`COVERS 8 0`); se subió por HTTP un ZIP con NES, GBA, CUE/BIN y M3U de dos discos (4 importados, 1 fallido, deduplicación correcta al repetir y rechazo de traversal); se jugaron sesiones NES, GBA, PS1 multidisco y N64 con Mupen64Plus/GLideN64 con vídeo, audio, pausa, estados, batería y cierre; y se recorrió la interfaz WASM y `/basico` con Chromium/Playwright, incluyendo subida ZIP desde el cliente ligero, teclado RetroPad y cambio de disco PS1. La instalación de dependencias y el arranque en el Ubuntu Server de destino deben reproducirse allí, especialmente la disponibilidad del dispositivo Vulkan/GL.

## Gestión del repositorio

Conserva los manifiestos `Cargo.toml` y `Cargo.lock`, código de los crates, fuentes adaptadas, licencias, scripts, pruebas y documentación. Los checkouts externos se recuperan de los commits fijados. Los archivos de ejecución, perfiles de análisis crudos, registros y herramientas descargadas se conservan localmente y se reconstruyen cuando hagan falta. Los informes de resultados y los scripts de investigación se versionan; algunos registros enlazados en dichos informes solo existen en el equipo donde se ejecutaron las pruebas.

Antes de preparar el commit, revisa los archivos candidatos con `git status --short` y `git ls-files --others --exclude-standard`. El repositorio de Game-Station es independiente del repositorio Controller.
