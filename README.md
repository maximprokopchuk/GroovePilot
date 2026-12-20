# Groove Pilot 6.0.0

**English** · [Русский](README.ru.md) · [Release notes](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v6.0.0)

Play a real drummer’s four-bar loop, adjust a hi-hat with a pedal and mix individual drum and microphone tracks in your DAW. Version 6 adds **343 Live MIDI performances**, optional high-detail DRS and Crocell recordings, and **13 stereo sends** alongside the main mix.

![Microphone layers and DAW outputs](Mics.png)

## Downloads

The installers include 12 kit options and all 3,979 grooves. The optional Deep banks are hosted by DrumGizmo. You can try the instrument with the compact kits first.

| Platform or file | Download | Contents |
|---|---|---|
| macOS 12+ · Intel & Apple Silicon | [PKG](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.0/GroovePilot-6.0.0-universal.pkg) | Standalone · AU · VST3 |
| Windows 10/11 · x64 | [EXE](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.0/GroovePilot-6.0.0-win64.exe) | Standalone · VST3 |
| Debian 13 · amd64 | [DEB](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.0/groove-pilot_6.0.0_amd64.deb) | Standalone · VST3 |
| All MIDI · 3,979 grooves | [ZIP](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.0/GroovePilot-6.0.0-MIDI.zip) | 343 live, 3,600 programmed, 36 originals |
| Live MIDI | [ZIP](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.0/GroovePilot-6.0.0-Live-MIDI.zip) | 343 performances by 10 drummers |
| A/B · 51 s | [MP3](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.0/GroovePilot-6.0.0-AB.mp3) | Rock, metal and blues, Compact then Deep |
| A/B · 48 kHz | [FLAC](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.0/GroovePilot-6.0.0-AB.flac) | Same comparison in lossless audio |
| Examples | [ZIP](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.0/GroovePilot-6.0.0-examples.zip) | Six A/B projects with MIDI, a riff and Audio Follow |
| Checksums | [SHA-256](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.0/SHA256SUMS.txt) | Verify the eight files above |
| DRSKit 2.1 | [ZIP · 2.80 GB](https://drumgizmo.org/kits/DRSKit/DRSKit2_1.zip) | Optional · Rock and Brushes |
| CrocellKit 1.1 | [ZIP · 5.65 GB](https://drumgizmo.org/kits/CrocellKit/CrocellKit1_1.zip) | Optional · Metal |

[All 6.0.0 files](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v6.0.0) · [Latest release](https://github.com/maximprokopchuk/GroovePilot/releases/latest) · [Release history](https://github.com/maximprokopchuk/GroovePilot/releases)

**Before updating** back up your projects. V6 replaces the existing instrument and reads earlier sessions. Older versions cannot open files saved by v6. The Windows and macOS installers are unsigned by a commercial publisher.

## Compare Compact and Deep

Each pair uses identical exported MIDI, kit, tempo and mixer settings. The second pass enables the Deep recordings, bleed at 26%, snare wires at 34% and the pedal engine with 8% opening. Both versions have short fades and a fixed gain per excerpt for −20 LUFS. The examples ZIP includes the projects and MIDI.

| Kit | Compact → Deep | Performance |
|---|---|---|
| DRS Rock | 0:00 → 0:09 | Rock Live 82 · 120 BPM |
| Crocell Metal | 0:18 → 0:25 | Power Metal 01 · 160 BPM |
| DRS Brushes | 0:32 → 0:41.6 | Blues Live 02 · 112 BPM |

## Live MIDI

![Live performances in the Library](Played.png)

Select **Library → Live MIDI**. To hear the recorded tempo, select **Free** and **Use BPM** before picking a performance. Filter by style, drummer, pulse or search. The 343 four-bar excerpts cover ten players and 18 styles including 129 rock grooves and three blues shuffles. The source has no dedicated metal category. Use the programmed Metal collection for double-kick patterns.

Selection starts in **Drummer → A Original → As played**. The first stroke starts at zero. Relative onsets and velocities are preserved at 480 PPQ. **On grid** snaps to the editor grid. A single cell can hold multiple strokes. Editing the velocity scales them together, and deleting the cell removes them. Some articulations use extra MIDI pitches. Changing pulse or feel can re-grid the part. **B Live** applies extra performance processing.

## Add Deep sounds

1. Open **Mics → Get ZIP** or use the links above. Extract the entire archive onto a local drive. Keep the original file names. The compact library works without either download.
2. Select **Link folder** and choose the extracted **DRSKit** or **CrocellKit** directory, or its parent. Wait for **Deep on** before rendering. The interface falls back to the compact bank during loading or if files are unavailable. Re-link missing folders on each new computer.
3. Choose **Rock**, **Brushes** or **Metal**. Toggle **Deep on** to compare with the compact samples. The path is remembered on the computer. The project saves the switches, without embedding the external WAV files. Both banks together add about 1.26 GB of sample data in shared RAM.
4. **Bleed** mixes other close mics. **Snare wires** adds the snare-bottom signal captured during strikes on other instruments. Compact kits use short DRS microphone layers triggered with each row. Deep uses the synchronized channels of the actual take.

Deep reads a selection of 765 original multichannel files, about 5.07 GB of WAVs. DRS provides 352 takes for sticks and brushes. Crocell provides 413, including 98 snare takes and 49 right and 51 left kick hits. Velocity selects a moving group of neighbouring takes. Up to 12 are eligible with Vary takes. The number of available recordings depends on the drum. The original 13 or 15 microphone channels are mixed to seven channels per take in memory.

**CC4 pedal** blends adjacent recorded positions on the closed-hat row. Try **Opening** with no controller connected. Incoming CC4 takes precedence, with 0 open and 127 closed. Deep Crocell includes tight, loose, half-open and open positions. DRS Rock also uses a shank hit. Other kits offer fewer positions. Turn CC4 pedal off to restore the earlier stepped behaviour.

## Separate DAW outputs

Enable extra stereo outputs for the instrument in the DAW. Active sends light up in Mics. Outputs 1–8 after the main mix carry the eight direct rows. Sends 9–13 carry Overheads, Room, Bleed, Snare wires and Ambience. They follow channel settings and bypass master drive, gain and compression. **Mix + stems** keeps the main output active. Use **Stems only** to avoid doubling when summing all the sends. With no sends connected, the main stereo mix stays active. **MIDI only** mutes all audio. Host support varies.

## Drummer

![Drummer and performance controls](Drummer.png)

1. Open a groove, press **Space**, then open **Drummer**. Try **Rock**, **Metal**, **Blues** or **Session**. Selecting a preset enables **B Live**. **A Original** bypasses Drummer. Existing v1–v4 projects start on A. New sessions start with Rock.
2. **Snare offset** and **Hats & cymbals** move strokes up to 24 ms earlier or later. **Timing spread** adds up to 15 ms of shared beat motion and independent stroke variation. Timing is rounded to MIDI ticks and limited at bar edges and high tempos. The first kick on beat one stays anchored.
3. **Accents** shapes strong and weak beats. **Ghost notes** controls the chance of a quiet pickup before a snare accent. **Rebound** softens fast repeats and damps earlier drum tails. Lock a row in Groove to preserve its written timing and velocities. Use A to export the original edit.
4. **Vary takes** chooses neighbouring recorded hits in the nine studio and session kits. **Auto accents** can add ride bell (53), right crash (57) or Crocell rimshot (40) where both kit and map permit. Programmed grooves use eight mapped pitches when this is off. **Limb limits** applies to A and B. An incoming MIDI controller keeps its timing. In B, CC4 changes hi-hat damping and polyphonic aftertouch chokes the ride or crash.
5. **Ambience** adds a simulated stereo room. **Decay** adjusts the tail from 0.15 to 1.60 seconds. Start low on multi-mic kits and try more on mono AVL kits. The recorded room is controlled separately in Mixer.
6. **New take** changes timing, dynamics and take selection without rewriting the grid. Right-click a slider to restore the preset value. The choice is saved with the project. Playback and MIDI export use the same timing, velocities, additional hits and pitches at the same BPM. MIDI omits audio effects and sample choices. Drummer applies to the whole project.

## Find a beat

![Groove browser filtered to Power Metal](Library.png)

Open **Library**. The 3,600 parts cover 12 substyles per genre, 100 grooves each. The 36 original grooves are also available under **All**. These 3,600 grooves use programmed rhythmic templates. Each four-bar phrase has a distinct kick and snare grid, ignoring tempo, dynamics and microtiming.

1. Choose Rock, Metal or Blues. Narrow by style, pulse, feel, song part or search. The star saves a local favourite. **Reset** clears filters.
2. Click the triangle to play. Scroll by wheel or trackpad, drag the scrollbar or use the arrow keys to select a nearby groove. **Use kit** and **Use BPM** load the suggested sound and tempo. Leave them off to compare grooves with your own setup.
3. Choose **Edit in Groove** to change the pattern or **+ Add to song** to save it as a section. Selecting a groove replaces the current draft. Undo restores the previous edit.

## Transport, velocity and MIDI

![Exact velocity editor and two MIDI drag handles](Velocity.png)

- **Space** pauses or resumes local playback with the editor focused. **Stop** returns to the beginning. Click outside text fields first. When the DAW is playing in Sync mode it controls transport. Some DAWs intercept keyboard shortcuts.
- Drag a note vertically. Hold Shift for fine adjustment. Right-click a note, type a velocity from **1 to 127**, then press Enter. Use the wheel or the minus and plus buttons for one-unit changes. A plain click toggles the note. With a cycle enabled you edit the repeated source step.
- For one bar select **1**, **2**, **3** or **4** in Groove. This freezes Follow. Drag the mint **Drag MIDI Bar N** handle onto a MIDI track. The number is captured when the drag begins. The clip starts at zero and lasts one bar.
- **Drag MIDI 4 bars** exports the entire loop. **Drag MIDI song** exports the full arrangement. Clicking a handle saves a .mid file for hosts that cannot accept a drop.

## Acoustic kits

Muldjord has 104 multi-mic takes including two kick drums. The five AVL kits supply 400 mono sample slots with five dynamics per articulation. They use **Direct** alone. Repeated notes can alternate with a neighbouring layer. Busk maps cajon, shakers, tambourine, cymbal and congas onto the drum rows. Some AVL kits share auxiliary sounds.

## Mixer

![Mixer, instrument articulations and microphone levels](Mixer.png)

**Room rock**, **Tight metal** and **Brush club** load a kit and reset the mix, including row overrides. **Undo** restores the previous edit. Mixer and Drummer keep the arrangement running when opened from Song.

- Click an instrument name to audition. Use **Source** to follow the global kit, borrow a drum from another kit or import a mono/stereo WAV up to 576,000 frames. **Save** and DAW state include active custom one-shots. Keep the originals if you later change sources.
- **Hit** chooses articulations such as ride bell, pedal hi-hat and alternate crash. Crocell also has a china. Drag Level, Pan, Tune (±12 semitones) or Decay. Right-click a slider to reset. **M** mutes and **S** solos the audio channel. MIDI stays active.
- **Direct**, **Overheads** and **Room** blend the recorded mics. Crashes use the nearest overhead for Direct. Classic sounds and custom WAVs use Direct alone. Compression and Drive affect the stereo mix. Master sets output gain.
- DRS Rock and DRS Brushes come from DRSKit 2.1. Crocell Metal uses CrocellKit 1.1. The stick snares have eight velocity bands with three takes each. Brushes have six bands with three takes each. Crocell alternates left and right pedal recordings. Open hats fade when closed. Some auxiliary brush hits use DRS stick recordings.
- Live MIDI supports notes 37, 40, 44, 47, 52, 53 and 57 for extra hits. CC4 controls note 42 from open through half-open to closed. Explicit row mappings take priority. With Auto accents off, programmed grooves use the eight mapped pitches. Mixer articulation overrides affect internal playback.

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
- **Drummer → Limb limits** limits simultaneous hand strokes, travel between instruments, conflicting hi-hat strikes and kick speed. This is a per-bar heuristic. It does not simulate full-body motion.
- **MIDI note** remaps the eight rows. Assigning an occupied note swaps the two rows. **Reset GM** restores 36, 38, 42, 46, 51, 49, 48 and 41.

## Song

![Nine sections in Song view](Song.png)

**+ Add groove** takes a snapshot of your draft. **Generate song** replaces the arrangement with a 56-bar starting point. Use **Undo** to recover the previous arrangement. Click a section name on the right to cycle its label. Adjust length, energy and the final beat, then move or duplicate the section. Songs hold up to 16 sections of 1–32 bars each. Groove and Studio play the draft. Song plays and exports the arrangement when it contains sections.

The meter is fixed at 4/4. MIDI export uses Type 0, channel 10, 480 PPQ and one tempo. For EZdrummer, drag the MIDI to its track and stop Groove Pilot in Free mode to avoid doubling. For live routing, select **MIDI only** and connect the plug-in output in a host that supports MIDI routing.

## Installation

Close the DAW before installation and rescan instruments afterward.

**macOS.** Open the PKG and follow Installer. The app goes in `/Applications`, the AU in `/Library/Audio/Plug-Ins/Components` and the VST3 in `/Library/Audio/Plug-Ins/VST3`. In Logic Pro, select the Audio Unit. The package has no Developer ID signature or Apple notarization. Gatekeeper may block it. Verify the checksum and source before approving installation. The build checks both CPU architectures and bundle signatures. Playback in a Mac DAW has not been tested.

**Windows.** Run the EXE as administrator. The app appears in the Start menu and the VST3 goes in `C:\Program Files\Common Files\VST3`. Remove it through Installed apps. This installer is unsigned. The Windows build has not been tested in a DAW.

**Debian.** From your download directory, run

```bash
sudo apt install ./groove-pilot_6.0.0_amd64.deb
groove-pilot
```

The VST3 goes in `/usr/lib/vst3`. Remove the package with `sudo apt remove groove-pilot`. The Linux VST3 was tested in Pedalboard with the three demo kits at 44.1, 48 and 96 kHz.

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

[Version 6 tests](v6tests.h) re-read all Live MIDI exports, verify 24,860 note onsets and velocities, test bus isolation, state migration, pedal control and optionally load both banks. Set GP_KITS to the directory containing drskit_data and crocellkit_data to run the expansion checks. The packaged Linux VST3 was also tested with all 14 stereo buses enabled.

The Live MIDI excerpts adapt the [Groove MIDI Dataset](https://magenta.tensorflow.org/datasets/groove) by Google Magenta, 2019, under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). See [individual credits and offsets](catalogue/performances.csv), [generation script](catalogue/performances.py) and [sound credits](sound/NOTICE.txt). The v6 audio comparisons use DRSKit and CrocellKit and are shared under CC BY 4.0.

[Version 4 tests](v4tests.h) re-read every exported groove, compare 12 single-bar exports with playback, test transport, velocity and scrolling, exercise the six banks introduced in v4 and render their demo. [Catalogue audit](catalogue/audit.cpp) ignores timing offsets, velocity and tempo. Regenerate the catalogue using `python catalogue/compose.py`. The library is compiled into the instrument.

[Version 5 tests](v5tests.h) check 14,544 bar plans, timing, note separation, sample alternation, room decay, legacy projects with WAVs and the six A/B renders against their exported MIDI. They also check individual bar exports for a 56-bar song, CC4 damping and cymbal choking.

**Drum samples provided by DrumGizmo.org**. MuldjordKit by Lars Muldjord is adapted under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Use the preceding credit in album notes. AVL Drumkits by Glen MacArthur, with Robin Gareus on Black Pearl and Red Zeppelin, and the five AVL demo performances use [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/). Check attribution and share-alike requirements before publishing adaptations. [Detailed credits](sound/NOTICE.txt).

[Version 3 tests](v3tests.h) check all 1,880 mic channels, alternating takes and pedals, WAV import, saved state, a synthetic bass riff and five renders. The stereo mixes in Live.gpb use Ogg Vorbis compression at the source sample rates. The FLAC demo preserves the rendered output with level matching and short fades.

**Music credits** — DRSKit and CrocellKit by DrumGizmo.org and Crocell were adapted under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Where you credit other performers, include the appropriate drum sample credit. See [sources, changes and sample wording](sound/NOTICE.txt).

[Engine tests](test.cpp) check note counts, audio output and state restoration for the 36 original grooves. [Transport tests](demo.h) cover 90, 120 and 160 BPM. [Version 2 tests](v2tests.h) compare every exported hit with real-time output and check import, state migration, morph endpoints and hand limits.

Project code and JUCE use [AGPLv3](AGPL-3.0). The VST3 SDK uses the [GPLv3 option](SDK-LICENSE.txt). [Colombo](samples/Colombo.txt) by Marcos Guglielmetti is GPL-2.0-or-later with a composition exception. Pacific by Luc Tanguay and Bransin James Anderson and the original v1 demo are [CC BY-SA 3.0 US](https://creativecommons.org/licenses/by-sa/3.0/us/). See [sample credits](samples/CREDITS) and [processing details](README.txt). No Toontrack samples are included.
