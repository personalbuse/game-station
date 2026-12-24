# FIO — Prompt de implementación para Game-Station

## Objetivo y criterio de éxito

Actúa como responsable de mantenimiento y rendimiento de Game-Station. Trabaja desde la raíz del proyecto. Implementa, prueba y documenta mejoras por etapas. **Reduce la duplicación y el trabajo por fotograma y por pulsación, mantén la experiencia de N64 en modo normal y mide si mejora la respuesta de los controles y la continuidad del audio en `/basico`.**

El usuario juega en una Smart TV. N64 funciona bien en modo normal. En básico es jugable, con retraso de controles o cortes de audio. La validación de desarrollo ya cubre otros emuladores. Se desconoce el modelo de TV, el navegador, la conexión, el juego, el backend N64 y el origen de las entradas afectadas. Identifica esos datos cuando estén disponibles. Empieza con ambos tipos de entrada y una prueba local reproducible.

Prioriza una simplificación que elimine al menos una implementación duplicada del protocolo y una tabla manual del cliente básico. Mide el código eliminado, el coste de ejecución y la cobertura. Corrige primero los fallos reproducibles que amenacen el progreso de una partida. Mantén cambios pequeños y reversibles. Si una propuesta añade complejidad sin una mejora demostrable, descártala.

## Límites de trabajo

- Modifica únicamente Game-Station. **`../controller` es una dependencia estable de solo lectura.** En Linux la ruta real está en minúsculas. Respeta `CONTROLLER_DIR` si está definido. No edites, instales, actualices, recompiles ni limpies nada allí, incluidos `.venv`, `dist`, perfiles, cachés y archivos generados. No ejecutes comandos de mantenimiento en esa carpeta.
- Usa el puente local para cualquier ajuste de integración. Para las pruebas, monta Controller en solo lectura cuando sea posible y usa su Python existente con `-IB` o `-IBu`. Verifica que los directorios de configuración, trabajo y temporales de la instancia estén fuera de Controller. Si falta una dependencia, registra el bloqueo y continúa con pruebas aisladas.
- Conserva los cambios previos del usuario. Comprueba el estado del repositorio antes de editar. Si faltan metadatos de Git, conserva una copia temporal de los archivos afectados y compara los cambios con ella. Trabaja con una raíz de pruebas temporal, puertos libres, ROMs homebrew o autorizadas y copias de guardados. Evita usar la biblioteca real, las invitaciones activas y los perfiles de producción.
- Mantén los dos clientes, la selección de backend, la sesión compartida, las asignaciones, las cuatro ranuras y los formatos de guardado existentes. Conserva las rutas, los mensajes y el comportamiento de los clientes actuales. Respeta las licencias, los avisos de procedencia y los experimentos de investigación. Evita cambios masivos de formato, dependencias nuevas sin justificación y modificaciones de código externo.

## Arquitectura que debes verificar

La auditoría inicial fue estática. Los puntos de entrada siguientes corresponden al árbol revisado. Contrasta cada hallazgo con el código actual antes de actuar. Usa `README.md` y `CONTEXT.md` como referencias de arranque. `AUDITORIA_Y_CAMBIOS.md` y `research/benchmarks/native/README.md` contienen antecedentes. El registro de núcleos y los binarios actuales amplían la cobertura descrita en esos documentos.

**Comprobaciones iniciales del 24 de diciembre de 2026.** Terminaron con código de salida 0 `cargo test --locked --offline -p server -p input -p controller-bridge --quiet` y `node --check assets/basico.js`. La prueba de cuatro celulares está marcada como ignorada por defecto.

### Cobertura documentada en la revisión posterior

Los resultados siguientes proceden de [CONTEXT.md](CONTEXT.md) y [README.md](README.md). Úsalos como referencia de regresión. Registra por separado las pruebas que repitas y los resultados obtenidos en la TV.

