#!/bin/bash
# A Linux-csomag (.deb) osszeallitasa: csomag.sh VERZIO TELEPITO.exe KIMENET.deb
set -e
cd "$(dirname "$0")"; V="$1"; T="$(mktemp -d)"; P="$T/p"
mkdir -p "$P/DEBIAN" "$P/usr/bin" "$P/usr/share/huszar-games" "$P/usr/share/applications" "$P/usr/share/icons/hicolor/256x256/apps" "$P/usr/share/doc/huszar-games"
sed "s/@VERZIO@/$V/" huszar-games > "$P/usr/bin/huszar-games"
cp "$2" "$P/usr/share/huszar-games/Horton-HuszarGame-Fixes-Telepito.exe"
cp "${SEGITO:-segito.exe}" "$P/usr/share/huszar-games/"
cp huszar-games.png "$P/usr/share/icons/hicolor/256x256/apps/"
cp huszar-games.desktop "$P/usr/share/applications/"
cp ../../LICENSE "$P/usr/share/doc/huszar-games/copyright"
cat > "$P/DEBIAN/control" <<V
Package: huszar-games
Version: $V
Section: games
Priority: optional
Architecture: all
Installed-Size: $(du -sk "$P/usr" | cut -f1)
Maintainer: Szilvasi David <horton100-project@users.noreply.github.com>
Homepage: https://github.com/horton100-project/Horton-HuszarGame-Fixes
Depends: wine | wine-stable | wine-devel | wine-staging, wine32:i386 | wine-stable-i386:i386 | wine-devel-i386:i386 | wine-staging-i386:i386, zenity, unar, xdg-user-dirs, x11-xserver-utils, xvfb, xauth, procps, fonts-liberation
Description: Huszár Games játékok (1848, Pro Libertate, Hunyadi hadai) Linuxon
 Az eredeti, letöltött játékot telepíti Wine alá, felteszi rá a
 Horton-HuszarGame-Fixes javítást, és a menüből indítja.
 A játékok nincsenek a csomagban.
V
find "$P" -type d -exec chmod 755 {} +; find "$P" -type f -exec chmod 644 {} +; chmod 755 "$P/usr/bin/huszar-games"
dpkg-deb --root-owner-group -Zxz -b "$P" "$3"; rm -rf "$T"
