# Medición local de cuatro mandos

Desde Game-Station, con el lanzador compilado por `./build.sh` y Controller instalado en la carpeta hermana, ejecuta

```sh
../controller/.venv/bin/python -IB research/benchmarks/phones/measure.py
```

La verificación adicional de la pantalla de Controller usa Node, Brave y una instalación de Playwright Core. Para repetirla con dependencias ya instaladas, indica la ruta absoluta del módulo y agrega `--ui`.

```sh
PLAYWRIGHT_CORE=/ruta/a/node_modules/playwright-core BRAVE=/usr/bin/brave \
  ../controller/.venv/bin/python -IB research/benchmarks/phones/measure.py --ui
```

`CONTROLLER_DIR` permite indicar una instalación distinta. El programa escribe JSON por la salida estándar. La prueba usa puertos efímeros en 127.0.0.1, perfiles temporales y el lanzador real. No depende de ROMs, internet ni dispositivos globales de teclado. Requiere Linux, Python con las dependencias de Controller y permiso para abrir sockets locales.

## Método

Cuatro clientes WebSocket mantienen conexiones abiertas y alternan pulsación y liberación de A en rondas simultáneas. Se descartan 30 rondas iniciales y se miden 600 por jugador. El objetivo de envío es de 60 cambios por segundo por jugador. Se espera a recibir las cuatro confirmaciones y los cuatro estados antes de la siguiente ronda. Esto permite correlacionar cambios incluso si el canal de estado agrupa varios jugadores en una actualización. La tasa efectiva depende de la carga del equipo. El programa comprueba el identificador de cada confirmación, el orden de las pulsaciones, los tiempos y la cantidad de transiciones. Los percentiles usan rango más próximo superior.

El script monta en una carpeta temporal una entrada de Controller que delega al `create_app` original. Al entrar en el método `emit` del teclado inyectado, `probe.py` toma una muestra de `time.monotonic_ns()` y la guarda en memoria. Al cerrar el adaptador escribe esas muestras en el perfil temporal. El cliente usa el mismo reloj del sistema y un hilo independiente para el canal de eventos de Game-Station.

| Duración | Inicio | Fin |
|---|---|---|
| `controller_ack_rtt` | Envío WebSocket | Recepción de la confirmación del mismo identificador |
| `adapter_emit_to_host_sse` | Entrada a `emit` | Lectura de la línea SSE con el nuevo estado en `/api/inputs` |
| `phone_send_to_host_sse` | Envío WebSocket | Misma lectura SSE |

Las rutas de confirmación y entrega se superponen. Las mediciones incluyen la planificación de los procesos y el coste de la instrumentación. Quedan fuera la Wi-Fi, el hardware móvil, la entrega al emulador y la presentación del fotograma.

## Ejecución registrada

`loopback.json` conserva los resultados incluidos los percentiles por puesto. El 22 de diciembre de 2026 se completaron 2.400 cambios medidos en 10,456 segundos con el lanzador de desarrollo.

| Milisegundos, cuatro jugadores | p50 | p95 | p99 |
|---|---:|---:|---:|
| Confirmación de Controller | 1,6084 | 6,3570 | 14,9695 |
| Adaptador a SSE | 0,7039 | 3,7608 | 7,8259 |
| Envío a SSE | 1,7589 | 6,2623 | 10,2719 |

Una instancia independiente de Controller, iniciada antes de Game-Station con teclado en memoria y perfil temporal, siguió respondiendo después de cerrar el puente y el lanzador. Se comprobó que seguía vivo el proceso original y que su respuesta a `/api/host` y los bytes de su perfil permanecieron iguales.

La prueba adicional abrió `/play` en Brave sin ventana con un perfil temporal. Comparó el QR y el código para J2 con los suministrados por Controller, eligió Noche y Arcade, movió el botón A y guardó la distribución. Tras recargar confirmó las tres preferencias. También verificó que la distribución siguiera guardada después de reiniciar el adaptador. Las preferencias de tema y estilo pertenecen al origen web del navegador.
