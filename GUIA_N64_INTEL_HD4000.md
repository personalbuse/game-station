# Nintendo 64 con Intel HD 4000 en Game-Station

Guía para el servidor `dabuma@192.168.1.27`, con Ubuntu, Intel Core i3-3217U (2 núcleos, 4 hilos a 1,8 GHz), Intel HD Graphics 4000, 2 GB de RAM y 4 GB de swap. Game-Station está instalado en `~/gaming/Game-Station` y Controller en `~/gaming/controller`.

## Objetivo y punto de partida

El renderizador Vulkan paraLLEl-RDP de Game-Station exige almacenamiento de 16 bits en SSBO. El controlador Intel HASVK de este equipo no ofrece esa característica. Lavapipe ejecuta Vulkan por CPU y en las pruebas dejó de producir fotogramas. El backend experimental de software de Game-Station presenta gráficos incompletos.

La alternativa que vamos a evaluar es Mupen64Plus con GLideN64 (OpenGL y emulación gráfica de alto nivel). También probaremos Glide64Mk2, disponible como paquete Ubuntu, para comparar ambos plugins. El objetivo es aprovechar la GPU física y medir la fluidez con las ROM existentes.

Esta guía permite instalar y probar los emuladores independientes y especifica cómo incorporarlos posteriormente a Game-Station. La versión actual de Game-Station todavía requiere implementar el nuevo runner para ofrecerlos desde la TV.

## 1. Acceso al servidor y preparación

Desde el computador de administración:

```bash
ssh dabuma@192.168.1.27
```

Los siguientes comandos se ejecutan en el servidor. Si hay una partida abierta en Game-Station, guárdala y ciérrala. Si ya creaste el servicio de systemd, detenlo durante las mediciones:

```bash
sudo systemctl stop game-station
```

Si todavía lo ejecutas desde una terminal, detenlo con Ctrl+C en esa terminal.

Crea un espacio de trabajo de pruebas con una configuración y guardados independientes:

```bash
mkdir -p ~/gaming/n64-opengl-test/{config,saves,screenshots,logs}
cd ~/gaming/n64-opengl-test
```

Las ROM se leerán desde el catálogo existente. Los nuevos guardados se escribirán dentro de este espacio.

## 2. Paquetes y permisos

```bash
sudo apt update
sudo apt install -y \
  mupen64plus-ui-console \
  mupen64plus-audio-sdl \
  mupen64plus-input-sdl \
  mupen64plus-rsp-hle \
  mupen64plus-video-glide64mk2 \
  mesa-utils libgl1-mesa-dri \
  xserver-xorg xinit xauth xterm \
  x11vnc sysstat
sudo usermod -aG render,video dabuma
```

Si APT no encuentra los paquetes de Mupen64Plus, comprueba que el repositorio Universe esté habilitado (`sudo add-apt-repository universe`, seguido de `sudo apt update`).

Cierra la sesión SSH e inicia otra. Verifica:

```bash
id
ls -l /dev/dri/
test -r /dev/dri/renderD128 && test -w /dev/dri/renderD128 && echo "Acceso al dispositivo de renderizado OK"
command -v mupen64plus
```