- **Libretro.** Se probaron los 14 descriptores con ROMs sintéticas y homebrew, con vídeo JPEG, audio PCM, pausa, estados, batería y cierre. PS1 se probó con CUE/BIN sintético, M3U de dos discos, cambio de disco y un estado de 16 MiB. La prueba sintética se realizó sin BIOS externa. Comprueba aparte los juegos que requieran una BIOS propia.
- **N64.** En Intel HD 4000 se validó Mupen64Plus con GLideN64. En ese equipo Gopher64 recurre al renderizador software limitado por falta de soporte Vulkan para almacenamiento de 16 bits en SSBO. En otra prueba de portabilidad, un clon temporal con Vulkan y el homebrew `helloworld` alcanzó 59,19 FPS de núcleo. Usa ese dato solo para esa configuración.
- **Integración.** El despliegue temporal cubrió NES, GBA, PS1 multidisco y N64 con Mupen64Plus. Chromium/Playwright recorrió los clientes WASM y básico, incluida la carga ZIP desde básico, el teclado RetroPad y el cambio de disco PS1. La importación HTTP registró cuatro juegos importados y un fallo, con deduplicación al repetir. También se comprobaron ocho portadas de N64.
- **Pendiente de medir.** Prioriza la latencia de controles y los cortes de audio de la Smart TV, la comparación de ambos clientes en el mismo equipo y las combinaciones de juego, dispositivo y backend que falten en la matriz.

| Área | Flujo y archivos |
| --- | --- |
| Arranque | `game-station` lanza `bin/game-station`. `crates/launcher/src/main.rs` resuelve la raíz, los puertos, Controller y el cierre. `build.sh` compila frontend WASM, comprime recursos, compila los tres runners y publica los binarios. |
| Cliente normal | `assets/index.html` carga `detect.js` y `start.js`. El frontend Rust/Leptos usa `crates/frontend/src/app.rs` para la UI y `session.rs` para vídeo, audio, entradas y diagnóstico. |
| Cliente básico | `detect.js` redirige a `/basico` si falla la prueba mínima de WebAssembly. `assets/basico.html`, `basico.js` y `basico.css` funcionan sin WASM. Conserva la compatibilidad con navegadores de TV antiguos. |
| Servidor | `crates/server/src/lib.rs` sirve HTTP, recursos, SSE y biblioteca. `session.rs` supervisa un proceso por partida, recibe comandos y distribuye medios por `/api/stream`. El servidor emula y codifica una vez para los espectadores. |
| Biblioteca | `crates/server/src/library.rs` valida, identifica e importa juegos, administra carátulas, ajustes y guardados. `archive.rs` extrae ZIP en un área temporal. Los datos viven en `ROMS/`, `saves/`, `bios/`, `assets/covers/` y `config/`. |
| Contratos | `crates/emulator-api/src/lib.rs` contiene `REGISTRY`, `CoreDescriptor` e `InputLayout`. `crates/input/src/lib.rs` define las asignaciones de teclas, mandos, celulares y conversión de ejes. |
| N64 | `crates/native-runner/src/main.rs` usa el núcleo derivado de Gopher64 1.2.6 en `emulators/gopher64/core`, con paraLLEl-RDP/Vulkan o software limitado. `crates/mupen64plus-runner` usa Mupen64Plus, EGL, GLideN64 y plugins propios. Identifica el backend efectivo antes de medir. |
| Otras consolas | `crates/libretro-runner/src/main.rs` carga bibliotecas de `bin/cores`. `scripts/install-cores.sh` instala nueve bibliotecas compartidas por catorce descriptores. La existencia del archivo solo confirma que está instalado. |

### Controller y rutas de entrada

Lee `../controller/server.py`, `game.py` y el código de teléfono solo para entender el contrato. `crates/controller-bridge/src/lib.rs` inicia el adaptador embebido con `../controller/.venv/bin/python -IBu`. El adaptador importa `server.create_app`, usa un teclado en memoria y configura cuatro puestos con teclas distintas. Preserva las distribuciones del teléfono. La instancia escribe `config/controller.json` de Game-Station. El menú adicional se inyecta en memoria desde `phone-menu.js`.

- **Celular** → WebSocket de Controller → `Inputs.set` y `emit` → `adapter.py` → JSON por stdout → `Bridge::subscribe()` → `player_words` → runner. El navegador recibe estados por SSE para navegación y UI. Mide la ruta de juego independientemente de esa UI.
- **Teclado o mando de TV** → cliente web → `/api/stream` → `SessionManager::input` → asignación de puestos → runner. Un cliente activo posee las entradas locales hasta liberación, desconexión o vencimiento del plazo de un segundo.
- El puente publica `running`, `address`, cuatro QR, `connected`, `controls` y `home_request`. El SSE omite los QR. Trata los códigos y las invitaciones como privados. `watch` conserva el último estado y puede agrupar transiciones. Controller puede prolongar pulsaciones breves. Mide pérdidas antes de modificar el puente.
- Comprueba J1–J4, pulsaciones simultáneas, cambio de dispositivo, desconexión, reconexión, cierre y reinicio. Verifica que J1 pueda volver al inicio dejando la partida en pausa y que un fallo del puente libere todos los botones. Mantén el juego con teclado o mando cuando Controller esté ausente.

