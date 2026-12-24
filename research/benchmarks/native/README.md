# Validación nativa y LAN

Equipo de referencia AMD Ryzen 5 4500U y Radeon Graphics (RADV RENOIR). El backend de estas pruebas es paraLLEl-RDP headless por Vulkan. Brave se ejecutó en modo headless, sin flags especiales de GPU ni contextos seguros, sobre la dirección HTTP LAN del equipo.

## Resultados

| Prueba | Resultado observado |
|---|---|
| Triángulos de prueba | 11 861 píxeles rojos y 17 851 verdes en el fotograma VI de 640×240, con rasterización Vulkan |
| Pantalla y sesión por LAN | rdpqdemo y timers, cambio y reapertura sin recargar; FPS iniciales 59,1 y 60,1 respectivamente |
| Guardado de cartucho | Persistencia en disco, cierre y reapertura verificados |
| Estados completos | Ranura rápida por HTTP y replay determinista, incluida reapertura del núcleo |
| Audio | Bloques PCM estéreo comprobados en el stream |
| Mandos | Cuatro celulares simulados, desconexión y liberación; teclado junto con tres celulares simultáneos |
| RTT Controller | 400 ACK de clientes simulados, p95 1,82 ms en loopback |
| Tiempo de envío de cuatro inputs al runner | p95 2,31 ms, incluyendo la recepción del estado por WebSocket; no mide el fotograma visible |
| Recuperación | SIGKILL deliberado del proceso de emulación de la prueba; nuevo juego y Controller siguen disponibles |
| Biblioteca | Duplicados por contenido, favoritos, estado por hash y validación Host/Origin; 8 pruebas unitarias/integración Rust aprobadas, más importación y renombre de 5 homebrew |
| Interfaz TV | Navegación espacial por flechas, pantalla completa del área de juego, QR con la IP LAN correcta y API Gamepad disponible en Brave por HTTP LAN |

Replays de 60 campos tras cargar el estado:

- Software nativo y WASM (mixertest): 313 330 bytes, SHA-256 `dfb52bb553815c5b9991d13a63488e58b80c8732b580f20fde66701464a87223`.
- Vulkan (mixertest): 344 027 bytes, SHA-256 `f2961baf28814235c1177cbfb7188f09a2c9db1a46eddc0860a43391a9ef94f5`.
- Vulkan (rdpqdemo): 332 772 bytes, SHA-256 `f714aa414226cd12324cccc3f5ea85702f2e30a89f07fb6326e60f0748472380`.

Se rechazaron estados truncados, corruptos, de versión incorrecta y de ROM distinta. El replay verifica PC, fotogramas y audio, incluido el estado en una instancia nueva.

## ROMs del usuario

Cada ROM local ejecutó 900 campos VI sin errores y finalizó con píxeles visibles. Estas son pruebas de arranque y renderizado, la compatibilidad durante toda una partida requeriría pruebas más extensas.

| Juego | Resolución VI al final | Tiempo medio por campo |
|---|---:|---:|
| Mario Kart 64 | 640×240 | 4,73 ms |
| Mario Party 2 | 640×240 | 2,53 ms |
| Mario Party 3 (PAL) | 640×288 | 4,17 ms |
| Mario Tennis 64 | 640×240 | 10,74 ms |
| Pokémon Stadium 2 | 640×240 | 8,79 ms |
| Super Smash Bros. | 640×240 | 9,61 ms |

Los ROMs se leyeron localmente, sin modificar sus archivos. Las pruebas directas y el benchmark LAN se ejecutaron en paralelo durante un intervalo; las mediciones de rendimiento de ese intervalo incluyen la carga de compilaciones y otras pruebas. Los controles fueron simulados, sin medición física de Wi-Fi, pantalla ni mandos Bluetooth/USB.

## Prueba continua

La prueba de 30 minutos de rdpqdemo por LAN registra los resultados en [lan-soak.log](lan-soak.log). La prueba verifica actividad del runner, fotogramas nuevos y ausencia de errores del navegador cada cinco segundos. Resultado: **1800 segundos completados**, 360 muestras de actividad y actualización de la imagen, sin errores del navegador, bloqueos ni pérdida de sesión. Media de las muestras de FPS 58,43; mínimo 7,29 durante las cargas de trabajo simultáneas. La prueba continua comenzó antes de la incorporación final de selección de runner por registro y métricas adicionales de diagnóstico. El núcleo Vulkan, IPC y transporte de vídeo fueron los mismos, y la compilación final superó otra prueba LAN completa de arranque, pantalla completa, cambio, guardado y reapertura.

Otros registros: [triángulos](triangles-vulkan.log), [arranque de las ROMs locales](user-library-boot.log), [sesión e inputs](session-input.log).
