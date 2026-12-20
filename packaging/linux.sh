#!/bin/bash
set -eu
umask 022
d=$(mktemp -d)
chmod 755 "$d"
install -d "$d/DEBIAN" "$d/usr/share/applications" "$d/usr/share/doc/groove-pilot"
install -Dm644 ../Linux/Live.gpb "$d/usr/share/groove-pilot/Live.gpb"
install -Dm644 ../Linux/bank.bin "$d/usr/share/groove-pilot/bank.bin"
install -Dm755 '../Linux/Groove Pilot' "$d/usr/bin/groove-pilot"
v='Groove Pilot.vst3/Contents/x86_64-linux/Groove Pilot.so'
install -Dm755 "../Linux/$v" "$d/usr/lib/vst3/$v"
install -m644 ../Linux/{*.txt,*.md,CREDITS,*GPL-*} "$d/usr/share/doc/groove-pilot/"
cat >"$d/DEBIAN/control" <<CONTROL
Package: groove-pilot
Version: 3.0.0~beta1
Architecture: amd64
Maintainer: Groove Pilot <maximprokopchuk@users.noreply.github.com>
Section: sound
Priority: optional
Installed-Size: $(du -sk "$d/usr"|cut -f1)
Depends: libc6 (>= 2.38), libstdc++6 (>= 13.1), libgcc-s1, libasound2t64 | libasound2, libfontconfig1, libfreetype6, libx11-6, libxext6, libxinerama1, libxrandr2, libxcursor1, libxrender1, libxcomposite1
Description: Drum sequencer, sampled instrument and MIDI generator
 Four-bar groove editor for desktop and VST3 hosts.
CONTROL
cat >"$d/usr/share/applications/groove-pilot.desktop" <<DESKTOP
[Desktop Entry]
Type=Application
Name=Groove Pilot
Exec=groove-pilot
Icon=audio-x-generic
Terminal=false
Categories=AudioVideo;Audio;Music;
DESKTOP
dpkg-deb --root-owner-group -Zxz -z4 --build "$d" groove-pilot_3.0.0~beta1_amd64.deb