### Contratos que deben sobrevivir al refactor

- IPC por socket Unix entre servidor y runner. Encabezado de un byte de tipo y longitud `u32` little-endian, seguido del cuerpo. El servidor limita los paquetes a 64 MiB. Verifica los límites de cada receptor antes de compartir código.
- `R` indica disponibilidad, `V` vídeo, `A` audio, `T` estadísticas, `I` entradas y `J` stick derecho. Conserva los comandos de pausa, guardado, carga, cambio de disco y cierre. Distingue `b` periódico de `B` solicitado y conserva el emparejamiento de respuestas y errores.
- WebSocket de medios con cabecera de nueve bytes. Vídeo de tipo 1, secuencia `u32`, ancho y alto `u16`, JPEG. Audio de tipo 2, secuencia `u32`, frecuencia `u32`, PCM16 estéreo intercalado. Todo little-endian. El estado viaja como JSON.
- Entradas de 16 bytes para cuatro palabras `u32` o 24 bytes con cuatro valores `u16` adicionales para el stick derecho. Mantén los límites de ejes y las diferencias entre N64, RetroPad y DualAnalog. Prueba paquetes parciales, tamaños inválidos, extremos, desconexión y vuelta a cero.
- Conserva la identificación de juegos y la compatibilidad de guardados. Gopher64 usa los nombres históricos `<id>.battery` y `<id>.state1` a `state4`. Mupen64Plus y Libretro añaden el identificador del backend. Libretro usa sobres versionados `GSLB` para batería y RTC y `GSLT` para estados, con identificador de núcleo y comprobación FNV-64. Respeta también la ranura histórica `state` donde esté admitida.

## Etapa 1 — Medir antes de cambiar

Registra la versión del código, compilación release, CPU, GPU, renderizador efectivo, backend, juego, región, escena, resolución, dispositivo, navegador, red y número de espectadores. Usa `rdpqdemo`, `timers` y `mixertest` de libdragon cuando estén disponibles. Repite una secuencia de entradas y una escena con movimiento y sonido.

1. Compara `/` y `/basico` con sus ajustes predeterminados. Después iguala el límite de envío a 30 FPS en ambos. Prueba `/basico?fps=24`, `30` y `60` con la misma calidad JPEG. El límite del cliente básico predeterminado es 30. El servidor usa `GS_STREAM_FPS` por defecto cuando falta el parámetro, con valor predeterminado 60. Registra el valor efectivo.
2. Ejecuta tres repeticiones por configuración, con 15 segundos de calentamiento y 60 segundos de medición. Compara un espectador, dos espectadores con límites distintos y un cliente lento. Mantén fija la calidad `GS_JPEG_QUALITY` y la resolución de captura. Si varías una, cambia solo esa variable.
3. Recoge CPU y memoria por proceso, tráfico, tamaño de JPEG, tiempos de emulación, captura, codificación y envío. Separa FPS del núcleo, enviados, recibidos y decodificados. Mide intervalos entre imágenes, saltos de secuencia y descartes por causa. El `frame_ms` de Gopher64 mide `run_frame` antes de `emit_frame`. El FPS mostrado en básico procede del estado del emulador.
4. Mide audio con profundidad de cola, paquetes perdidos, reinicios del reloj, huecos y duración de los cortes. Distingue el bloqueo de reproducción por falta de gesto del usuario. Registra las entradas por origen desde la pulsación hasta la recepción, aplicación por el runner y respuesta visible. Usa reloj monotónico por proceso. Evita restar relojes de equipos sin sincronizar.
5. Usa al menos 100 pulsaciones por ruta en la prueba automatizada. Reporta mediana, p95, máximo, pérdidas y liberaciones tardías. El eco de `input_words` del cliente normal mide una respuesta del servidor. Para medir la respuesta visible, usa una escena que cambie tras la entrada y registra el momento en que se muestra. Mantén la instrumentación opcional y evita registrar datos privados.

## Etapa 2 — Proteger partidas y simplificar el protocolo

