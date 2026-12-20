# Groove Pilot 4 · Beta 1

**English** · [Русский](README.ru.md) · [Release notes](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v4.0.0-beta.1)

Find a beat, try it on an acoustic kit, edit individual hits and drag the result to your DAW. Version 4 adds **3,600 four-bar grooves**, six new kits and a searchable library.

![Groove browser filtered to Power Metal](Library.png)

## Downloads

Sign in with access to this private repository. All kits and grooves are included in each installer. The MIDI ZIP is for use in other instruments and DAWs.

| Platform or file | Download | Contents |
|---|---|---|
| macOS 12+ · Intel & Apple Silicon | [PKG](https://github.com/maximprokopchuk/GroovePilot/raw/35ac7793d43bd85eb263df8ca20f018597d9fe74/GroovePilot-4.0-beta-universal.pkg) | Standalone · AU · VST3 |
| Windows 10/11 · x64 | [EXE](https://github.com/maximprokopchuk/GroovePilot/raw/35ac7793d43bd85eb263df8ca20f018597d9fe74/GroovePilot-4.0-beta-win64.exe) | Standalone · VST3 |
| Debian 13 · amd64 | [DEB](https://github.com/maximprokopchuk/GroovePilot/raw/35ac7793d43bd85eb263df8ca20f018597d9fe74/groove-pilot_4.0.0~beta1_amd64.deb) | Standalone · VST3 |
| MIDI · 3,600 grooves | [ZIP](https://github.com/maximprokopchuk/GroovePilot/raw/35ac7793d43bd85eb263df8ca20f018597d9fe74/GroovePilot-4-MIDI.zip) | 1,200 each for rock, metal and blues |
| New kits · 62 s | [MP3](https://github.com/maximprokopchuk/GroovePilot/raw/35ac7793d43bd85eb263df8ca20f018597d9fe74/GroovePilot-4-sessions.mp3) | Six new kits |
| Demo · 48 kHz | [FLAC](https://github.com/maximprokopchuk/GroovePilot/raw/35ac7793d43bd85eb263df8ca20f018597d9fe74/GroovePilot-4-sessions.flac) | Stereo output from the instrument |
| Examples | [ZIP](https://github.com/maximprokopchuk/GroovePilot/raw/35ac7793d43bd85eb263df8ca20f018597d9fe74/GroovePilot-4-examples.zip) | Six .gpilot sessions, MIDI and a WAV riff |
| Checksums | [SHA-256](https://github.com/maximprokopchuk/GroovePilot/raw/35ac7793d43bd85eb263df8ca20f018597d9fe74/SHA256SUMS.txt) | Verify all seven files |

[All files](https://github.com/maximprokopchuk/GroovePilot/tree/35ac7793d43bd85eb263df8ca20f018597d9fe74) · [Version 3](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v3.0.0-beta.1)

**Before updating** back up your projects. V4 replaces the existing instrument and reads earlier sessions. Older versions cannot open files saved by v4. The Windows and macOS installers are unsigned by a commercial publisher.

## Find a beat

Open **Library**. The 3,600 new parts cover 12 substyles per genre, 100 grooves each. The 36 original grooves are also available under **All**. The MIDI collection is composed from programmed rhythmic templates. Each four-bar phrase has a distinct kick and snare grid, ignoring tempo, dynamics and microtiming.

1. Choose Rock, Metal or Blues. Narrow by style, pulse, feel, song part or search. The star saves a local favourite. **Reset** clears filters.
2. Click the triangle to play. Scroll by wheel or trackpad, drag the scrollbar or use the arrow keys to select a nearby groove. **Use kit** and **Use BPM** load the suggested sound and tempo. Leave them off to compare grooves with your own setup.
3. Choose **Edit in Groove** to change the pattern or **+ Add to song** to save it as a section. Selecting a groove replaces the current draft. Undo restores the previous edit.

## Transport, velocity and MIDI

![Exact velocity editor and two MIDI drag handles](Velocity.png)

- **Space** pauses or resumes local playback with the editor focused. **Stop** returns to the beginning. Click outside text fields first. When the DAW is playing in Sync mode it controls transport. Some DAWs intercept keyboard shortcuts.
- Drag a note vertically. Hold Shift for fine adjustment. Right-click a note, type a velocity from **1 to 127**, then press Enter. Use the wheel or the minus and plus buttons for one-unit changes. A plain click toggles the note. With a cycle enabled you edit the repeated source step.
- For one bar select **1**, **2**, **3** or **4** in Groove. This freezes Follow. Drag the mint **Drag MIDI Bar N** handle onto a MIDI track. The number is captured when the drag begins. The clip starts at zero and lasts one bar.
- **Drag MIDI 4 bars** exports the entire loop. **Drag MIDI song** exports the full arrangement. Clicking a handle saves a .mid file for hosts that cannot accept a drop.

## New recordings

The six included sessions follow the demo order. Open a .gpilot file, select Free and press Space.

| Project | Sound | Groove |
|---|---|---|
| Session-1 | Black Pearl | Classic Rock · 108 BPM |
| Session-2 | Red Zeppelin | Hard Rock · 128 BPM |
| Session-3 | Muldjord | Power Metal · 160 BPM |
| Session-4 | Blonde Bop | Texas Shuffle · 126 BPM |
| Session-5 | Bop Hot Rods | Slow Blues · 62 BPM |
| Session-6 | Busk Cajon | Delta Stomp · 88 BPM |

Muldjord has 104 multi-mic takes including two kick drums. The five AVL kits supply 400 mono sample slots with five dynamics per articulation. They use **Direct** alone. Repeated notes can alternate with a neighbouring layer. Busk maps cajon, shakers, tambourine, cymbal and congas onto the drum rows. Some AVL kits share auxiliary sounds.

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

Choose a style and audition a groove with the triangle. **16 groove presets** gives each pattern four orchestration choices across four feels. **Kit** changes the global sound for all rows set to Kit. **Pulse** sets the subdivision. **Feel** moves the backbeat without changing BPM. **Density** changes the number of hits.

Click a step to toggle it, right-click to set exact velocity. Lock a row with **L** before **Variation** or **Simplify**. Selecting a new pattern or preset resets the grid and locks. **Sync** follows the DAW transport. **Free** uses local playback.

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
sudo apt install ./groove-pilot_4.0.0~beta1_amd64.deb
groove-pilot
```

The VST3 goes in `/usr/lib/vst3`. Remove the package with `sudo apt remove groove-pilot`. The Linux VST3 was tested in Pedalboard with all six new kits at 48 kHz.

**Windows runtime.** If Windows reports missing MSVCP140 or VCRUNTIME140 libraries, install the [Microsoft Visual C++ x64 Redistributable](https://aka.ms/vs/17/release/vc_redist.x64.exe).

## Build from source

Use CMake 3.22+, a C++20 compiler and JUCE system dependencies. The repository includes JUCE 8.0.6 and the sound bank. On macOS use Xcode Command Line Tools, on Windows use Visual Studio 2022 with C++. On Linux install pkg-config and development headers for ALSA, FreeType, Fontconfig, X11, Xext, Xinerama, Xrandr, Xcursor, Xrender and Xcomposite.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 3
```

Find native builds in `build/GroovePilot_artefacts/Release`. To create the universal installer on macOS, run `bash packaging/macos.sh` from the repository root. See [packaging scripts](packaging) and [cross-compilation notes](cross/README.txt).

For a manual build keep `sound/Live.gpb`, `sound/Tama.gpb`, `sound/Sessions.gpb` and `bank.bin` together. The installers place these in `/Library/Application Support/Groove Pilot`, `C:\Program Files\Groove Pilot` or `/usr/share/groove-pilot`. A user copy in the JUCE application data folder under `Groove Pilot` takes priority. If the interface says **Bank missing**, reinstall all four files. Allow several seconds for the first load and about 610 MB of memory shared across instances of the same loaded module.

## Tests and licenses

[Version 4 tests](v4tests.h) re-read every exported groove, compare 12 single-bar exports with playback, test transport, velocity and scrolling, exercise all six new banks and render the demo. [Catalogue audit](catalogue/audit.cpp) ignores timing offsets, velocity and tempo. Regenerate the catalogue using `python catalogue/compose.py`. The library is compiled into the instrument.

**Drum samples provided by DrumGizmo.org**. MuldjordKit by Lars Muldjord is adapted under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Use the preceding credit in album notes. AVL Drumkits by Glen MacArthur, with Robin Gareus on Black Pearl and Red Zeppelin, and the five AVL demo performances use [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/). Check attribution and share-alike requirements before publishing adaptations. [Detailed credits](sound/NOTICE.txt).


[Version 3 tests](v3tests.h) check all 1,880 mic channels, alternating takes and pedals, WAV import, saved state, a synthetic bass riff and five renders. The stereo mixes in Live.gpb use Ogg Vorbis compression at the source sample rates. The FLAC demo preserves the rendered output with short fades.

**Music credits** — DRSKit and CrocellKit by DrumGizmo.org and Crocell were adapted under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Where you credit other performers, include the appropriate drum sample credit. See [sources, changes and sample wording](sound/NOTICE.txt).


[Engine tests](test.cpp) check note counts, audio output and state restoration for the 36 original grooves. [Transport tests](demo.h) cover 90, 120 and 160 BPM. [Version 2 tests](v2tests.h) compare every exported hit with real-time output and check import, state migration, morph endpoints and hand limits.

Project code and JUCE use [AGPLv3](AGPL-3.0). The VST3 SDK uses the [GPLv3 option](SDK-LICENSE.txt). [Colombo](samples/Colombo.txt) by Marcos Guglielmetti is GPL-2.0-or-later with a composition exception. Pacific by Luc Tanguay and Bransin James Anderson and the original v1 demo are [CC BY-SA 3.0 US](https://creativecommons.org/licenses/by-sa/3.0/us/). See [sample credits](samples/CREDITS) and [processing details](README.txt). No Toontrack samples are included.
