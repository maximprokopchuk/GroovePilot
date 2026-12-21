#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
build=build/mac-universal
cmake -S . -B "$build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" -DCMAKE_OSX_DEPLOYMENT_TARGET=12.0
cmake --build "$build" --config Release --parallel 3
out="$build/GroovePilot_artefacts/Release"
root=$(mktemp -d)
stage() {
  local src="$out/$1/Groove Pilot.$2" dir="$root/$3"
  mkdir -p "$dir"
  ditto "$src" "$dir/Groove Pilot.$2"
  local bundle="$dir/Groove Pilot.$2"
  lipo "$bundle/Contents/MacOS/Groove Pilot" -verify_arch arm64 x86_64
  codesign --force --sign - --timestamp=none "$bundle"
  codesign --verify --strict "$bundle"
}
stage Standalone app Applications
stage VST3 vst3 Library/Audio/Plug-Ins/VST3
stage AU component Library/Audio/Plug-Ins/Components
docs="$root/Library/Application Support/Groove Pilot"
mkdir -p "$docs"
cp sound/{Live.gpb,Tama.gpb,Sessions.gpb,NOTICE.txt} bank.bin AGPL-3.0 GPL-3 JUCE-LICENSE.md SDK-LICENSE.txt README.txt samples/{CREDITS,Colombo.txt,GPL-2} "$docs/"
pkg=GroovePilot-6.0.2-universal.pkg
pkgbuild --root "$root" --identifier music.groovepilot.installer --version 6.0.2 --install-location / --ownership recommended "$build/GroovePilot-component.pkg"
productbuild --distribution packaging/Distribution.xml --resources packaging/installer-resources \
  --package-path "$build" "$pkg"
xar -tf "$pkg" > "$build/package-files"
for lang in en ru; do
  for page in Welcome Conclusion; do
    grep -F "Resources/$lang.lproj/$page.html" "$build/package-files"
  done
done
pkgutil --payload-files "$build/GroovePilot-component.pkg" | tee "$build/manifest.txt"
for ext in app component vst3; do
  grep -F "Groove Pilot.$ext/Contents/MacOS/Groove Pilot" "$build/manifest.txt"
done
shasum -a 256 "$pkg" > "$pkg.sha256"
