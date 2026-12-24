# Investigación del ejecutable Gopher64 v1.2.6

## Identidad y herramientas

La investigación está acotada al ELF x86-64 instalado por Flatpak, SHA-256
`e2664b91efaac4ea344a658426b7c84a4af35353b029b2d769679b6cd3318c85`.
El archivo no se ejecutó ni se modificó durante estas inspecciones.
La huella se volvió a calcular después del análisis. El código de referencia
oficial v1.2.6 está en `../upstream/gopher64`, commit
`511f261f3a014eafb59db77e623594d0b4d12bab`.

REA 6.7.0, proveedor Ghidra 12.1.4, Java 27, GNU readelf y objdump
constituyen las herramientas usadas. Las pruebas de ejecución y los binarios
nativos con símbolos están documentados por separado en `../upstream`.

La evidencia REA `inspect-rust.json` tiene ID
`ev_622c4550997b240f7148ba335cd2a3941d1ee941c51f45b99b0946f50ccf84f7`.
Confirma la identidad del ELF, la ausencia de la sección cargo-auditable
`.dep-v0` y la presencia de una ruta de compilador con el hash
`20ddd01716a87c0fcf06ae4752d85a4abc15bcdf`. Este último es un indicio del
compilador. No identifica por sí solo las dependencias ni las funciones.
La inspección alternativa de layout de REA requirió pwntools, pyelftools y
Unicorn, que no estaban configurados. La respuesta de error está en
`inspect-layout.json`.

## Cobertura

| Artefacto | Alcance |
|---|---|
| `elf-layout.txt` | Cabecera, secciones, segmentos, dependencias dinámicas y notas ELF |
| `unwind.tsv` | 67.099 rangos FDE de las tablas de desenrollado |
| `../decompilation/text-assembly.txt.gz` | Desensamblado lineal de toda la sección ejecutable `.text` |
| `candidates.tsv` | 539 referencias probables a ubicaciones fuente dentro de 196 rangos FDE |
| `source-correlations.tsv` | Correlación de las líneas con la función Rust precedente del tag fijado |
| `../decompilation/focused-inventory.tsv` | 110 candidatos de CPU, RSP, RDP, memoria, cartucho, audio, vídeo, entrada y guardado. 104 con pseudocódigo, 6 con timeout |
| `renderer-candidates.tsv` | 20 funciones candidatas del renderizador a partir de slots de relocación y rangos FDE vecinos |
| `../decompilation/renderer/focused-inventory.tsv` | 20 listados de instrucciones, 19 pseudocódigos y un timeout |
| `focused.log`, `renderer.log` | Avisos de Ghidra y estado de cada función |
| `artifact-checksums.txt` | Integridad del ELF y del texto comprimido |

Los rangos FDE son intervalos de desenrollado y pueden dividir o agrupar
funciones. El desensamblado de `.text` no determina por sí solo los límites
de código alcanzable. Las referencias a `Location` de Rust se obtuvieron
mediante las relocaciones ELF y patrones RIP-relative LEA. Son candidatas
a referencias de código, con posibilidad de coincidencias espurias y funciones
en línea. El índice de fuentes solo identifica la declaración de función
precedente en el archivo. En Ghidra la base de imagen es 0x100000, por lo
que la dirección de análisis se obtiene sumando esa base al RVA ELF.
Los nombres largos del repositorio nativo no corresponden a símbolos
recuperados del ELF distribuido.

Ghidra trabaja aquí con los rangos FDE como límites de disassembly. El
pseudocódigo conserva tipos desconocidos, advertencias de PIC y referencias
indirectas. Una función decompilada puede contener flujo espurio debido al
código optimizado y a los límites de análisis. No se ha demostrado la
equivalencia completa de las instrucciones ni del renderizador.

## Correspondencias de mayor interés

