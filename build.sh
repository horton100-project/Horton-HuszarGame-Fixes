#!/usr/bin/env bash
# Builds all binaries of the 1848 Windows 11 fix with MinGW (Linux or WSL).
#   sudo apt install gcc-mingw-w64-i686 nsis git zip cmake make dpkg
#   ./build.sh            -> dist/, Horton-HuszarGame-Fixes.zip, Horton-HuszarGame-Fixes-Telepito.exe, huszar-games_VERZIO_all.deb
#   VERZIO=0.4.0 ./build.sh   (otherwise taken from the git tag, or for test builds from kiadasok/)
set -euo pipefail
cd "$(dirname "$0")"

CC=i686-w64-mingw32-gcc
WINDRES=i686-w64-mingw32-windres
WINE_COMMIT=2ec53b8025b1e2575fa0a7e48c5e5626eedff337   # Wine source used for d3drm.dll (LGPL-2.1)
LJT=3.0.4                                              # libjpeg-turbo (IJG/BSD), a Halifax-javitashoz

rm -rf build dist
mkdir -p build dist

echo "== v1848fx.dll"
$CC -shared -O2 -s -Wall -Wno-unused-variable -Wno-unused-but-set-variable \
    -o dist/v1848fx.dll src/v1848fx/v1848fx.c src/v1848fx/v1848fx.def \
    -static-libgcc -lkernel32 -luser32 -lgdi32 -ldxguid -luuid

echo "== 1848_inditas.exe"
( cd src/launcher && $WINDRES res.rc -O coff -o ../../build/launcher_res.o )
$CC -municode -mwindows -O2 -s -Wall -o dist/1848_inditas.exe \
    src/launcher/1848_inditas.c build/launcher_res.o -static-libgcc -lgdi32

echo "== Huszar Games mentesszerkeszto"
( cd src/szerkeszto && $WINDRES szerk.rc -O coff -o ../../build/szerk_res.o )
$CC -municode -mwindows -O2 -s -Wall -finput-charset=UTF-8 -o dist/Huszar-mentesszerkeszto.exe \
    src/szerkeszto/szerk.c src/szerkeszto/mag.c src/hadjarat/csomag.c build/szerk_res.o -static-libgcc \
    -lcomctl32 -lcomdlg32 -lole32 -lshell32 -ladvapi32 -lgdi32 -lgdiplus -luser32

echo "== halifax.dll (libjpeg-turbo $LJT)"
git clone -q --depth 1 --branch "$LJT" https://github.com/libjpeg-turbo/libjpeg-turbo.git build/ljt
cat > build/mingw.cmake <<'VEGE'
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR i686)
set(CMAKE_C_COMPILER i686-w64-mingw32-gcc)
set(CMAKE_RC_COMPILER i686-w64-mingw32-windres)
VEGE
cmake -S build/ljt -B build/jpeg -DCMAKE_TOOLCHAIN_FILE="$PWD/build/mingw.cmake" -DCMAKE_INSTALL_PREFIX=/tmp/jpeg \
    -DENABLE_SHARED=0 -DWITH_SIMD=0 -DWITH_TURBOJPEG=0 -DCMAKE_BUILD_TYPE=Release >/dev/null
cmake --build build/jpeg --target jpeg-static -j2 >/dev/null
$CC -shared -O2 -s -Wall -Ibuild/ljt -Ibuild/jpeg -o build/halifax.dll src/halifax/halifax.c src/halifax/halifax.def \
    build/jpeg/libjpeg.a -Wl,--enable-stdcall-fixup -static-libgcc -ladvapi32 -lkernel32

echo "== hadjarat.dll"
$CC -shared -O2 -s -Wall -o build/hadjarat.dll src/hadjarat/telepit.c src/hadjarat/hadjarat.c src/szerkeszto/mag.c \
    src/hadjarat/hadjarat.def -Wl,--enable-stdcall-fixup -static-libgcc -lkernel32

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
cp build/ljt/LICENSE.md dist/licenses/libjpeg-turbo-LICENSE.md
cp build/ljt/README.ijg dist/licenses/libjpeg-turbo-README.ijg
( cd dist && zip -qr ../Horton-HuszarGame-Fixes.zip . )

echo "== telepito"
VERZIO="${VERZIO:-${GITHUB_REF_NAME:-}}"
VERZIO="${VERZIO#v}"
TESZT=()
if ! [[ "$VERZIO" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then          # nem kiadas: a legujabb kiadasi szoveg verzioja, "teszt" jelzessel
    VERZIO="$(ls kiadasok | sed -n 's/^v\([0-9]*\.[0-9]*\.[0-9]*\)\.md$/\1/p' | sort -V | tail -1)"
    VERZIO="${VERZIO:-0.0.0}"
    TESZT=(-DTESZT)
fi
echo "verzio: $VERZIO ${TESZT[*]:+(teszt)}"
$CC -shared -O2 -s -Wall -Wextra -o build/javito.dll src/telepito/javito.c src/telepito/javito.def \
    -Wl,--enable-stdcall-fixup -static-libgcc -ladvapi32 -lkernel32
makensis -V2 -DVERZIO="$VERZIO" ${TESZT[@]+"${TESZT[@]}"} src/telepito/telepito.nsi

echo "== Linux-csomag (.deb)"
$CC -O2 -s -Wall -mconsole -o build/segito.exe src/linux/segito.c -static-libgcc -luser32
rm -f huszar-games_*_all.deb
SEGITO="$PWD/build/segito.exe" bash src/linux/csomag.sh "$VERZIO${TESZT[*]:+~teszt}" "$PWD/Horton-HuszarGame-Fixes-Telepito.exe" "$PWD/huszar-games_${VERZIO}_all.deb"
ls -la huszar-games_*_all.deb dist Horton-HuszarGame-Fixes.zip Horton-HuszarGame-Fixes-Telepito.exe
