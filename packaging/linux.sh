#!/bin/bash
set -eu
umask 022
d=$(mktemp -d)
chmod 755 "$d"
install -d "$d/DEBIAN" "$d/usr/share/applications" "$d/usr/share/doc/groove-pilot"
install -Dm644 ../Linux/Live.gpb "$d/usr/share/groove-pilot/Live.gpb"
install -Dm644 ../Linux/Tama.gpb "$d/usr/share/groove-pilot/Tama.gpb"
install -Dm644 ../Linux/Sessions.gpb "$d/usr/share/groove-pilot/Sessions.gpb"
install -Dm644 ../Linux/icon.png "$d/usr/share/icons/hicolor/1024x1024/apps/groove-pilot.png"
install -Dm644 ../Linux/icon.svg "$d/usr/share/icons/hicolor/scalable/apps/groove-pilot.svg"
install -Dm644 ../Linux/bank.bin "$d/usr/share/groove-pilot/bank.bin"
install -Dm755 '../Linux/Groove Pilot' "$d/usr/bin/groove-pilot"
v='Groove Pilot.vst3/Contents/x86_64-linux/Groove Pilot.so'
install -Dm755 "../Linux/$v" "$d/usr/lib/vst3/$v"
install -m644 ../Linux/{*.txt,*.md,CREDITS,*GPL-*} "$d/usr/share/doc/groove-pilot/"
cat >"$d/DEBIAN/control" <<CONTROL
Package: groove-pilot
Version: 6.0.2
Architecture: amd64
Maintainer: Groove Pilot <maximprokopchuk@users.noreply.github.com>
Section: sound
Priority: optional
Installed-Size: $(du -sk "$d/usr"|cut -f1)
Depends: libc6 (>= 2.38), libstdc++6 (>= 13.1), libgcc-s1, libasound2t64 | libasound2, libfontconfig1, libfreetype6, libx11-6, libxext6, libxinerama1, libxrandr2, libxcursor1, libxrender1, libxcomposite1
Description: Drum sequencer, sampled instrument and MIDI generator
 Includes the standalone app, VST3 instrument and shared sound banks.
 Open Groove Pilot from Applications or rescan VST3 in your DAW.
 Choose a groove in Library and press Play.
CONTROL
cat >"$d/usr/share/applications/groove-pilot.desktop" <<DESKTOP
[Desktop Entry]
Type=Application
Name=Groove Pilot
Exec=groove-pilot
Icon=groove-pilot
Terminal=false
Categories=AudioVideo;Audio;Music;
DESKTOP
dpkg-deb --root-owner-group -Zxz -z4 --build "$d" groove-pilot_6.0.2_amd64.deb
