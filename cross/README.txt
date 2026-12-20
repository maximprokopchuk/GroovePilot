These are engineering notes for reproducing the experimental x64 builds on Debian trixie.
Use CMakeLists.txt for ordinary native builds. For the direct builds extract the
included JUCE archive into /tmp. Put Debian development packages under /tmp/dev/usr
(ALSA, freetype, fontconfig, X11 including Xcursor, Xinerama and Xrandr, MinGW
GCC 14 posix with mingw-w64 headers). Run commands in the project directory.
For MinGW only, run the following adjustments to JUCE 8.0.6 and MinGW for
case sensitivity, missing UI Automation declarations and compiler differences.

sed -i '113c\    #define JUCE_64BIT 1' /tmp/JUCE-8.0.6/modules/juce_core/system/juce_TargetPlatform.h
sed -i '100r winfix.h' /tmp/JUCE-8.0.6/modules/juce_gui_basics/juce_gui_basics.cpp
sed -i '146s/JUCE_CLANG/JUCE_CLANG || defined(__MINGW32__)/' /tmp/JUCE-8.0.6/modules/juce_graphics/image_formats/juce_JPEGLoader.cpp
ln -s dbghelp.h /tmp/dev/usr/x86_64-w64-mingw32/include/Dbghelp.h
export PATH=/tmp/dev/usr/bin:$PATH
mkdir -p /tmp/win /tmp/linux
x86_64-w64-mingw32-g++-posix -c guid.cpp -o /tmp/win/guid.o
for p in linux win; do
  c=gcc
  if [[ $p = win ]];then c=x86_64-w64-mingw32-gcc-posix;fi
  j=/tmp/JUCE-8.0.6/modules
  $c -c bank.S -o /tmp/$p/bank.o
  $c -O1 -fPIC -DJUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1 -I$j -c $j/juce_graphics/juce_graphics_Sheenbidi.c -o /tmp/$p/sb.o
  bash cross/build $p main audio_plugin_client_VST3 graphics_Harfbuzz gui_basics graphics audio_processors core events data_structures audio_basics audio_formats gui_extra core_CompilationTime audio_devices audio_utils audio_plugin_client_Standalone
  bash cross/link $p
done

For test.cpp build it instead of main.cpp and link the Linux objects without
either audio_plugin_client wrapper. Create the Grooves directory before running.
The sample packer uses the two original Hydrogen kit directories from Debian
hydrogen-drumkits (see pack.py), ffmpeg and numpy. Original selected audio files
are also supplied in samples. No repacking is required to build the plugin.
For the extended MIDI library build packmidi.cpp with g++ -o /tmp/gpmidi,
then run variations.py with Python 3 and mido.
