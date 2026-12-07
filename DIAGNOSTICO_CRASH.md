# Diagnóstico del crash (core psp2dmp, hilo ABSP00001)

Log: el arranque llega a "Controls initialized" y luego crashea.

Análisis del core (ARM, ELF CORE):
- Carga del .so en 0x98000000 (LOAD_ADDRESS), bloque rwx_block 0x98000000 / 0x6e9000.
- Stack del hilo principal en la región 0x813c1000–0x81401000; sp = 0x81400d48 (dentro del stack).
- lr = 0x9839e7cc y pc = 0x9839f810, ambos dentro del .so.
- Instrucción en pc: ldr r3,[r0]. r0 = 0, es decir, el JNIEnv* que la .so toma de un global es NULL.
- Ese global nunca se rellena porque JNI_OnLoad no se llamaba (so_initialize solo ejecuta init_array).

Fix aplicado: llamar a JNI_OnLoad(&jvm, NULL) tras jni_init() (source/utils/init.c).

Pendiente de verificar en hardware:
- Que el log muestre "JNI_OnLoad ejecutado".
- Si vuelve a crashear, revisar el siguiente error con el nuevo core.
