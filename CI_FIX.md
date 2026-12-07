# Fallo del job build-vpk (HTTP 403 en vdpm)

Causa: vitasdk-softfp/vdpm -> vita-headers/.travis.d/last_built_toolchain.py lee el token
de la variable de entorno TOKEN (no GITHUB_TOKEN). Sin ella, la API de GitHub devuelve
403 (60 req/h sin autenticar), el script no obtiene la URL, wget recibe una URL vacía
y tar/bzip2 fallan con exit code 2.

Cambios en .github/workflows/build.yml:
- TOKEN: secrets.GITHUB_TOKEN en el paso de instalación de VitaSDK.
- Crear /usr/local/vitasdk antes de restaurar el caché (evita errores tar "Cannot open").
- Clave de caché vitasdk-softfp-v3 -> v4 (la v3 quedó con una restauración parcial).
- Verificación final de arm-vita-eabi-gcc con mensaje claro si falta.