[Paquete Glide64Mk2 de Ubuntu 26.04](https://packages.ubuntu.com/resolute/mupen64plus-video-glide64mk2).

## 3. Crear una sesión gráfica para usar la GPU física

Mupen64Plus con su frontend SDL habitual necesita una sesión gráfica para crear el contexto OpenGL. Podemos utilizar Xorg con una terminal sola, sin instalar un escritorio completo.

Si el servidor tiene una pantalla conectada, inicia sesión como dabuma en una consola física (por ejemplo, Ctrl+Alt+F2) y ejecuta:

```bash
startx /usr/bin/xterm -- :1 -nolisten tcp
```

Mantén Xorg y xterm abiertos durante las pruebas. Dentro de ese xterm ejecuta:

```bash
glxinfo -B
```

Busca `direct rendering: Yes`, un nombre de renderizador Intel HD Graphics 4000 / IVB GT2 y la versión OpenGL. Si aparece llvmpipe, la prueba sigue utilizando CPU.

Si tienes una sesión Xorg ya existente, puedes usar su terminal directamente. Evita Xvfb y el reenvío X11 de SSH (`ssh -X`) para medir la GPU del servidor, ya que el contexto obtenido puede utilizar renderizado por software o depender del equipo cliente.

### Ver esa sesión desde otro equipo

Si puedes iniciar Xorg localmente y prefieres controlar la prueba de forma remota, ejecuta dentro de xterm:

```bash
x11vnc -storepasswd
x11vnc -display "$DISPLAY" -localhost -rfbport 5901 -rfbauth "$HOME/.vnc/passwd" -forever &
```

Desde tu computador abre el túnel SSH:

```bash
ssh -N -L 5901:127.0.0.1:5901 dabuma@192.168.1.27
```

Con un cliente VNC, conéctate a `127.0.0.1:5901`. Podrás interactuar con xterm y observar los juegos. Cierra la conexión VNC durante la medición final de rendimiento para evitar sumar su carga de captura y codificación.

Si el servidor carece de monitor conectado, puede ser necesario conectarle uno temporalmente o utilizar un adaptador HDMI que simule una pantalla para iniciar Xorg con modosetting. La ejecución totalmente headless será parte de la integración mediante EGL. Una sesión Xvfb no demuestra que funcione la GPU física.

## 4. Primera prueba con Mupen64Plus y Glide64Mk2

Desde la terminal de la sesión gráfica:

```bash
cd ~/gaming/n64-opengl-test
find ~/gaming/Game-Station/ROMS/N64 -maxdepth 1 -type f
mupen64plus --help
```

Elige una ROM propia (por ejemplo, un juego 3D que antes presentaba gráficos negros). Sustituye el nombre en esta variable:

```bash
ROM="$HOME/gaming/Game-Station/ROMS/N64/NOMBRE_REAL.z64"
test -f "$ROM"
GLIDE64="$(dpkg -L mupen64plus-video-glide64mk2 | grep '/mupen64plus-video-glide64mk2\.so$' | head -n 1)"
printf '%s\n' "$GLIDE64"
test -f "$GLIDE64"
```

Si el paquete utiliza otro nombre, consulta `dpkg -L mupen64plus-video-glide64mk2` y usa la ruta de su biblioteca .so.

Ejecuta:

```bash
mupen64plus \
  --gfx "$GLIDE64" \
  --emumode 2 \
  --resolution 320x240 \
  --configdir "$HOME/gaming/n64-opengl-test/config" \
  --set "Core[SaveSRAMPath]=$HOME/gaming/n64-opengl-test/saves" \
  --set "Core[SaveStatePath]=$HOME/gaming/n64-opengl-test/saves" \
  "$ROM" 2>&1 | tee logs/glide64mk2.log
```

En una sesión sin audio local disponible, puedes anteponer `SDL_AUDIODRIVER=dummy` para comprobar primero los gráficos. Para medir la reproducción de audio, repite la prueba con el plugin SDL y una salida de audio funcional.

El modo de emulación 2 utiliza el recompilador dinámico. Cierra la partida con Esc. Si el juego funciona, prueba también a 640x480 cambiando `--resolution`.

La configuración del emulador se crea en `config/mupen64plus.cfg`. Consulta los controles en su sección `[Input-SDL-Control1]` y utiliza un teclado o mando local para recorrer menús y escenas reales.

[Documentación de la consola Mupen64Plus](https://github.com/mupen64plus/mupen64plus-ui-console).

## 5. Instalar GLideN64

Primero consulta si tu Ubuntu ofrece el plugin directamente:

```bash
apt-cache search gliden64
```

Si encuentras un paquete para el plugin independiente de Mupen64Plus, instálalo y localiza su archivo .so con `dpkg -L NOMBRE_DEL_PAQUETE`.

Si el plugin no figura en APT, compílalo desde el repositorio oficial. La configuración sin interfaz Qt y con un solo proceso de compilación reduce el consumo de RAM.

```bash
cd ~/gaming/n64-opengl-test

sudo apt install -y \
  cmake git build-essential pkg-config \
  libgl-dev libglu1-mesa-dev libegl-dev \
  libpng-dev libfreetype-dev zlib1g-dev libzstd-dev \
  libsdl2-dev

git clone --recurse-submodules https://github.com/gonetz/GLideN64.git
git -C GLideN64 rev-parse HEAD | tee logs/gliden64-commit.txt

cmake -S GLideN64/src -B GLideN64/build \
  -DCMAKE_BUILD_TYPE=Release \
  -DMUPENPLUSAPI=ON \
  -DMUPENPLUSAPI_GLIDENUI=OFF \
  -DNOHQ=ON \
  -DCMAKE_INSTALL_PREFIX="$HOME/gaming/n64-opengl-test/gliden64-install" \
  -DCMAKE_POLICY_VERSION_MINIMUM=3.10

cmake --build GLideN64/build --parallel 1
cmake --install GLideN64/build
```

La compilación puede tardar bastante en el i3. Si CMake informa que falta una dependencia, instala el paquete de desarrollo que indique y repite la configuración. La opción `NOHQ` deshabilita el procesamiento de texturas de alta calidad, innecesario para esta prueba.

Localiza y comprueba la biblioteca:

```bash
GLIDEN64="$(find "$HOME/gaming/n64-opengl-test/gliden64-install" -iname '*video*gliden64*.so' -print -quit)"
printf '%s\n' "$GLIDEN64"
test -f "$GLIDEN64"
ldd "$GLIDEN64"
find "$HOME/gaming/n64-opengl-test/gliden64-install" -iname '*.ini'
```

Si `ldd` muestra una biblioteca ausente, resuélvela antes de ejecutar el emulador. Conserva los archivos INI de GLideN64 instalados por CMake. Para una compilación sin Qt, el plugin busca su configuración en el directorio de datos compartidos de Mupen64Plus o en el directorio de datos de usuario. Prepara una carpeta de datos compartidos que incluya los archivos de Mupen64Plus y el INI del plugin compilado (si utilizaste un paquete de distribución, sustituye la segunda ruta por la que indique `dpkg -L`):

```bash
mkdir -p "$HOME/gaming/n64-opengl-test/data"
cp -a /usr/share/mupen64plus/. "$HOME/gaming/n64-opengl-test/data/"
cp -a "$HOME/gaming/n64-opengl-test/gliden64-install/share/mupen64plus/." "$HOME/gaming/n64-opengl-test/data/"
```

Comprueba las rutas con `find` si CMake utilizó otra ubicación de instalación.

Fuentes: [proyecto GLideN64](https://github.com/gonetz/GLideN64), [opciones de compilación](https://github.com/gonetz/GLideN64/blob/master/src/CMakeLists.txt) y [releases oficiales](https://github.com/gonetz/GLideN64/releases). Si prefieres evitar la compilación, los releases con un binario Linux Mupen64Plus CLI x64 compatible pueden instalarse en la carpeta de pruebas. Registra la versión exacta del archivo que utilices.

## 6. Probar GLideN64

En la sesión gráfica, define de nuevo `ROM` y `GLIDEN64` si cambiaste de terminal. Ejecuta:

```bash
cd ~/gaming/n64-opengl-test
mkdir -p config-gliden64

mupen64plus \
  --gfx "$GLIDEN64" \
  --emumode 2 \
  --resolution 320x240 \
  --configdir "$HOME/gaming/n64-opengl-test/config-gliden64" \
  --datadir "$HOME/gaming/n64-opengl-test/data" \
  --set "Core[SaveSRAMPath]=$HOME/gaming/n64-opengl-test/saves" \
  --set "Core[SaveStatePath]=$HOME/gaming/n64-opengl-test/saves" \
  --set 'Video-GLideN64[ShowFPS]=True' \
  --set 'Video-GLideN64[ShowVIS]=True' \
  --set 'Video-GLideN64[ShowPercent]=True' \
  "$ROM" 2>&1 | tee logs/gliden64.log
```

Los contadores de pantalla pueden depender de la versión del plugin. Si aparecen, registra FPS, VI/s y porcentaje de velocidad. Comprueba en el registro el nombre del renderizador y la inicialización de OpenGL.

Si el plugin intenta crear un contexto OpenGL superior al soportado por la HD 4000, comprueba primero el límite real con `glxinfo -B`. Utilizar una versión que admita el contexto disponible o Glide64Mk2 es preferible a simular una versión superior de OpenGL mediante variables de Mesa.

## 7. Medir el rendimiento

Prueba los mismos tres juegos con ambos plugins, con resolución 320x240 y durante al menos cinco minutos cada uno. Elige escenas jugables, además de la pantalla de título.

Abre otra terminal SSH en paralelo:

```bash
free -h
pgrep -a mupen64plus
pidstat -u -r -p "$(pgrep -n -x mupen64plus)" 2
```

Si `pgrep` devuelve un nombre diferente, toma el PID del proceso de la lista con `ps aux | grep mupen64plus` y pásalo directamente a pidstat. Guarda una muestra en un archivo si quieres conservar la medición:

```bash
pidstat -u -r -p PID_REAL 2 60 | tee ~/gaming/n64-opengl-test/logs/rendimiento.txt
```

Para obtener imágenes comparables de forma automática puedes usar la opción `--testshots 300,900,1800` con Mupen64Plus y el plugin seleccionado. Añade también `--sshotdir "$HOME/gaming/n64-opengl-test/screenshots"`. La consola termina tras la última captura si alcanza los fotogramas pedidos. Utiliza la sesión gráfica acelerada y una ROM que arranque sin intervención. Algunas imágenes de intros o transiciones pueden ser negras de forma legítima.

Anota los resultados:

| Juego | Plugin | Resolución | VI/s o velocidad % | Fallos gráficos | Audio | RAM |
|---|---|---|---|---|---|---|
| Juego 1 | Glide64Mk2 | 320x240 | | | | |
| Juego 1 | GLideN64 | 320x240 | | | | |
| Juego 2 | Glide64Mk2 | 320x240 | | | | |
| Juego 2 | GLideN64 | 320x240 | | | | |
| Juego 3 | Glide64Mk2 | 320x240 | | | | |
| Juego 3 | GLideN64 | 320x240 | | | | |

Busca una velocidad cercana al 100 % (unas 60 VI/s en NTSC y 50 en PAL). Los FPS de dibujo dependen del juego y pueden ser inferiores. Comprueba que no existan largos bloqueos, grandes áreas negras ni cortes continuos de audio. Deja margen de CPU para codificar y enviar vídeo desde Game-Station.

## 8. Integrar el backend en Game-Station una vez validado

Esta fase requiere cambios de código. Puede hacerse directamente sobre la copia del repositorio del servidor. Consulta primero `CONTEXT.md` para conocer su arquitectura.

### 8.1. Preparar dependencias y proteger los datos

Guarda o cierra cualquier partida y crea una copia de seguridad de los datos existentes:

```bash
cd ~/gaming/Game-Station
tar -czf "$HOME/gaming/game-station-datos-$(date +%Y%m%d-%H%M%S).tar.gz" saves config
```

Instala los encabezados de desarrollo de Mupen64Plus (`libmupen64plus-dev` si está disponible; consulta `apt-cache search mupen64plus`). Fija el commit o versión del núcleo y los plugins que hayan pasado las pruebas. Conserva sus licencias y procedencia.

### 8.2. Crear el runner de Mupen64Plus

Agrega un crate dedicado, por ejemplo `crates/mupen64plus-runner`, integrado en el workspace. Reutiliza:

- `crates/emulator-api` para los mensajes e inputs de cuatro jugadores.
- `crates/native-runner` como referencia del transporte IPC, JPEG, PCM, estados y guardado.
- `crates/server/src/session.rs` para el supervisor y selección de emulador.

Carga la biblioteca del núcleo y los plugins mediante su API oficial. Inicializa el núcleo, conecta el plugin gráfico elegido y el RSP HLE, abre la ROM normalizada y ejecuta la sesión. Crea plugins internos de entrada y audio o adaptadores equivalentes para recibir las cuatro palabras de input y publicar PCM. Asegura la liberación de botones al pausar, reanudar o desconectar.

Para ejecutar el emulador en un servidor sin sesión gráfica permanente, implementa la extensión de vídeo mediante `CoreOverrideVidExt`, con un contexto EGL compatible con Mesa y la HD 4000. Comprueba qué plataformas EGL del dispositivo están disponibles y valida las funciones y versiones de OpenGL requeridas por el plugin. Si el plugin depende de una ventana SDL, adapta esa ruta o utiliza inicialmente una sesión Xorg acelerada para verificar la integración.

Obtén el vídeo desde los callbacks del núcleo y la lectura del framebuffer del plugin (por ejemplo, `ReadScreen2`). Verifica orientación de filas, tamaño y sincronización del contexto. Codifica a JPEG y publica el vídeo y el PCM por el IPC ya existente. Mantén los límites de recursos y evita que una cola de frames bloquee el emulador.

[API oficial de frontend Mupen64Plus](https://mupen64plus.org/wiki/index.php/Mupen64Plus_v2.0_Core_Front-End).

### 8.3. Selección y persistencia

Amplía los descriptores en `crates/emulator-api/src/lib.rs` para representar dos backends N64 que compartan el mismo catálogo:

- Gopher64 con paraLLEl-RDP.
- Mupen64Plus con el plugin OpenGL validado.

Adapta `crates/server/src/session.rs` para elegir el runner según el backend configurado y `crates/frontend/src/app.rs` para seleccionarlo desde Ajustes, usando Gopher64 como valor predeterminado para las instalaciones existentes. En este servidor se podrá guardar la preferencia Mupen64Plus. La identidad SHA-256 de la ROM debe seguir estable.

Añade el runner al proceso de compilación de `build.sh`. Guarda baterías y estados de cada backend con identificación explícita para impedir sobrescrituras accidentales. Para compartir guardados de cartucho entre emuladores, comprueba por separado el formato y los tipos de memoria (EEPROM, SRAM, FlashRAM y Controller Pak); implementa conversión solamente cuando se haya validado.

### 8.4. Validación de Game-Station en el servidor

Compila primero el runner y prueba su protocolo, después:

```bash
cd ~/gaming/Game-Station
cargo test --locked -p server -p input -p controller-bridge
./build.sh
STATION_PORT=8087 PHONE_PORT=8081 ./game-station
```

El nuevo backend todavía debe implementar sus opciones de configuración antes de que este arranque pueda seleccionarlo desde la TV.

Comprueba en `http://192.168.1.27:8087`:

- Arranque de distintos juegos e imágenes correctas con OpenGL acelerado.
- Velocidad, vídeo y audio durante al menos 30 minutos.
- QR, los cuatro celulares y las acciones de menú de J1.
- Pausa, reanudación, guardados de cartucho y cuatro ranuras de estado.
- Cambio entre juegos y manejo de fallos, con recuperación de la biblioteca.
- Configuraciones antiguas y retorno al backend Gopher64 cuando se elija.

Actualiza systemd solo después de confirmar la selección persistente del backend nuevo. Controller se sigue ejecutando mediante el adaptador de Game-Station y su directorio independiente.

## 9. Decisión según los resultados

Si GLideN64 logra suficiente fluidez, priorízalo. Si Glide64Mk2 resulta más ligero y renderiza correctamente tus juegos, también es un candidato válido. Si ambos quedan lejos de la velocidad esperada con aceleración Intel, sustituir el servidor por uno más potente probablemente sea más eficaz que dedicar tiempo a la integración.

Conserva `~/gaming/n64-opengl-test/logs` y las capturas como evidencia para tomar esa decisión. Cuando termines las pruebas, puedes volver a iniciar el servicio actual con `sudo systemctl start game-station` si ya estaba instalado.