| RVA ELF | Fuente v1.2.6 | Observación |
|---|---|---|
| 0x1d81c90 | `device/rdp.rs:51`, `read_regs_dpc` | Suma 20 ciclos si el RSP está detenido, máscara de registro 0x3fff, bits de ocupado 0x60 y sincronización al repetir una lectura de estado |
| 0x1d81d70 | `device/rdp.rs:81`, `write_regs_dpc` | Máscara DPC 0xfffff8, START_VALID 0x400, FREEZE 2, transferencia START a CURRENT, llamada indirecta al procesamiento RDP y programación de evento |
| 0x1d800e0 | `device/rsp_interface.rs:342`, `write_regs` | Registros SP de DMA, FIFO, flags de sincronización. Llama al candidato DMA 0x1d80790 |
| 0x1d80790 | `device/rsp_interface.rs:148`, `do_dma` | Longitud alineada a 8, contador de filas, dirección RDRAM enmascarada y DMEM/IMEM |
| 0x1d830b0 | `device/memory.rs:112`, `data_write` | Mapa de escrituras por dirección física, rutas de caché y temporización |
| 0x1dbd210 | `device/cpu.rs:261`, `run`, con `events::trigger_event` | Las referencias de ubicación corresponden al bucle de CPU y despacho de eventos. Se necesita validar instrucciones individuales con pruebas |
| 0x1dbafe0 | `device/ai.rs:123`, `read_regs` | Longitud restante de DMA alineada a 8, ciclo y reproducción de muestras |
| 0x1e53930 | `device/vi.rs:57`, `schedule_field` | Máscara V_SYNC 0x3ff, alternancia de campo, cálculo de duración y planificación de eventos |
| 0x1e54360 | `device/cart/rom.rs:130`, `init` | Cabecera ROM, región PAL y bloque CIC 0x40..0x1000 |
| 0x1dc2110 | `device/cart/sram.rs:284`, `flashram_command` | Referencia a actualización de página FlashRAM y comprobación de límites |
| 0x202b9f0 | `device/controller.rs:34`, `process` | Referencias a cuatro puestos, lectura de Controller Pak y reproducción BK2. Se agotó el tiempo de decompilación y se conserva el assembly |
| 0x209f940 | `device/rsp_vu_instructions.rs:934`, `reserved` | Rutina de instrucción vectorial reservada. No establece la semántica de VMULF ni otras operaciones SIMD |

## Procesador de comandos RDP

La función `0x1d81d70` llama a `PTR_DAT_0415f528`.
La relocación ELF R_X86_64_RELATIVE asociada a 0x405f528 tiene addend
0x3e0bc90. El cuerpo recuperado en
`../decompilation/renderer/3e0bc90.c` se correlaciona con
`parallel-rdp/interface.cpp:1096`, `rdp_process_commands`.

El cuerpo recuperado contiene las máscaras de DP_CURRENT y DP_END, casos
de transferencia XBUS desde DMEM y desde RDRAM, extracción del opcode
`(word >> 24) & 63`, la tabla de tamaño de comando, cursor y cola,
sincronizaciones 0x26..0x29, FillRectangle 0x36 y SetColorImage 0x3f.
Las coordenadas están en punto fijo con dos bits fraccionarios y se
recortan según las propiedades de campo y scissor. El contador de actividad
del RDP avanza con el coste estimado por tipo de comando.

Las siguientes funciones se localizaron por relocaciones y firmas de
las llamadas Rust a C++.

| RVA ELF | Función probable | Evidencia |
|---|---|---|
| 0x3e0bc70 | `rdp_translate_busy_until` | Restar el contador anterior con saturación, sumar el contador nuevo. Coincide con interface.cpp:1090 |
| 0x3e0b2c0 | `rdp_check_rdram` | Compara stamps del rastreador RDRAM con timeline de GPU y espera conflictos |
| 0x3e0a660 | `rdp_set_vi_register` | Programa registros VI del renderizador |
| 0x3e0a6f0 | `rdp_update_screen` | Actualiza superficie/swapchain y la presentación |
| 0x3e0b260 | `rdp_render_frame` | Assembly disponible; decompiler timeout |
| 0x3e09810 | `rdp_init` | Inicialización desde la llamada indirecta del host, objeto gráfico y buffers |

La frontera Rust/C++ y la temporización RDP están mejor delimitadas con
estas observaciones. Los shaders, TMEM, blender, filtros VI, triángulos,
formato y precisión de Z, gestión de dependencias de memoria y sincronización
de GPU siguen necesitando reconstrucción y pruebas contra ROMs homebrew.

## Reproducción

Desde esta carpeta:

```sh
TARGET=/var/lib/flatpak/app/io.github.gopher64.gopher64/x86_64/stable/c4b0905eca3ba4e065a7ddf2ad32535377f06fe1d0ae89f0d8327259561074ee/files/bin/gopher64
python3 locations.py "$TARGET" --frames unwind.tsv > candidates.tsv
python3 correlate.py ../upstream/gopher64 candidates.tsv > source-correlations.tsv
./focused.sh "$TARGET" core > focused.log 2>&1
python3 renderer_candidates.py "$TARGET" unwind.tsv > renderer-candidates.tsv
./renderer.sh "$TARGET" > renderer.log 2>&1
readelf -W -h -l -S -d -n "$TARGET" > elf-layout.txt
objdump -d -w -j .text "$TARGET" | gzip -1 > ../decompilation/text-assembly.txt.gz
```

El uso de `analyze.py` ejecuta REA en un proceso stdio local y abre
una sesión Ghidra con semillas explícitas y perfil de análisis limitado.
El primer perfil fue rechazado por el nombre de un analizador. Se listaron
las opciones válidas y se repitió la prueba. Después del análisis, la
apertura del socket Unix privado falló en el sandbox. Los errores se
conservan junto al perfil que los produjo.

## Sesión REA de perfil reducido

