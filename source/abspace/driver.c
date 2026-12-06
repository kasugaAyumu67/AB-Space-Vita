/*
 * Driver JNI para libAngryBirdsSpace.so (Angry Birds Space, Rovio Fusion).
 *
 * Firmas verificadas en classes.dex (métodos native):
 *   NativeApplication.nativeConfig(String) -> void
 *   NativeApplication.nativeInit(int, int) -> void
 *   NativeApplication.nativeResize(int, int) -> boolean
 *   NativeApplication.nativeUpdate() -> boolean
 *   NativeApplication.nativeRender() -> boolean
 *   NativeApplication.nativePause/nativeResume/nativeDeinit() -> void
 *   MyInputHandler.nativeKeyInput(int, int, int, int) -> void
 *   MyInputHandler.nativeInput(int, float, float, int) -> void
 *   MyInputHandler.nativeInputAxis(int, float, int) -> void
 *
 * Pendiente de verificar en hardware: significado del String de nativeConfig,
 * códigos de acción de nativeInput (se asume MotionEvent: 0 down, 1 up, 2 move),
 * códigos de acción de nativeKeyInput (se asume KeyEvent: 0 down, 1 up) e índices
 * de nativeInputAxis (se asume 0 = X y 1 = Y del stick izquierdo).
 */
#include "driver.h"

#include <stdio.h>
#include <falso_jni/FalsoJNI.h>
#include "utils/logger.h"

typedef JNIEnv *JNIEnvPtr;
typedef void *JObj;
typedef void *JStr;

typedef void    (*fn_config)(JNIEnvPtr, JObj, JStr);
typedef void    (*fn_init)(JNIEnvPtr, JObj, int32_t, int32_t);
typedef uint8_t (*fn_resize)(JNIEnvPtr, JObj, int32_t, int32_t);
typedef uint8_t (*fn_bool)(JNIEnvPtr, JObj);
typedef void    (*fn_void)(JNIEnvPtr, JObj);
typedef void    (*fn_input)(JNIEnvPtr, JObj, int32_t, float, float, int32_t);
typedef void    (*fn_axis)(JNIEnvPtr, JObj, int32_t, float, int32_t);
typedef void    (*fn_keyin)(JNIEnvPtr, JObj, int32_t, int32_t, int32_t, int32_t);

static so_module *g_mod;
static JNIEnvPtr  g_env;

/* Objetos fake: el motor no los usa como campos en estas llamadas, pero deben ser no nulos. */
static char g_app_obj[64];
static char g_input_obj[64];
static JObj g_app   = g_app_obj;
static JObj g_input = g_input_obj;

#define SYM(cls, fn) ((void *)so_symbol(g_mod, "Java_com_rovio_fusion_" cls "_" fn))

static fn_config p_config;
static fn_init   p_init;
static fn_resize p_resize;
static fn_bool   p_update, p_render;
static fn_void   p_pause, p_resume, p_deinit;
static fn_keyin  p_keyin;
static fn_input  p_input;
static fn_axis   p_axis;

static JStr make_jstring(const char *s) {
    return (JStr)(*g_env)->NewStringUTF(g_env, s);
}

static int resolve_all(void) {
    p_config = SYM("NativeApplication", "nativeConfig");
    p_init   = SYM("NativeApplication", "nativeInit");
    p_resize = SYM("NativeApplication", "nativeResize");
    p_update = SYM("NativeApplication", "nativeUpdate");
    p_render = SYM("NativeApplication", "nativeRender");
    p_pause  = SYM("NativeApplication", "nativePause");
    p_resume = SYM("NativeApplication", "nativeResume");
    p_deinit = SYM("NativeApplication", "nativeDeinit");
    p_keyin  = SYM("MyInputHandler", "nativeKeyInput");
    p_input  = SYM("MyInputHandler", "nativeInput");
    p_axis   = SYM("MyInputHandler", "nativeInputAxis");

    if (!p_init || !p_update || !p_render) {
        l_fatal("Faltan símbolos JNI obligatorios de libAngryBirdsSpace.so.");
        return -1;
    }
    return 0;
}

int abspace_init(so_module *mod, const char *data_dir, int32_t w, int32_t h) {
    g_mod = mod;
    if (resolve_all() < 0)
        return -1;

    /* jni_init() ya corrió en soloader_init_all(), así que &jni es válido aquí. */
    g_env = &jni;

    if (p_config)
        p_config(g_env, g_app, make_jstring(data_dir));

    p_init(g_env, g_app, w, h);
    if (p_resize)
        p_resize(g_env, g_app, w, h);

    l_success("Angry Birds Space: motor inicializado.");
    return 0;
}

void abspace_frame(void) {
    p_update(g_env, g_app);
    p_render(g_env, g_app);
}

void abspace_shutdown(void) {
    if (p_pause)  p_pause(g_env, g_app);
    if (p_deinit) p_deinit(g_env, g_app);
}

void abspace_key(int32_t keycode, int32_t action) {
    /* CONTROLS_ACTION_DOWN = 1 -> KeyEvent.ACTION_DOWN = 0, y al revés para UP. */
    int32_t android_action = (action == 1) ? 0 : 1;
    if (p_keyin)
        p_keyin(g_env, g_input, 0, keycode, android_action, 0);
}

void abspace_touch(int32_t id, float x, float y, int32_t action) {
    if (p_input)
        p_input(g_env, g_input, action, x, y, id);
}

void abspace_axis(int32_t axis, float value) {
    if (p_axis)
        p_axis(g_env, g_input, axis, value, 0);
}
