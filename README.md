# Groove Pilot · Drums and MIDI grooves

**Download 6.0.2**<br>
**[macOS PKG](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-universal.pkg)** · **[Windows EXE](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-win64.exe)** · **[Linux DEB](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/groove-pilot_6.0.2_amd64.deb)** · [SHA-256](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/SHA256SUMS.txt)

**English** · [Русский](README.ru.md) · [Quick start](#start) · [Installation](#installation) · [Help](#help) · [All files](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v6.0.2)

Start with a drummer’s performance or a programmed beat. Shape the feel, fit the kick to your riff and drag the MIDI into your session. **12 kits and 3,979 grooves** are included in the standalone app, AU and VST3 instrument.

English is the default. Click **РУС** next to the logo for Russian or **EN** to switch back. Your choice is saved on this computer.

![Live MIDI performances in the Library with drummer and style filters](docs/en/Played.png)

<a id="start"></a>

## Quick start

1. Choose **Free → Library → Live MIDI**. Enable **Use BPM**, pick a performance and press **Play** or **Space**. For fast double kicks, search the programmed collection for **Power Metal**.
2. Select **Edit in Groove** to change hits and velocities. Try **Drummer → B Live** to vary timing, accents and ghost notes. Switch to **A Original** to hear the source performance.
3. Choose **+ Add to song** to save a section. In **Song**, reorder sections and drag the MIDI to a DAW track.

## Build a drum part

| Feel and dynamics | Arrangement |
|---|---|
| ![Drummer timing and accent controls](docs/en/Drummer.png) | ![Song editor with section lengths and fills](docs/en/Song.png) |

- **Play to a riff** — Set tempo and pulse. In **Studio → Load WAV**, load up to four bars of guitar or bass starting on beat one. Use Audio Follow to build a rhythm around the attacks.
- **Arrange** — Use up to 16 sections of 1–32 bars in 4/4. Set the energy and ending for each. **Generate song** creates a 56-bar starting point.
- **Export** — Drag a groove or song into the DAW. MIDI uses channel 10 at 480 PPQ. When driving another drum instrument, select **MIDI only** to avoid playing both kits.

<a id="banks"></a>

## Mix the kit

![Microphone channels, continuous hi-hat pedal and separate outputs](docs/en/Mics.png)

Use **Mixer** for individual drums and **Mics** for bleed, snare wires and pedal opening. In a compatible host, route eight direct channels and five microphone or ambience channels to **13 stereo sends** alongside the main mix. Use **Stems only** when summing those sends in your DAW.

The compact kits are ready to play. For more recorded hits, extract [DRSKit 2.1 · 2.80 GB](https://drumgizmo.org/kits/DRSKit/DRSKit2_1.zip) for rock and brushes or [CrocellKit 1.1 · 5.65 GB](https://drumgizmo.org/kits/CrocellKit/CrocellKit1_1.zip) for metal. Choose **Mics → Link folder** and wait for **Deep on**. Keep the external WAV files on disk.

## Listen and try

| Download | Contents |
|---|---|
| [MP3](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-AB.mp3) · [FLAC](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-AB.flac) | Compact and Deep recordings of the same rock, metal and blues parts |
| [All MIDI](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-MIDI.zip) · [Live MIDI](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-Live-MIDI.zip) | 343 performances by 10 drummers, 3,600 programmed beats and 36 originals in the full library |
| [Examples](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-examples.zip) | Six comparison projects, MIDI and a riff for Audio Follow |

<a id="installation"></a>

## Installation

Save your project and quit Groove Pilot and your DAW. Run one installer, then reopen the host and rescan plug-ins if needed.

| System | Package | Includes |
|---|---|---|
| macOS 12+ · Apple Silicon + Intel | PKG | App in Applications · AU · VST3 |
| Windows 10/11 · x64 | EXE | App in Start · VST3 |
| Ubuntu 24.04 · Debian 13 · x86_64 | DEB | Desktop app · VST3 |

The installer includes the sound banks. On Linux, run `sudo apt install ./groove-pilot_6.0.2_amd64.deb` in the download folder.

> The Mac package has no Developer ID signature or Apple notarization. The Windows installer is unsigned. Verify the source and checksum before opening the file.

<details>
<summary>Verify your download</summary>

Download the SHA-256 list above. Run the command in your download folder and compare all 64 characters with the entry for your file. If they differ, discard the download.

| System | Command |
|---|---|
| macOS | `shasum -a 256 GroovePilot-6.0.2-universal.pkg` |
| Windows PowerShell | `Get-FileHash .\GroovePilot-6.0.2-win64.exe -Algorithm SHA256` |
| Linux | `sha256sum groove-pilot_6.0.2_amd64.deb` |

</details>

In Logic Pro choose **AU Instruments → Groove Pilot** on a software instrument track. In REAPER, load the VST3 instrument and enable **Sync** to follow the host. On Windows, select the app, VST3 or both during setup.

<a id="help"></a>

## Help and resources

- **Bank missing** — Keep Live.gpb, Tama.gpb, Sessions.gpb and bank.bin together. Reinstall the shared banks if needed. [Locations and build steps](GUIDE.md#build-from-source)
- **Doubled drums** — Stop Free playback when using exported MIDI. Check whether both the master and the separate outputs reach your mix.
- [Full illustrated guide](GUIDE.md) · [Source license](AGPL-3.0) · [Recording credits](sound/NOTICE.txt) · [Sample licenses](samples/CREDITS) · [Performance credits](catalogue/performances.csv)

**Drum samples provided by DrumGizmo.org**. Live MIDI adapts the [Groove MIDI Dataset](https://magenta.tensorflow.org/datasets/groove) by Google Magenta under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Review the kit credits before distributing a recording.