La repetición con acceso al socket Unix local permitió completar el perfil
`1bd070f46f2088a603cc81607f955f59e42fc0413660b0a1b3ac407cfd1a6514`.
Se exportaron 24 registros de evidencia a `profile-core/bundle.json`
(1.926.489 bytes). La sesión informó 35 segmentos y 1.022 procedimientos,
474 de ellos externos. Estos conteos son los del análisis de alcance reducido.
El inventario de FDE conserva 67.099 rangos del archivo entero.

| Evidencia | ID |
|---|---|
| Inventario del binario | `ev_a7416722bc3b1e0614ee99a46d63dcad058d574e98fdf20dd0aa3941409d09aa` |
| Inventario de procedimientos | `ev_5374d4c91b7e61f0ad153555923df754b9db3edacef70758b4fd4878d1d42c2e` |
| Lectura de registros DPC | `ev_4bd8e72821d0d53822ee0f874523479da66e2212fcc1ca26e1536bc3eb553aa1` |
| Escritura de registros DPC | `ev_c7b3a7cbddcf2b0530adff7214a2ded06d173f06e9079a51366dc74ce8f87dd2` |
| Dossier lectura DPC | `ev_33e3c5eff70fb2a7d88f4322e847678325e2d635fea58550f9cfbe801aaadefb` |
| DMA RSP | `ev_2a3ed8d34c0c1208ff4b2316582d6118ecf061c1fd3ac01939df305c98a00130` |
| Audio | `ev_71c444fb937507c792915259dc9788d730ca5786571cf3fcf395c87015efdb4a` |
| CPU | `ev_76c856f6779020aecc7aed19148f87c657d7365d594f37c1dbcbbf5cf6bd5dc6` |
| Controlador | `ev_2860dd263064090d683a050afddc15026fe83860a69473cc3334ec329d869fd7` |

Los 20 resultados de pseudocódigo se guardaron. El análisis de controlador
produjo mucho pseudocódigo y avisos de flujo debido a límites de funciones
deficientes. Se mantiene el assembly de su rango FDE para una revisión
posterior. El proveedor quedó cerrado.

## Tablas de instrucciones CPU y RSP

Se recuperaron dos inicializadores de punteros a funciones en el ELF.
El de CPU abarca el RVA 0x1dbcaf0..0x1dbd20b y el de RSP 0x1f61590..0x1f61eac.
Son rutinas lineales con LEA relativas a RIP, escrituras a offsets del
objeto Device y algunas escrituras AVX que replican cuatro punteros.

`dispatch.py` interpreta únicamente esos inicializadores y resuelve los
slots GOT con las relocaciones del ELF. Devuelve los punteros observados
y coteja el número de slots y los nombres repetidos en las declaraciones
de `src/device/cpu.rs` y `src/device/rsp_cpu.rs`.

| Tabla | Slots | RVAs diferentes |
|---|---:|---:|
| CPU básica, SPECIAL y REGIMM | 160 | 115 |
| RSP básica, SPECIAL, REGIMM, COP0, COP2, LWC2, SWC2, vectoriales | 336 | 116 |

Las 231 direcciones diferentes son entradas exactas de FDE. El índice
`opcode-dispatch.tsv` incluye para cada uno de los 496 slots el opcode,
offset de la tabla, dirección de la escritura de puntero, RVA objetivo,
dirección Ghidra y nombre correspondiente en el código oficial.
Las funciones RSP con comportamiento idéntico a veces comparten una
dirección por optimización del compilador. Por ejemplo ADDI/ADDIU
y ADD/ADDU emplean una misma rutina cada par. Para una correlación se
exige que todas las apariciones de un nombre tengan el mismo puntero.
No se deduce de ello el comportamiento completo de la instrucción.

| Instrucción | Tabla | Opcode | RVA |
|---|---|---|---|
| ADDIU | CPU básica | 09 | 0x1db9910 |
| VMULF | RSP vectorial | 00 | 0x209ede0 |
| VMULU | RSP vectorial | 01 | 0x209ef70 |

Los listados `cpu-dispatch.asm` y `rsp-dispatch.asm` conservan
los dos inicializadores completos. Las funciones de COP0, COP1 y COP2
de CPU que tienen tablas adicionales necesitan correlación independiente.

La segunda ejecución de Ghidra sobre las 231 direcciones de handlers y
las dos rutinas inicializadoras recuperó 233 pseudocódigos y 233 listados
de instrucciones. El registro se conserva en
`../decompilation/opcodes/focused-inventory.tsv` y `opcodes.log`.
ADDIU muestra la suma de una palabra baja de 32 bits y el inmediato
interpretado como i16, con extensión de signo posterior a 64 bits.
VMULF muestra la selección de carril, productos de 16 bits, acumulación
de las tres palabras y el tratamiento de saturación de la salida.
Se puede contrastar el resultado de ambos con las pruebas nativas de
`../upstream`, además de las pruebas de los componentes WASM.

Para regenerar esta parte con el tag oficial y el binario instalado:

```sh
./dispatch.sh "$TARGET" > opcodes.log 2>&1
```
