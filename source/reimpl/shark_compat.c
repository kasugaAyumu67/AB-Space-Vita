/*
 * Compatibilidad: el commit de vitaGL usado por este repo llama a
 * shark_set_shader_association_path(), que la versión de vitaShaRK instalada
 * por vdpm en CI no exporta (error de enlace en lib/vitagl/source/vgl.c).
 * Esta función solo configura la caché de shaders, así que un stub vacío basta.
 * Se declara débil: si la librería real la define, esa versión se usa.
 */
#include <stddef.h>

__attribute__((weak)) void shark_set_shader_association_path(const char *path) {
    (void)path;
}
