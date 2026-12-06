# Angry Birds Space – PS Vita port

Port del APK oficial de Angry Birds Space (Android, Rovio) a PS Vita mediante un loader de `.so`,
basado en el repo de Sonic 1 (solobop / soloader-boilerplate).
El binario `.so` y los assets del juego **no** se incluyen en este repositorio.

## Archivos del juego (no se suben al repo)

1. Abre tu APK con un explorador ZIP y extrae `lib/armeabi-v7a/libAngryBirdsSpace.so`.
2. Copia los assets del juego según la estructura que indique el port.
3. En el Vita, colócalos en `ux0:data/abspace/`.

## Compilar

Por GitHub Actions (workflow `build-vpk`). El VPK se sube como artefacto `abspace_vita`.

## Estado

- [ ] Reemplazar `source/sonic1/driver.c` por el driver de Angry Birds Space (los símbolos JNI de `com.rovio`).
- [ ] Confirmar símbolos que el `.so` requiere y completar `source/dynlib.c`.
- [ ] Ajustar archivos de datos que carga `main.c`.
- [ ] Probar arranque, gráficos (vitaGL), audio y controles en hardware.

## Créditos

- Loader: solobop / soloader-boilerplate y so_util, de Volodymyr Atamanenko, basado en el trabajo de TheFloW.
- FalsoJNI y vitaGL, de Rinnegatamante y colaboradores.
- Angry Birds Space © Rovio Entertainment. Este proyecto no está afiliado a Rovio.
