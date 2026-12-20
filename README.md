# Groove Pilot 3 · Beta 1

**English** · [Русский](README.ru.md) · [Release notes](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v3.0.0-beta.1)

Build a four-bar groove, shape the sound of each drum, then arrange a song or drag the MIDI into your DAW. Groove Pilot 3 adds 376 acoustic takes, a drum mixer and Audio Follow.

![Groove Pilot 3 mixer](Mixer.png)

## Downloads

Sign in with access to this private repository. Each installer includes all three new kits and the classic sounds.

| Platform or file | Download | Contents |
|---|---|---|
| macOS 12+ · Intel & Apple Silicon | [PKG](https://github.com/maximprokopchuk/GroovePilot/raw/d5a8eaf32ba5594b7c3b75f3c2e5bff9a3d68e21/GroovePilot-3.0-beta-universal.pkg) | Standalone · AU · VST3 |
| Windows 10/11 · x64 | [EXE](https://github.com/maximprokopchuk/GroovePilot/raw/d5a8eaf32ba5594b7c3b75f3c2e5bff9a3d68e21/GroovePilot-3.0-beta-win64.exe) | Standalone · VST3 |
| Debian 13 · amd64 | [DEB](https://github.com/maximprokopchuk/GroovePilot/raw/d5a8eaf32ba5594b7c3b75f3c2e5bff9a3d68e21/groove-pilot_3.0.0~beta1_amd64.deb) | Standalone · VST3 |
| Kit comparison · 30 s | [MP3](https://github.com/maximprokopchuk/GroovePilot/raw/d5a8eaf32ba5594b7c3b75f3c2e5bff9a3d68e21/GroovePilot-3-compare.mp3) | Identical groove across three kits |
| Styles · 30 s | [MP3](https://github.com/maximprokopchuk/GroovePilot/raw/d5a8eaf32ba5594b7c3b75f3c2e5bff9a3d68e21/GroovePilot-3-styles.mp3) | Rock, metal and blues |
| Plugin output · 50 s | [FLAC](https://github.com/maximprokopchuk/GroovePilot/raw/d5a8eaf32ba5594b7c3b75f3c2e5bff9a3d68e21/GroovePilot-3-studio.flac) | Five takes at their original output levels |
| Examples | [ZIP](https://github.com/maximprokopchuk/GroovePilot/raw/d5a8eaf32ba5594b7c3b75f3c2e5bff9a3d68e21/GroovePilot-3-examples.zip) | Projects, MIDI and a WAV for Audio Follow |
| MIDI library | [ZIP](https://github.com/maximprokopchuk/GroovePilot/raw/d5a8eaf32ba5594b7c3b75f3c2e5bff9a3d68e21/GroovePilot-MIDI.zip) | 36 grooves and 576 variations |
| Checksums | [SHA-256](https://github.com/maximprokopchuk/GroovePilot/raw/d5a8eaf32ba5594b7c3b75f3c2e5bff9a3d68e21/SHA256SUMS.txt) | Verify all eight downloads |

[All files](https://github.com/maximprokopchuk/GroovePilot/tree/d5a8eaf32ba5594b7c3b75f3c2e5bff9a3d68e21) · [Version 2](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v2.0.0-beta.1)

**Upgrading from v1 or v2** — back up your projects first. V3 replaces the previous plug-in and reads its saved state. Older versions cannot open files saved by v3.

## Listen and play

The comparison switches every ten seconds from **DRS Rock** to **Crocell Metal** to **DRS Brushes**. Each plays the same 108 BPM performance at the same mix settings. Listen for the quiet snare notes and the change from closed to open hi-hat. The styles demo moves from rock to double pedal at 0:10 and a brush shuffle at 0:18.

Unzip the examples. Choose **Open → Take-1.gpilot**, switch **Sync** to **Free** and press **Play**. Choose another **Kit** in the top bar to keep your mix. Take 4 is double pedal at 160 BPM. Take 5 is a shuffle at 90 BPM. Open **Example.gpilot** for a ten-bar song with nine sections.

## Mixer

**Room rock**, **Tight metal** and **Brush club** load a kit and reset the mix, including row overrides. **Undo** restores the previous edit. You can switch between Song and Mixer without interrupting the arrangement. Undo during a song returns you to the Song page.

- Click an instrument name to audition. Use **Source** to follow the global kit, borrow a drum from another kit or import a mono/stereo WAV up to 576,000 frames. **Save** and DAW state include active custom one-shots. Keep the originals if you later change sources.
- **Hit** chooses articulations such as ride bell, pedal hi-hat and alternate crash. Crocell also has a china. Drag Level, Pan, Tune (±12 semitones) or Decay. Right-click a slider to reset. **M** mutes and **S** solos the audio channel. MIDI stays active.
- **Direct**, **Overheads** and **Room** blend the recorded mics. Crashes use the nearest overhead for Direct. Classic sounds and custom WAVs use Direct alone. Compression and Drive affect the stereo mix. Master sets output gain.
- DRS Rock and DRS Brushes come from DRSKit 2.1. Crocell Metal uses CrocellKit 1.1. The stick snares have eight velocity bands with three takes each. Brushes have six bands with three takes each. Crocell alternates left and right pedal recordings. Open hats fade when closed. Some auxiliary brush hits use DRS stick recordings.
- Live MIDI supports notes 37, 40, 44, 47, 52, 53 and 57 for extra hits. CC4 controls note 42 from open through half-open to closed. Explicit row mappings take priority. MIDI export uses the eight mapped pitches. Mixer articulation overrides affect internal playback.

## Audio Follow

Set the tempo and pulse, then choose **Studio → Load WAV**. Start the guitar or bass recording on the first beat. Groove Pilot detects attacks in up to four bars and snaps them to the straight or triplet grid. At 100% the kick follows the extracted rhythm. Lower the slider to blend in the original kick. **Clear riff** removes the guide. Try **Example-bass.wav** at 120 BPM. The example uses a synthetic bass line.

Use a clean isolated part. The detector relies on level changes and pick transients. Sustained notes and dense mixes may cause misses. The project keeps the rhythm. The audio track stays outside the project.

## Groove

![Groove selection, kit and step editor](Pilot.png)

Choose a style and audition a groove with the triangle. **16 groove presets** gives each of the 36 patterns four orchestration choices across four feels. **Kit** changes the global sound for all rows set to Kit. **Pulse** sets the subdivision. **Feel** moves the backbeat without changing BPM. **Density** changes the number of hits.

Click a step to toggle it, right-click for velocity. Lock a row with **L** before **Variation** or **Simplify**. Selecting a new pattern or preset resets the grid and locks. **Sync** follows the DAW transport. **Free** uses local playback.

## Studio

![Morph, MIDI Follow and per-instrument rhythm controls](Studio.png)

- **Morph** blends the current grid with a second library groove. The slider picks between competing hits and interpolates shared velocities. Locked rows stay on A.
- **MIDI riff** reads note starts and velocities from all tracks in the first four bars of a PPQ MIDI file. Chords collapse to the strongest hit per step. Short riffs repeat. At 100% the kick follows the quantized riff. **Import drums** instead loads mapped notes into the four-bar grid.
- **Cycle length** loops the first N steps of a row. **Pulses / bar** divides a bar evenly into 1–16 pulses. Try five ride hits against four kicks. With both controls active, the cycle supplies the accents and rests. Click a number to reset it. The Studio preview shows the resulting first bar.
- **Player** limits simultaneous hand strokes, travel between instruments, conflicting hi-hat strikes and kick speed. This is a per-bar heuristic. It does not simulate full-body motion.
- **MIDI note** remaps the eight rows. Assigning an occupied note swaps the two rows. **Reset GM** restores 36, 38, 42, 46, 51, 49, 48 and 41.

## Song

![Nine sections in Song view](Song.png)

**+ Add groove** takes a snapshot of your draft. **Generate song** replaces the arrangement with a 56-bar starting point. Use **Undo** to recover the previous arrangement. Click a section name on the right to cycle its label. Adjust length, energy and the final beat, then move or duplicate the section. Songs hold up to 16 sections of 1–32 bars each. Groove and Studio play the draft. Song plays and exports the arrangement when it contains sections.

The meter is fixed at 4/4. MIDI export uses Type 0, channel 10, 480 PPQ and one tempo. For EZdrummer, drag the MIDI to its track and stop Groove Pilot in Free mode to avoid doubling. For live routing, select **MIDI only** and connect the plug-in output in a host that supports MIDI routing.

## Installation

Close the DAW before installation and rescan instruments afterward.

**macOS.** Open the PKG and follow Installer. The app goes in `/Applications`, the AU in `/Library/Audio/Plug-Ins/Components` and the VST3 in `/Library/Audio/Plug-Ins/VST3`. In Logic Pro, select the Audio Unit. The beta package has no Developer ID signature or Apple notarization. Gatekeeper may block it. Verify the checksum and source before approving installation. The build checks both CPU architectures and bundle signatures. Playback in a Mac DAW has not been tested.

**Windows.** Run the EXE as administrator. The app appears in the Start menu and the VST3 goes in `C:\Program Files\Common Files\VST3`. Remove it through Installed apps. This installer is unsigned. The Windows build has not been tested in a DAW.

**Debian.** From your download directory, run

```bash
sudo apt install ./groove-pilot_3.0.0~beta1_amd64.deb
groove-pilot
```

The VST3 goes in `/usr/lib/vst3`. Remove the package with `sudo apt remove groove-pilot`. The Linux VST3 was tested in Pedalboard with all three new kits at 44.1, 48 and 96 kHz.

**Windows runtime.** If Windows reports missing MSVCP140 or VCRUNTIME140 libraries, install the [Microsoft Visual C++ x64 Redistributable](https://aka.ms/vs/17/release/vc_redist.x64.exe).

## Build from source

Use CMake 3.22+, a C++20 compiler and JUCE system dependencies. The repository includes JUCE 8.0.6 and the sound bank. On macOS use Xcode Command Line Tools, on Windows use Visual Studio 2022 with C++. On Linux install pkg-config and development headers for ALSA, FreeType, Fontconfig, X11, Xext, Xinerama, Xrandr, Xcursor, Xrender and Xcomposite.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 3
```

Find native builds in `build/GroovePilot_artefacts/Release`. To create the universal installer on macOS, run `bash packaging/macos.sh` from the repository root. See [packaging scripts](packaging) and [cross-compilation notes](cross/README.txt).

For a manual build keep `sound/Live.gpb` and `bank.bin` together. The installers place these in `/Library/Application Support/Groove Pilot`, `C:\Program Files\Groove Pilot` or `/usr/share/groove-pilot`. A user copy in the JUCE application data folder under `Groove Pilot` takes priority. If the interface says **Bank missing**, reinstall both files. Allow several seconds for the first load and about 400 MB of memory shared across instances of the same loaded module.

## Tests and licenses

[Version 3 tests](v3tests.h) check all 1,880 mic channels, alternating takes and pedals, WAV import, saved state, a synthetic bass riff and five renders. The stereo mixes in Live.gpb use Ogg Vorbis compression at the source sample rates. The FLAC demo preserves the rendered output with short fades. MP3 previews have level adjustments.

**Music credits** — DRSKit and CrocellKit by DrumGizmo.org and Crocell were adapted under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Where you credit other performers, include the appropriate drum sample credit. See [sources, changes and sample wording](sound/NOTICE.txt).


[Engine tests](test.cpp) check note counts, audio output and state restoration for all 36 grooves. [Transport tests](demo.h) cover 90, 120 and 160 BPM. [Version 2 tests](v2tests.h) compare every exported hit with real-time output and check import, state migration, morph endpoints and hand limits.

Project code and JUCE use [AGPLv3](AGPL-3.0). The VST3 SDK uses the [GPLv3 option](SDK-LICENSE.txt). [Colombo](samples/Colombo.txt) by Marcos Guglielmetti is GPL-2.0-or-later with a composition exception. Pacific by Luc Tanguay and Bransin James Anderson and the original v1 demo are [CC BY-SA 3.0 US](https://creativecommons.org/licenses/by-sa/3.0/us/). See [sample credits](samples/CREDITS) and [processing details](README.txt). No Toontrack samples are included.
