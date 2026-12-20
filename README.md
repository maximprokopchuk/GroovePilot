# Groove Pilot · 1.0 Beta

**English** · [Русский](README.ru.md)

Pick a groove, fit the kick to your riff and drag four bars of MIDI into your DAW. Groove Pilot runs as a plug-in or a standalone drum instrument. Play the built-in acoustic kits or send the part to EZdrummer.

![Groove browser, instrument density controls and four-bar editor](Pilot.png)

## Downloads

Sign in to GitHub with access to this private repository. Each installer includes the sound library. The MIDI pack is optional.

| Platform | Download | Includes |
| --- | --- | --- |
| macOS 12+ · Apple Silicon and Intel | [Universal PKG](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/GroovePilot-1.0-beta-universal.pkg) | Standalone app, Audio Unit and VST3 |
| Windows 10/11 · x64 | [EXE installer](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/GroovePilot-1.0-beta-win64.exe) | Choose the app, VST3 or both |
| Debian 13 · amd64 | [DEB package](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/groove-pilot_1.0.0~beta1_amd64.deb) | Standalone app and VST3 |
| Any DAW with MIDI import | [MIDI pack](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/GroovePilot-MIDI.zip) | 36 grooves and 576 generated variations |
| Audio preview | [MP3 demo](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/GroovePilot-demo.mp3) | Rock, metal and blues |
| File verification | [SHA-256 checksums](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/SHA256SUMS.txt) | All five downloads |

[Beta release](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v1.0.0-beta.1) · [Browse files](https://github.com/maximprokopchuk/GroovePilot/tree/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7)

## Install

Close your DAW first. After installation, reopen it, rescan plug-ins and add Groove Pilot to an instrument track.

**macOS.** Open the PKG and follow Installer. The app goes in `/Applications`, the AU in `/Library/Audio/Plug-Ins/Components` and the VST3 in `/Library/Audio/Plug-Ins/VST3`. In Logic Pro, select the Audio Unit. The beta package has no Developer ID signature or Apple notarization. Gatekeeper may block it. Verify the checksum and source before approving installation. The build checks both CPU architectures and bundle signatures. Playback in a Mac DAW has not been tested.

**Windows.** Run the EXE as administrator. The app appears in the Start menu and the VST3 goes in `C:\Program Files\Common Files\VST3`. Remove it through Installed apps. This experimental MinGW build is unsigned and has not been run on Windows.

**Debian.** From your download directory, run

```bash
sudo apt install ./groove-pilot_1.0.0~beta1_amd64.deb
groove-pilot
```

The VST3 goes in `/usr/lib/vst3`. Remove the package with `sudo apt remove groove-pilot`. The Linux VST3 was tested in Pedalboard.

## Make your first groove

1. Turn down your monitors. Choose a genre under **All styles** and press the triangle beside a groove. The browser has 36 starting grooves. Import the extra MIDI files directly into your DAW.
2. **Kit** cycles through Colombo, Pacific and Colombo Drive, a processed Colombo preset. Changing kits keeps the rhythm.
3. **Pulse** sets the subdivision. **Feel** switches between Half, Normal and Double at the same BPM. Adjust **Density** for each instrument.
4. Click a step to add or remove a hit. Right-click to cycle through velocities. Use **L** to lock a row before choosing **Variation** or **Simplify**. Selecting a different groove clears locks and edits.
5. Click **Drag / Save MIDI** to save a file or drag it to a compatible host. **Sync** follows the DAW transport. **Free** lets you start and stop the loop yourself.

### EZdrummer

Drag the exported MIDI to your EZdrummer track. Switch Groove Pilot to **Free** and stop it to avoid doubling. For live routing, select **MIDI only** and connect the plug-in’s MIDI output to EZdrummer in a host that supports this setup.

| Kick | Snare | Hi-hat | Open hat | Ride | Crash | High tom | Floor tom |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 36 | 38 | 42 | 46 | 51 | 49 | 48 | 41 |

The loop is four bars of 4/4. MIDI export uses Type 0, channel 10 and 480 PPQ. The editor does not yet support MIDI import or custom articulation maps.

## Build from source

Use CMake 3.22+, a C++20 compiler and JUCE system dependencies. The repository includes JUCE 8.0.6 and the sound bank. On macOS use Xcode Command Line Tools, on Windows use Visual Studio 2022 with C++. On Linux install pkg-config and development headers for ALSA, FreeType, Fontconfig, X11, Xext, Xinerama, Xrandr, Xcursor, Xrender and Xcomposite.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 3
```

Find native builds in `build/GroovePilot_artefacts/Release`. To create the universal installer on macOS, run `bash packaging/macos.sh` from the repository root. See [packaging scripts](packaging) and [cross-compilation notes](cross/README.txt).

## Tests and licenses

[Engine tests](test.cpp) check note counts, audio output and state restoration for all 36 grooves. [Transport tests](demo.h) cover 90, 120 and 160 BPM. The demo plays Backbeat Drive, Iron Gallop and Porch Shuffle.

Project code and JUCE use [AGPLv3](AGPL-3.0). The VST3 SDK uses the [GPLv3 option](SDK-LICENSE.txt). [Colombo](samples/Colombo.txt) by Marcos Guglielmetti is GPL-2.0-or-later with a composition exception. Pacific by Luc Tanguay and Bransin James Anderson and the demo are [CC BY-SA 3.0 US](https://creativecommons.org/licenses/by-sa/3.0/us/). See [sample credits](samples/CREDITS) and [processing details](README.txt). No Toontrack samples are included.