### Guardados y ciclo de vida

**Hallazgo de código.** `SessionManager::start` descarta el resultado de `stop_owned`. El cierre solicita el guardado final y puede abortar la tarea tras un timeout. `supervise` mantiene un reintento de batería en memoria. Un fallo de escritura durante el cambio de juego puede quedar oculto al publicar el estado de la próxima partida.

- Reproduce el fallo con una biblioteca temporal y un error de escritura controlado. Comprueba si el último archivo válido sigue legible y si el usuario recibe el error. Distingue fallo de persistencia, timeout y proceso caído.
- Conserva el último guardado válido. Si falla la persistencia, comunica el fallo y conserva los datos pendientes para reintento cuando estén disponibles. Evita que un reintento viejo sobrescriba un guardado nuevo. Mantén la posibilidad de abrir otro juego tras una caída del runner.
- Comprueba que el guardado periódico `b` no complete una solicitud `B` y que un timeout no permita asociar una respuesta tardía a otra operación. Prueba dos solicitudes simultáneas, cierre durante guardado, pausa prolongada, carga de estado inválida y cambio rápido de backend.
- Revisa el tratamiento de una batería vacía. `Library::save` rechaza cuerpos vacíos. Verifica qué devuelve cada núcleo sin memoria persistente y evita informar un fallo de guardado cuando la capacidad está ausente. Conserva la validación de datos truncados.
- Verifica la liberación del proceso, los hilos, sockets y temporales ante fallo de arranque, cierre normal y caída. Comprueba el reinicio del mismo juego, el cambio de disco y la ausencia de medios o inputs residuales.

### Código compartido

**Hallazgo de código.** Los tres runners y el servidor repiten partes del encuadre IPC. Gopher64 y Libretro repiten el empaquetado JPEG/PCM, el cálculo de calidad y parte del bucle de comandos. Mupen64Plus tiene captura y envío en hilos separados.

- Añade primero pruebas de bytes de referencia para los mensajes válidos y los casos límite. Extrae a `emulator-api` las constantes, cabeceras, validación de longitudes y codificación común. Mantén la E/S síncrona de los runners y asíncrona del servidor. Evita introducir Tokio en el contrato compartido.
- Sustituye una implementación a la vez. Conserva la semántica de los comandos, los límites de recursos y el orden de cierre. Comparte la lógica que sea idéntica y conserva los detalles de cada núcleo.
- Mide las asignaciones de `Vec` por fotograma y las copias de PCM, JPEG e inputs. Reutiliza buffers cuando la propiedad y el tiempo de vida lo permitan. En `libretro-runner::emit_frame` revisa los parámetros `core` y `core_id` que se descartan. Retíralos si siguen sin uso.
- Ambos bucles síncronos continúan tras procesar un comando. Comprueba si una ráfaga sostenida de entradas pospone `run_frame`. Si ocurre, limita el trabajo por intervalo y conserva el orden de comandos de control y las transiciones breves de botones.

## Etapa 3 — Simplificar los clientes y corregir entradas

### Una fuente de datos para ambos modos

- En `assets/basico.js`, `coreName` mantiene nombres que ya están en `REGISTRY`. Los mapas de teclado y mandos también tienen equivalentes en `crates/input`. Genera un recurso JavaScript compatible con el cliente básico desde esas definiciones durante la compilación. Cárgalo antes de `basico.js`, inclúyelo en la lista de recursos permitidos y en la compresión de `build.sh`. Evita una petición de configuración por partida.
- Mantén las etiquetas de UI específicas del idioma y la selección local del usuario. Prueba que el nombre mostrado coincida con el núcleo activo, incluso tras cambiar de backend. Evita presentar un núcleo desconocido como Gopher64.
- Compara las asignaciones de ambos clientes con vectores comunes para direcciones opuestas, diagonales, botones C, gatillos, sticks, zonas muertas y fuerza. Verifica que las preferencias antiguas sigan funcionando.
- Revisa el uso de `crates/frontend/src/{gpu,module,presenter}.rs`, `assets/emulation-worker.js`, `assets/audio-worklet.js` y los WASM antiguos. Comprueba referencias de compilación, rutas, scripts y pruebas históricas antes de retirar código. Conserva los recursos necesarios para investigación y paridad.

### Entradas y UI de la TV

