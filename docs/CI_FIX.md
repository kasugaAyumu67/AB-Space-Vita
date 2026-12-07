# Fallo del job build-vpk

1) HTTP 403 en vdpm: last_built_toolchain.py lee el token de la variable TOKEN (no GITHUB_TOKEN).
   Corregido pasando TOKEN: secrets.GITHUB_TOKEN al paso de instalación.
2) "/usr/local/vitasdk already exists": vdpm aborta si el directorio existe.
   Por eso no se debe crear /usr/local/vitasdk antes de instalar (se quitó el mkdir/chown).
3) Clave de caché vitasdk-softfp-v3 -> v4 (la v3 quedó con una restauración parcial).
4) Verificación final de arm-vita-eabi-gcc con mensaje claro si falta.
