#include "utils/init.h"
#include "utils/glutil.h"
#include "abspace/driver.h"

#include <psp2/kernel/threadmgr.h>

#include <falso_jni/FalsoJNI.h>
#include <so_util/so_util.h>

#ifndef NDK_PORT
#include "reimpl/controls.h"
#endif

int _newlib_heap_size_user = 256 * 1024 * 1024;

#ifdef USE_SCELIBC_IO
int sceLibcHeapSize = 4 * 1024 * 1024;
#endif

so_module so_mod;

int main() {
    /* Carga, relocación, resolución de imports y init del .so (ver utils/init.c). */
    soloader_init_all();

    gl_init();

    if (abspace_init(&so_mod, DATA_PATH, 960, 544) < 0) {
        /* TODO: mostrar error al usuario con utils/dialog.h */
        sceKernelExitDeleteThread(0);
    }

    while (1) {
#ifndef NDK_PORT
        controls_poll();
#endif
        abspace_frame();
        gl_swap();
    }

    abspace_shutdown();
    sceKernelExitDeleteThread(0);
}

#ifndef NDK_PORT
void controls_handler_key(int32_t keycode, ControlsAction action) {
    abspace_key(keycode, (int32_t)action);
}

void controls_handler_touch(int32_t id, float x, float y, ControlsAction action) {
    abspace_touch(id, x, y, (int32_t)action);
}

void controls_handler_analog(ControlsStickId which, float x, float y, ControlsAction action) {
    (void)action;
    if (which != CONTROLS_STICK_LEFT)
        return;
    abspace_axis(0, x);
    abspace_axis(1, y);
}
#endif