**Hallazgo de código.** `gamepadInput` en básico toma el primer mando conectado. `sendInputNow` envía una palabra y un stick para J1 y ceros para los demás. El servidor usa `inputs[i]` para el puesto configurado como teclado o mando. Seleccionar otro mando o asignarlo a J2–J4 puede producir entradas incorrectas.

- Reproduce la asignación con dos mandos y un teclado. Construye las cuatro palabras usando el dispositivo seleccionado en cada puesto. Respeta los puestos desactivados y deja al servidor integrar los celulares. Prueba el segundo stick en PS1 y el límite de jugadores de cada núcleo.
- Comprueba el envío al pulsar y al soltar, el refresco cada 250 ms y la espera de liberación después de abrir una partida o salir de pausa. Prueba pérdida de foco, pestaña oculta, mando desconectado, ráfagas y `bufferedAmount` elevado. Evita botones retenidos y pulsaciones del menú que lleguen al juego.
- `applyStatus` llama a `renderStatusUi` por cada estado. `updatePhones` llama a `updatePhonesUI` incluso cuando solo cambian los botones. Mide escrituras DOM, trabajo del hilo principal y tiempo de `inputTick`. Actualiza solo los campos modificados y evita reconstruir menús ocultos. Mantén la navegación con cruceta, QR, pausa y foco.
- En `player_words`, la conversión de controles de celular crea cadenas y vectores al procesar estados. Mide su coste. Si es relevante, convierte una vez por cambio de controles o asignación y reutiliza el resultado. Conserva la liberación al desconectar y la prioridad de la configuración de puestos.

## Etapa 4 — Streaming, vídeo y audio

### Servidor y ritmo de entrega

**Hipótesis.** En `websocket` el mismo bucle selecciona entradas, estado, vídeo y audio y espera cada `sink.send`. Un receptor lento puede retrasar la lectura de entradas de ese navegador. La ruta del celular llega al servidor por el puente y debe medirse aparte.

- Simula un cliente con lectura lenta y otro normal. Mide cuánto tarda en llegar una pulsación del primero y si el segundo mantiene el ritmo. Si se confirma el bloqueo, separa lectura y escritura por conexión con cierre coordinado. Mantén un único escritor, límites de espera y liberación de entradas al terminar cualquiera de las dos tareas.
- El vídeo usa `watch` con el último fotograma y el audio usa `broadcast` con capacidad de 12 mensajes. Cuenta los saltos y los errores `Lagged`. Conserva memoria acotada y evita una cola creciente de vídeo. Comprueba que la pausa, el cambio de juego y la reconexión no mezclen paquetes de sesiones distintas.
- El límite de FPS compara el intervalo desde el último envío y descarta imágenes tempranas. Con fuentes de 50 o 60 Hz, el redondeo y la variación temporal pueden reducir el ritmo efectivo. Reproduce el caso con marcas de tiempo controladas. Si se confirma, usa plazos acumulados y entrega el fotograma más reciente disponible, sin ráfagas de recuperación. Garantiza la imagen final al pausar.
- El límite por espectador se aplica después de codificar JPEG. Mide cuánto cuesta codificar imágenes que nadie consume. Solo reduce el trabajo antes de la codificación si puedes satisfacer al espectador con mayor demanda y conservar el audio, el ritmo del núcleo y la vista de una partida pausada. Comprueba el comportamiento al conectar un espectador nuevo.
- `supervise` espera operaciones de disco y de IPC mientras procesa medios y controles. Mide pausas durante guardados e importaciones. Si hay bloqueo, saca la persistencia del camino de medios mediante trabajo acotado y ordenado por juego, núcleo y ranura. Confirma el guardado solicitado únicamente después de persistirlo.

### Cliente y audio

- Ambos clientes mantienen una imagen en carga y una pendiente. En básico, revisa `showImage` y `clearImage` ante errores, cambio de generación y reconexión. Comprueba que cada URL temporal se libere y que una carga anterior no borre la imagen nueva. En el cliente normal comprueba la misma situación con los callbacks de `session.rs`.
- En básico, `AudioEngine.push` convierte PCM con `DataView` y crea un buffer y un nodo por paquete. Ambos clientes descartan audio si la cola supera 180 ms. Mide el coste, los huecos y la recuperación antes de ajustar la planificación. Prueba ráfagas, cambios de frecuencia, silencio, pausa, reanudación y audio bloqueado por el navegador.
- Compara los límites de frecuencia del runner y de los clientes. Gopher64 admite desde 4 kHz al emitir y los clientes desde 8 kHz al recibir. Comprueba si algún juego alcanza ese intervalo y define un comportamiento coherente con las capacidades de Web Audio.
- Conserva el camino compatible con TV. Si pruebas una API de audio o imagen más reciente, detecta su disponibilidad y mide la alternativa actual en el mismo equipo. Evita añadir trabajo por paquete sin evidencia de mejora.

