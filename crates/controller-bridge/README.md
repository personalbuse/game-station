# Puente con Controller

Game-Station usa `controller/.venv/bin/python` para cargar `server.create_app` con un teclado en memoria. El intérprete se inicia con `-IBu` para aislar la ruta de importación, omitir archivos de bytecode y entregar los cambios de inmediato. Necesita la instalación ya preparada de Controller con `dist/index.html` y las dependencias del servidor. Puede ejecutarse sin permisos de teclado virtual.

Al pulsar el botón de conexión, el adaptador reserva un puerto propio y abre cuatro puestos. Si el puerto está ocupado, el arranque falla antes de escribir la configuración. `MANDOS_IP` indica la dirección anunciada por Controller. Para pruebas privadas usa `MANDOS_IP=127.0.0.1`, que además limita el servidor a la interfaz local. En otros casos escucha en las interfaces IPv4 del equipo. Usa una red local de confianza. El protocolo original usa HTTP y WebSocket sin cifrado.

El perfil de esta instancia está en `config/controller.json`. El adaptador conserva la distribución editada en cada celular, permite invitaciones y bloquea los cambios del panel de teclado. Cada puesto necesita teclas distintas porque `game.Inputs.set` combina teclas compartidas antes de llamar a `emit`. El puente deshace la asignación con el perfil predeterminado de Controller y envía los nombres originales de los botones al servidor Rust.

## Datos y cierre

`Bridge::subscribe()` entrega el estado inicial y los cambios a través de un canal Tokio `watch`. Cada lectura contiene cuatro puestos en orden J1 a J4.

| Campo | Contenido |
|---|---|
| `running` | El servidor está listo y se obtuvieron las invitaciones |
| `address` | Dirección base para los celulares |
| `qr` | Cuatro imágenes SVG en URI de datos, obtenidas de `/api/qr/{slot}` |
| `connected` | Cuatro indicadores de sesión autenticada |
| `controls` | Cuatro listas de botones mantenidos |
| `escape_request` | Contador de peticiones de pausa enviadas desde el móvil |

El adaptador expone además `/game-station/profiles` y `/game-station/profile` para consultar o cambiar el perfil de juego (solo J1), y recibe por la entrada estándar los comandos `{"profile":"NES"}` con el perfil automático de la partida en curso. Los perfiles conservan un layout por puesto y solo cambian los botones visibles, sus etiquetas y el layout inicial; Game-Station sigue traduciendo los nombres de los botones a cada consola.

Los nombres distinguen mayúsculas y minúsculas. Se admiten `up down left right A B X Y L1 L2 R1 R2 Start Select`. El canal conserva el último estado y puede agrupar transiciones si el lector se retrasa. Trata los QR como invitaciones privadas. En el canal de entradas hacia el navegador se pueden omitir las imágenes después de la conexión.

Al cerrar con `Bridge::stop().await`, el adaptador recibe el fin de archivo por la entrada estándar. Si tarda más de tres segundos, el supervisor termina el proceso hijo. Un cierre inesperado del adaptador deja los cuatro puestos desconectados y sin botones retenidos.

## Prueba local

Desde la raíz de Game-Station y con Controller en la carpeta hermana, ejecuta

```sh
MANDOS_IP=127.0.0.1 CONTROLLER_DIR="$(realpath ../controller)" cargo test -p controller-bridge --test loopback -- --ignored
```

La prueba usa un puerto temporal, una configuración temporal y cuatro clientes WebSocket de Python. Comprueba los QR, pulsaciones simultáneas, desconexión, liberación, reconexión, cierre y reinicio. La medición de latencia Wi-Fi debe hacerse en los celulares con la opción **Medir latencia** de Controller.
