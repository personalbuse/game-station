# Gopher64 v1.2.6 para Game-Station

Este crate independiente ejecuta el intérprete, RSP y dispositivos de [Gopher64 v1.2.6](https://github.com/gopher64/gopher64/tree/511f261f3a014eafb59db77e623594d0b4d12bab) en el navegador. Requiere SIMD128 y un Web Worker para ejecutar el módulo. Se distribuye bajo [GPLv3](LICENSE). Conservar las atribuciones del [original](../../../research/upstream/gopher64/README.md#license), entre ellas ares y mupen64plus.

## Construir y verificar

Ejecutar desde esta carpeta con Rust estable, destino wasm32-unknown-unknown y wasm-bindgen CLI 0.2.129. La compilación se verificó con Rust 1.92.0. La configuración de Cargo local activa SIMD128, aumenta la pila de WASM para construir la máquina y especifica x86-64-v3 para la comparación nativa.

```sh
cargo build --locked --offline --release --target wasm32-unknown-unknown
../../../research/tools/wasm-bindgen-0.2.129-x86_64-unknown-linux-musl/wasm-bindgen --target web --out-dir ../../../assets/core target/wasm32-unknown-unknown/release/gopher64_core.wasm
./compare.sh
```

El primer uso sin caché requiere descargar las dependencias quitando `--offline` o usando `cargo fetch --locked`. El script de comparación requiere Node.js con módulos ES, GNU diff, las ROM de libdragon compiladas bajo `../../../research/tools/libdragon/examples` y el destino nativo Linux x86-64-v3. `GS_TOOLS` permite cambiar la carpeta de herramientas y `WASM_BINDGEN` la ruta del ejecutable. Los resultados por campo se guardan en `target/traces/`. La salida de la compilación para pruebas va a `pkg/`.

`compare.sh` usa la misma adaptación en nativo (intrínsecos x86) y WASM (SIMD128). Ejecuta 150 campos por ROM, inyecta cuatro palabras de mando simultáneas durante los campos 80–109 y las libera. Cada diez campos compara PC, dimensiones, cantidad de píxeles encendidos, suma de comprobación RGBA, frecuencia, cantidad acumulada de muestras, suma acumulada de PCM y contador de primitivas omitidas. Las sumas usan aritmética de 32 bits para detectar divergencias. `verify.mjs` comprueba la restauración de todos los bancos persistentes en otra instancia y el rechazo de formato, tamaño e identidad incorrectos. Estas pruebas no validan paridad con el ejecutable Flatpak ni el rendimiento de la GPU.

## Cambios sobre el origen

Los archivos de `src/device/`, `src/device.rs`, `src/ui/input_profile.rs` y `src/ui/storage.rs` se generan mediante `python3 vendor.py && cargo fmt` desde el commit fijado. El script no escribe sobre el repositorio de referencia. La compilación normal usa los fuentes ya incluidos y no ejecuta el script. El mapa de símbolos y el análisis de comportamiento están en [research/upstream](../../../research/upstream/README.md). El inventario completo del Flatpak y la equivalencia de todas las funciones siguen pendientes.

- El arranque en `src/lib.rs` conserva el orden de inicialización del cartucho, RDRAM y subsistemas. El constructor recibe una ROM normalizada en formato z64. La semilla es 42 y el reloj del cartucho parte del epoch UTC para pruebas repetibles.
- CPU y RSP ejecutan los manejadores de Gopher64 con límite conjunto de ocho millones de instrucciones por llamada. El evento VI de presentación devuelve el control al Worker, que controla el ritmo y la pausa. `src/simd.rs` adapta las operaciones vectoriales a SIMD128. La configuración host de denormales mediante MXCSR no existe en WASM.
- `set_input` acepta índices 0–3 y una palabra con botones en los bits 0–13, X en el byte 2 e Y en el byte 3. `audio_samples` entrega PCM estéreo i16 entrelazado consumido por AI desde el último `run_frame`. Leerlo antes de avanzar.
- `src/rdp.rs` adapta el procesamiento DMA, comandos parciales, temporización de SyncFull, recorte, relleno, carga de bloques, paletas y un subconjunto de rectángulos texturizados del código nativo `parallel-rdp/interface.cpp`. Las escrituras son síncronas sobre RDRAM. `video_frame` lee el origen VI y convierte RGBA16 o RGBA32 a RGBA8. La presentación WebGPU es externa. No se han portado las etapas completas de paraLLEl-RDP, triángulos, profundidad, cobertura, combinación general, filtros VI ni entrelazado. El contador de primitivas no detecta todas las diferencias de estado o precisión.
- `export_save` guarda la firma GS64, versión 1, identificador del cartucho y bancos EEPROM, SRAM, FlashRAM y cuatro Controller Pak. La llamada limpia el indicador de cambios. `import_save` verifica identidad y tamaño antes de escribir. No incluye estados completos del procesador, tarjetas SD ni cambios en ROM. No hay netplay, voz, vibración física, periféricos USB del cartucho ni servicios en línea.
- La implementación es experimental. Se esperan fallos de compatibilidad y trampas WASM al ejecutar instrucciones no soportadas o ROM dañadas. Reiniciar el Worker libera la máquina. No se ha demostrado estabilidad durante 30 minutos ni equivalencia PAL completa.

[traces](traces/) conserva los 15 registros por ROM de la ejecución local. El verificador descarta del flujo nativo el texto de diagnóstico emitido por IS-Viewer, que no aparece en el navegador. Conservar el log íntegro en `target/traces/*.native.log` permite revisarlo. Cada comparación usa el mismo archivo z64 en ambos destinos. El script imprime su SHA-256 para comprobar el origen de las muestras.