## Etapa 5 — Biblioteca, runners y despliegue

### Biblioteca y persistencia

- `stream_to_temp` escribe y sincroniza archivos con E/S síncrona dentro de una función asíncrona. Mide el efecto de una importación grande durante una partida. Si afecta al servicio, usa escritura asíncrona o un escritor bloqueante con cola acotada. Conserva los límites de tamaño, la limpieza al cancelar y la publicación de archivos completos.
- `App::run` serializa operaciones de biblioteca mediante un mutex. El listado y el arranque vuelven a escanear. Comprueba el coste de los escaneos, la espera de guardados y el efecto de importar varios juegos. Aprovecha el índice existente y agrupa trabajo repetido sin omitir cambios externos, validación de identidad ni detección de duplicados.
- Revisa `import`, `import_file` e `import_archive`. Compara normalización, extensiones, colisiones y deduplicación entre importación directa y ZIP. Prueba N64 en los tres órdenes de bytes, SNES con cabecera y formatos de Sega con extensiones distintas. Verifica que el archivo se pueda abrir después de reiniciar.
- Prueba ZIP con rutas inválidas, entradas repetidas, truncamiento, límites de archivos y tamaño descomprimido, y cancelación. Verifica que una importación parcial informe qué se guardó. Comprueba la limpieza de temporales tras errores y la recuperación ante disco lleno.
- En PS1, `ps1_identity` usa el hash completo para CHD independiente y muestras de los primeros y últimos 64 KiB para ciertos archivos de paquetes. Prueba dos imágenes de igual tamaño con cambios en el centro y referencias faltantes. Si detectas colisiones, añade una comprobación de contenido al resolverlas. Conserva los identificadores, favoritos y guardados existentes. Evita migraciones masivas automáticas.
- Comprueba la actualización del catálogo cuando coinciden descargas de carátulas, cambios manuales e importaciones. Evita procesos redundantes, resultados obsoletos y escrituras sobre una elección manual posterior.

### Particularidades de cada runner

- **Gopher64**. Compara Vulkan y software únicamente cuando estén disponibles. Registra el renderizador real y las primitivas sin soporte. Verifica PAL y NTSC, estados, audio y guardado de cartucho. Mantén intacta la precisión del núcleo salvo que una prueba de paridad justifique el cambio.
- **Mupen64Plus**. Revisa el coste de lectura del framebuffer, inversión de filas, cola de JPEG y envío de audio. La captura predeterminada es 320×240. Prueba saturación de la cola, pausa, carga de estado, cierre de workers y estabilidad del archivo de batería. Comprueba dependencias de EGL, GLideN64, RSP y plugins.
- **Libretro**. Verifica la vida útil de punteros y callbacks, los tamaños y el `pitch` antes de leer píxeles. Prueba RGB565, XRGB8888, 0RGB1555 y repetición de imagen. Comprueba que el retorno de `audio_batch` refleje los frames aceptados cuando el buffer se llena. Valida frecuencias y FPS finitos, cambios de geometría, guardados, discos y cierre del núcleo.
- **Despliegue**. Verifica que `build.sh` publique un conjunto compatible de binarios, WASM, JavaScript y archivos gzip. Prueba interrupción de compilación, recurso comprimido desactualizado, caché y reinicio. El instalador comprueba el hash del ZIP descargado y omite bibliotecas ejecutables existentes. Verifica la integridad de la instalación sin sobrescribir núcleos personalizados.
- **LAN**. Conserva la validación de Host y Origin, las restricciones de loopback para archivos privados y los límites de carga. Prueba también el arranque sin Controller, con puertos ocupados y cierre por SIGTERM. Usa loopback por defecto para las pruebas. Reserva la LAN para los ensayos con la TV.

## Etapa 6 — Matriz de aceptación

