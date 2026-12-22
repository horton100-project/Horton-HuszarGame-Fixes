#!/usr/bin/env bash
# Builds all binaries of the 1848 Windows 11 fix with MinGW (Linux or WSL).
#   sudo apt install gcc-mingw-w64-i686 nsis git zip
#   ./build.sh            -> dist/, Horton-HuszarGame-Fixes.zip and Horton-HuszarGame-Fixes-Telepito.exe
#   VERZIO=0.4.0 ./build.sh   (otherwise taken from the git tag)
set -euo pipefail
cd "$(dirname "$0")"

CC=i686-w64-mingw32-gcc
WINDRES=i686-w64-mingw32-windres
WINE_COMMIT=2ec53b8025b1e2575fa0a7e48c5e5626eedff337   # Wine source used for d3drm.dll (LGPL-2.1)

rm -rf build dist
mkdir -p build dist

echo "== v1848fx.dll"
$CC -shared -O2 -s -Wall -Wno-unused-variable -Wno-unused-but-set-variable \
    -o dist/v1848fx.dll src/v1848fx/v1848fx.c src/v1848fx/v1848fx.def \
    -static-libgcc -lkernel32 -luser32 -ldxguid -luuid

echo "== 1848_inditas.exe"
( cd src/launcher && $WINDRES res.rc -O coff -o ../../build/launcher_res.o )
$CC -municode -mwindows -O2 -s -Wall -o dist/1848_inditas.exe \
    src/launcher/1848_inditas.c build/launcher_res.o -static-libgcc -lgdi32

echo "== d3drm.dll (Wine $WINE_COMMIT)"
git clone -q --filter=blob:none --no-checkout https://github.com/wine-mirror/wine.git build/wine
git -C build/wine sparse-checkout set dlls/d3drm include >/dev/null
git -C build/wine checkout -q "$WINE_COMMIT"
mkdir -p build/d3drm
cp build/wine/dlls/d3drm/*.c build/wine/dlls/d3drm/*.h build/d3drm/
cp build/wine/include/d3drmwin.h build/wine/include/rmxfguid.h build/d3drm/
mkdir -p build/d3drm/shim/wine
cp build/wine/include/wine/list.h build/d3drm/shim/wine/
cp src/d3drm/shim/wine/debug.h build/d3drm/shim/wine/
cp src/d3drm/extra.c src/d3drm/d3drm.def build/d3drm/
( cd build/d3drm
  $CC -c -O2 -Ishim -DCOBJMACROS '-DARRAY_SIZE(x)=(sizeof(x)/sizeof((x)[0]))' \
      -Werror=implicit-function-declaration -Wno-incompatible-pointer-types -Wno-int-conversion *.c
  $CC -shared -o ../../dist/d3drm.dll *.o d3drm.def -Wl,--enable-stdcall-fixup -static-libgcc \
      -lddraw -ld3dxof -ldxguid -luuid -lole32 -lm -s )

echo "== csomag"
cp telepites.ps1 README.md LICENSE dist/
mkdir -p dist/nyelv/hu && cp -r nyelv/hu/Data dist/nyelv/hu/
mkdir -p dist/licenses
cp src/d3drm/COPYING.LIB dist/licenses/d3drm-LGPL-2.1.txt
printf 'd3drm.dll: Wine project, LGPL-2.1, source: https://github.com/wine-mirror/wine/tree/%s/dlls/d3drm\nbuild script: build.sh in https://github.com/horton100-project/Horton-HuszarGame-Fixes\n' "$WINE_COMMIT" > dist/licenses/d3drm-SOURCE.txt
( cd dist && zip -qr ../Horton-HuszarGame-Fixes.zip . )

echo "== telepito"
VERZIO="${VERZIO:-${GITHUB_REF_NAME:-$(git describe --tags --abbrev=0 2>/dev/null || true)}}"
VERZIO="${VERZIO#v}"
[[ "$VERZIO" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || VERZIO=0.0.0      # teszt build (nem tag)
$CC -shared -O2 -s -Wall -Wextra -o build/javito.dll src/telepito/javito.c src/telepito/javito.def \
    -Wl,--enable-stdcall-fixup -static-libgcc -ladvapi32 -lkernel32
makensis -V2 -DVERZIO="$VERZIO" src/telepito/telepito.nsi
ls -la dist Horton-HuszarGame-Fixes.zip Horton-HuszarGame-Fixes-Telepito.exe
