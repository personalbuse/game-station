# Referencia nativa de Gopher64 v1.2.6

Tag [v1.2.6](https://github.com/gopher64/gopher64/tree/511f261f3a014eafb59db77e623594d0b4d12bab) verificado con sus cinco submódulos recursivos. [LICENSE](gopher64/LICENSE) contiene GPLv3. Mantener las atribuciones a mupen64plus y ares indicadas en el [README](gopher64/README.md#license) y las licencias de cada submódulo.

## Reproducción

Desde esta carpeta, clonar si falta el árbol de referencia.

```sh
git clone --branch v1.2.6 --depth 1 --recurse-submodules --shallow-submodules https://github.com/gopher64/gopher64.git gopher64
git -C gopher64 rev-parse HEAD
git -C gopher64 submodule status --recursive
(cd gopher64 && cargo build --locked --no-default-features --bin gopher64 -j 2)
python3 probe.py | diff -u expected.txt -
python3 symbols.py > symbols-local.tsv
```

La compilación nativa de desarrollo sin Slint se realizó con Rust 1.100.1 y Clang 23.1.1. Conserva SDL3 y Vulkan. El ELF x86-64 incluye debug_info sin eliminar símbolos. [symbols.tsv](symbols.tsv) conserva SHA-256 y 836 entradas con dirección y origen generadas con Python 3.11+, llvm-nm y llvm-addr2line. Cambios de perfil y optimización impiden trasladar directamente las direcciones al Flatpak.

[probe.py](probe.py) usa git show del commit fijado para compilar funciones Rust y C++ aisladas, con los campos mínimos de registros para ADDIU y VMULF. [expected.txt](expected.txt) contiene los resultados nativos. Se verificaron las tres permutaciones de ROM, las 256 regiones, signo y saturación de instrucciones, DMA, PIF, corrección de frecuencia, palanca y CRC de Pak. [four-ports.txt](four-ports.txt) alimenta dos fotogramas BK2 y verifica cuatro puertos y la liberación al final. El cálculo de FillRectangle RGBA16 de (0,0) a (319,239) y SyncFull suma 28 899 ciclos de CPU en modo relleno. Son pruebas de funciones, sin ejecutar un juego ni medir la GPU.

## Mapa del código de referencia

Estas observaciones corresponden al fuente fijado. Las direcciones del Flatpak y su inventario completo requieren evidencia REA independiente.

- **Carga**. En src/device.rs, swap_rom normaliza las tres cabeceras. run_game inicializa cartucho antes de RDRAM, periféricos, caché y dispositivos, llama a cpu::run y escribe guardados al salir. src/device/cart/rom.rs:130–160 accede hasta 0x1000 y convierte 0x3B..0x3E como UTF-8. La región PAL usa DFIPSUXY en 0x3E.
- **CPU y VI**. src/device/cpu.rs:229–323 configura 93 750 000 Hz sin overclock. Cada instrucción limpia GPR0, traduce PC, despacha por caché o memoria y actualiza los estados de rama retardada. Tras añadir un ciclo, dispara evento si COUNT supera el vencimiento. events.rs:28–105 desempata por primer índice y recalcula el mínimo. vi.rs:53–80,180–271 separa campo, presentación e interrupción. Los relojes VI son 49 656 530 Hz PAL y 48 681 812 Hz NTSC. El inicio vertical determina el desplazamiento de presentación.
- **Memoria y RSP**. memory.rs:64–132 selecciona acceso directo o TLB y usa la dirección física desplazada 16 bits para el mapa. pi.rs:56–110 comprueba conflictos con RDP antes del DMA. rsp_interface.rs:148–246 transfiere palabras nativas de RDRAM a DMEM/IMEM big endian, redecodifica IMEM y agenda fin de DMA. rsp_cpu.rs:128–211 ejecuta ráfagas con PC enmascarado por 0xFFC y convierte ciclos SU/VU a CPU por 3/2. rsp_vu_instructions.rs:84–115 selecciona carriles y mantiene tres segmentos del acumulador.
- **RDP**. rdp.rs:81–138 recibe START y END alineados, respeta FREEZE y añade progreso de RSP a COUNT. parallel-rdp/interface.cpp:1096–1271 reúne palabras desde DMEM o RDRAM y conserva comandos parciales. cmd_len_lut define longitud en unidades de 64 bits. parallel-rdp/parallel-rdp-standalone/parallel-rdp/rdp_device.cpp:891–944 despacha a cola o directamente. interface.cpp:994–1095 calcula costes emulados. SyncFull devuelve el tiempo pendiente. rdp_check_rdram espera conflictos físicos con la GPU por separado.
- **Audio y entrada**. ai.rs:48–170 usa FIFO doble y deriva frecuencia de VI y DACRATE. ui/audio.rs:120–159 toma canal izquierdo en bytes 2 y 3 y derecho en 0 y 1. si.rs:60–142 y pif.rs:94–145 procesan canales del 4 al 0. controller.rs:34–107 elige entrada BK2, netplay o local. ui/input_profile.rs:3–16 asigna bits 0 a 13 en orden D derecha, izquierda, abajo, arriba, Start, Z, B, A, C derecha, izquierda, abajo, arriba, R y L. Los últimos bytes son X e Y con signo y arriba positivo. ui/input.rs aplica zona muerta y radio máximo de 70√2.
- **Persistencia**. cart.rs:102–157 usa bloques EEPROM de 8 bytes con búfer de 2048. cart/sram.rs maneja SRAM de 32, 96 o 128 KiB y FlashRAM de 128 KiB con páginas de 128 bytes. controller/mempak.rs usa 32 KiB por puerto. ui/storage.rs:451–513 marca cambios y agenda guardado a un segundo emulado. savestates.rs:145–196,316–372 captura dispositivo, guardados, RDP y RetroAchievements. Al restaurar valida tamaño de RDRAM, vuelve a conectar mapas, cachés y PIF. interface.cpp:930–966 incluye TMEM, memoria oculta y estado del renderizador.

## Submódulos fijados

```
 1c49a786bb0442f5192d983eb30138aad878c74b android-project/libadrenotools (1c49a78)
 aa3975893d83ef1bc84c321ec60c65fbf1287887 android-project/libadrenotools/lib/linkernsbypass (heads/master)
 15a327d636f9c975faa2380eec2b3394993f9086 parallel-rdp/parallel-rdp-standalone (15a327d)
 1433173220a7eaede6a9ed7a18e94117be1821e0 retroachievements/rcheevos (1433173)
 b26afbb44df55ac05320f7003a8a0eef30e465c5 src/compat/sse2neon (b26afbb)
```