Ejecuta la matriz por descriptor, incluso cuando dos sistemas compartan una biblioteca. Para cada uno registra importación, arranque, imagen, sonido, controles, pausa, reanudación, guardado, carga, cambio de juego y cierre. Prueba ambos clientes. Marca las funciones ausentes según las capacidades del núcleo y distingue los casos bloqueados de los fallos.

| Sistemas | Identificadores a comprobar | Casos específicos |
| --- | --- | --- |
| N64 | `gopher64`, `mupen64plus` | Selección de backend, botones C, cuatro puestos, batería, cuatro ranuras y aislamiento entre núcleos |
| NES y SNES | `nestopia`, `bsnes` | Mapeo RetroPad, región y restauración |
| GB, GBC y GBA | `mgba-gb`, `mgba-gbc`, `mgba` | Identificación del sistema, guardado y reloj cuando corresponda |
| Genesis, Master System y Game Gear | `blastem`, `gearsystem-sms`, `gearsystem-gg` | Formatos de cartucho, asignaciones y proporción de imagen |
| PC Engine | `beetle-pce` | Entrada, audio y estados |
| Neo Geo Pocket y Color | `beetle-ngp`, `beetle-ngpc` | Identificación y controles |
| WonderSwan y Color | `beetle-ws`, `beetle-wsc` | Orientación, imagen y controles |
| PS1 | `beetle-psx` | BIOS propia, CHD, CUE/BIN, M3U, cambio de disco, tarjetas de memoria y ambos sticks |

### Pruebas disponibles

Desde la raíz de Game-Station, comprueba las dependencias antes de ejecutar. Usa binarios de la revisión evaluada. Los scripts de navegador requieren Playwright y Brave, y la lectura de QR requiere `zbarimg`. Usa `PLAYWRIGHT_CORE` y `BRAVE` si las rutas locales difieren. Comprueba que las pruebas utilicen directorios temporales y que la configuración de Controller se escriba fuera de su árbol.

```sh
cargo test --locked --offline -p server -p input -p controller-bridge -p libretro-runner
cargo check --locked --offline -p frontend --target wasm32-unknown-unknown
node --check assets/basico.js
MANDOS_IP=127.0.0.1 CONTROLLER_DIR="$(realpath ../controller)" cargo test --locked --offline -p controller-bridge --test loopback -- --ignored
../controller/.venv/bin/python -IB crates/native-runner/tests/session.py
node tests/play.cjs
node tests/browser.cjs
VULKAN_STATE=1 sh emulators/gopher64/core/test_state.sh
python3 tests/homebrew.py
node tests/parity.mjs
```

Los scripts de navegador y sesión incluidos se centran en N64. Convierte los recorridos documentados de `/basico` y Libretro en pruebas repetibles. Añade comparación de ambos clientes, entradas simultáneas, receptor lento y fallo de guardado. Repite la prueba continua con `GS_SOAK_SECONDS=1800` cuando el equipo lo permita. Comprueba memoria, desconexiones, audio y guardados durante la ejecución.

### Comprobación manual en Smart TV

Si tienes acceso a la TV, abre la misma partida desde la misma red en ambos modos. Usa un solo espectador por comparación. Activa el audio mediante un gesto local y repite la escena con teclado o mando de TV y luego con Controller. Compara 30 FPS en ambos modos antes de variar el límite. Registra los cortes, las pulsaciones perdidas y el tiempo de respuesta. Prueba pausa, reconexión y vuelta al menú. Si solo tienes un navegador de escritorio, conserva este protocolo y marca la validación en TV como pendiente.

## Criterios de entrega

- Presenta el cambio por etapa, los archivos afectados, el código duplicado eliminado y el tamaño de recursos antes y después. Cuenta por separado código de producción, pruebas y archivos generados.
- Compara las tres repeticiones con la línea base. Acepta una mejora de rendimiento cuando el efecto se repita y supere la variación observada entre ejecuciones. Documenta las cifras aunque el resultado sea neutro. Revierte cambios que provoquen regresiones reproducibles en N64 normal o pérdida de compatibilidad.
- Entrega una tabla por sistema, backend, modo y dispositivo con resultados aprobados, fallidos, bloqueados o pendientes. Incluye los comandos, los datos de prueba, las limitaciones y los pasos para reproducir cada fallo.
- Confirma que Controller se utilizó en solo lectura y que los datos reales del usuario quedaron protegidos. Explica qué problemas se resolvieron, qué hipótesis se descartaron y qué comprobaciones requieren la TV o juegos adicionales.
