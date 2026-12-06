#pragma once
#include <so_util/so_util.h>
#include <stdint.h>

/* Driver para libAngryBirdsSpace.so (Rovio Fusion). Reproduce desde C las
 * llamadas JNI que haría com.rovio.fusion.NativeApplication y MyInputHandler.
 * Firmas tomadas de classes.dex (métodos native). */
int  abspace_init(so_module *mod, const char *data_dir, int32_t w, int32_t h);
void abspace_frame(void);
void abspace_shutdown(void);
void abspace_key(int32_t keycode, int32_t action);      /* action: 0 down, 1 up */
void abspace_touch(int32_t id, float x, float y, int32_t action); /* 0 down, 1 up, 2 move */
void abspace_axis(int32_t axis, float value);
