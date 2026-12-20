# Groove Pilot 2 · Beta 1

**English** · [Русский](README.ru.md) · [Release notes](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v2.0.0-beta.1)

Turn a four-bar drum groove into a full arrangement. Play the built-in acoustic kits, drive another drum instrument over MIDI or drag a finished song into your DAW.

![Groove Pilot song view with nine sections](Song.png)

## Downloads

Sign in with access to this private repository. Both sample libraries are built in.

| Platform or file | Download | Contents |
|---|---|---|
| macOS 12+ · Intel & Apple Silicon | [PKG](https://github.com/maximprokopchuk/GroovePilot/raw/816d609ae1f326ced95bfec7b6b80f26fdcd259a/GroovePilot-2.0-beta-universal.pkg) | Standalone · AU · VST3 |
| Windows 10/11 · x64 | [EXE](https://github.com/maximprokopchuk/GroovePilot/raw/816d609ae1f326ced95bfec7b6b80f26fdcd259a/GroovePilot-2.0-beta-win64.exe) | Standalone · VST3 |
| Debian 13 · amd64 | [DEB](https://github.com/maximprokopchuk/GroovePilot/raw/816d609ae1f326ced95bfec7b6b80f26fdcd259a/groove-pilot_2.0.0~beta1_amd64.deb) | Standalone · VST3 |
| Example project | [ZIP](https://github.com/maximprokopchuk/GroovePilot/raw/816d609ae1f326ced95bfec7b6b80f26fdcd259a/GroovePilot-2-example.zip) | .gpilot session, source riff and exported song |
| 20-second demo | [MP3](https://github.com/maximprokopchuk/GroovePilot/raw/816d609ae1f326ced95bfec7b6b80f26fdcd259a/GroovePilot-2-demo.mp3) | Hear the example project |
| MIDI library | [ZIP](https://github.com/maximprokopchuk/GroovePilot/raw/816d609ae1f326ced95bfec7b6b80f26fdcd259a/GroovePilot-MIDI.zip) | 36 grooves and 576 variations |
| Checksums | [SHA-256](https://github.com/maximprokopchuk/GroovePilot/raw/816d609ae1f326ced95bfec7b6b80f26fdcd259a/SHA256SUMS.txt) | Verify all six downloads |

[All files](https://github.com/maximprokopchuk/GroovePilot/tree/816d609ae1f326ced95bfec7b6b80f26fdcd259a) · [Version 1](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v1.0.0-beta.1)

**Upgrading from v1?** Back up your sessions first. V2 replaces the original plug-in and reads its saved state. V1 cannot read projects saved by v2. Test the upgrade on a copy of your DAW project.

## Try the included song

Unzip the example. Choose **Open → Example.gpilot**, switch **Sync** to **Free** and press **Play**. The song loops through nine sections in 20 seconds. Choose a section, click **Edit in Groove**, make a change, return to **Song** and press **Replace with draft**. Click **Drag / Save song** to save MIDI with section markers or drag it to your DAW. **Save** stores the complete project, including the riff, as a .gpilot file.

## Groove

![Groove selection, kit and step editor](Pilot.png)

Choose a style and audition a groove with the triangle. **16 groove presets** gives each of the 36 patterns four orchestration choices across four feels. **Kit** changes the global sound between Colombo, Pacific and Colombo Drive. **Pulse** sets the subdivision. **Feel** moves the backbeat without changing BPM. **Density** changes the number of hits.

Click a step to toggle it, right-click for velocity. Lock a row with **L** before **Variation** or **Simplify**. Selecting a new pattern or preset resets the grid and locks. **Sync** follows the DAW transport. **Free** uses local playback.

## Studio

![Morph, MIDI Follow and per-instrument rhythm controls](Studio.png)

- **Morph** blends the current grid with a second library groove. The slider picks between competing hits and interpolates shared velocities. Locked rows stay on A.
- **Load riff** reads note starts and velocities from all tracks in the first four bars of a PPQ MIDI file. Chords collapse to the strongest hit per step. Short riffs repeat. At 100% the kick follows the quantized riff. **Import drums** instead loads mapped notes into the four-bar grid.
- **Cycle length** loops the first N steps of a row. **Pulses / bar** divides a bar evenly into 1–16 pulses. Try five ride hits against four kicks. With both controls active, the cycle supplies the accents and rests. Click a number to reset it. The Studio preview shows the resulting first bar.
- **Player** limits simultaneous hand strokes, travel between instruments, conflicting hi-hat strikes and kick speed. This is a per-bar heuristic. It does not simulate full-body motion.
- **MIDI note** remaps the eight rows. Assigning an occupied note swaps the two rows. **Reset GM** restores 36, 38, 42, 46, 51, 49, 48 and 41.

## Song

**+ Add groove** takes a snapshot of your draft. **Generate song** replaces the arrangement with a 56-bar starting point. Use **Undo** to recover the previous arrangement. Click a section name on the right to cycle its label. Adjust length, energy and the final beat, then move or duplicate the section. Songs hold up to 16 sections of 1–32 bars each. Groove and Studio play the draft. Song plays and exports the arrangement when it contains sections.

The meter is fixed at 4/4. MIDI export uses Type 0, channel 10, 480 PPQ and one tempo. For EZdrummer, drag the MIDI to its track and stop Groove Pilot in Free mode to avoid doubling. For live routing, select **MIDI only** and connect the plug-in output in a host that supports MIDI routing.

## Installation

Close the DAW before installation and rescan instruments afterward.

**macOS.** Open the PKG and follow Installer. The app goes in `/Applications`, the AU in `/Library/Audio/Plug-Ins/Components` and the VST3 in `/Library/Audio/Plug-Ins/VST3`. In Logic Pro, select the Audio Unit. The beta package has no Developer ID signature or Apple notarization. Gatekeeper may block it. Verify the checksum and source before approving installation. The build checks both CPU architectures and bundle signatures. Playback in a Mac DAW has not been tested.

**Windows.** Run the EXE as administrator. The app appears in the Start menu and the VST3 goes in `C:\Program Files\Common Files\VST3`. Remove it through Installed apps. This installer is unsigned. The Windows build has not been tested in a DAW.

**Debian.** From your download directory, run

```bash
sudo apt install ./groove-pilot_2.0.0~beta1_amd64.deb
groove-pilot
```

The VST3 goes in `/usr/lib/vst3`. Remove the package with `sudo apt remove groove-pilot`. The Linux VST3 was tested in Pedalboard.

**Windows runtime.** If Windows reports missing MSVCP140 or VCRUNTIME140 libraries, install the [Microsoft Visual C++ x64 Redistributable](https://aka.ms/vs/17/release/vc_redist.x64.exe).

## Build from source

Use CMake 3.22+, a C++20 compiler and JUCE system dependencies. The repository includes JUCE 8.0.6 and the sound bank. On macOS use Xcode Command Line Tools, on Windows use Visual Studio 2022 with C++. On Linux install pkg-config and development headers for ALSA, FreeType, Fontconfig, X11, Xext, Xinerama, Xrandr, Xcursor, Xrender and Xcomposite.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 3
```

Find native builds in `build/GroovePilot_artefacts/Release`. To create the universal installer on macOS, run `bash packaging/macos.sh` from the repository root. See [packaging scripts](packaging) and [cross-compilation notes](cross/README.txt).

## Tests and licenses

[Engine tests](test.cpp) check note counts, audio output and state restoration for all 36 grooves. [Transport tests](demo.h) cover 90, 120 and 160 BPM. [Version 2 tests](v2tests.h) compare every exported hit with real-time output and check import, state migration, morph endpoints and hand limits.

Project code and JUCE use [AGPLv3](AGPL-3.0). The VST3 SDK uses the [GPLv3 option](SDK-LICENSE.txt). [Colombo](samples/Colombo.txt) by Marcos Guglielmetti is GPL-2.0-or-later with a composition exception. Pacific by Luc Tanguay and Bransin James Anderson and the demo are [CC BY-SA 3.0 US](https://creativecommons.org/licenses/by-sa/3.0/us/). See [sample credits](samples/CREDITS) and [processing details](README.txt). No Toontrack samples are included.
