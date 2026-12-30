# Monster Machine (Release 1.2)

Custom FM-1 groovebox firmware with CoralFlower chords, SP-404SX Vinyl Sim, DJFX Looper, and Spooky UI sprites. See [CUSTOM_FEATURES.md](CUSTOM_FEATURES.md) for full controls and quick-start steps.

---

> **Custom Fork Notice (Release 1.2):** See [CUSTOM_FEATURES.md](CUSTOM_FEATURES.md) for documentation on **CoralFlower Chords**, **SP-404SX Vinyl Sim**, **DJFX Looper**, and **Custom UI Sprites**.

# Monster Machine for the M-VAVE FM-1

Monster Machine is standalone groovebox firmware for the M-VAVE FM-1: eight instrument tracks, each in its own colour, on
fourteen engines (nine synths: knit, rayon, jacquard, bellows, cane, voile, lace, tartan and acid, a TB-303; a sample player, a break slicer, a grain cloud, a drum kit, and MIDI out to drive another synth), 176 factory presets and 64 of your own; a sequencer of up to 256 steps with step tricks and parameter locks; players (arp,
strum, hold); weave, which crosses two patterns (bar by bar, step by step, or one's rhythm with the other's
notes); throws (momentary effects); a conductor track that moves the song through a progression; two
send-effect tracks (the reverb with lush, lush S and the PlayStation's reverbs among its modes), a mixer with EQ
and a compressor on the master, scenes and a song. MIDI over USB, Bluetooth and the TRS jack. Built on
[fm1-base](https://github.com/charlesvestal/fm1-base) and [felucca-bsp](https://github.com/hugelton/felucca-bsp),
from [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (Hügelton Instruments), with X0X's sequencer
discipline and Polly's menu paradigm.

- **Read the manual**: [docs/MANUAL.md](docs/MANUAL.md), with a ten-minute quick start, worked examples, and a cheat sheet of every page and setting
- **Download & Install**: Download the latest `.fwsc` firmware from [GitHub Releases](https://github.com) and flash it over USB using **mflasher**, the M-VAVE updater, or `base/tools/`.
- **Download the firmware file**: [releases](https://github.com/charlesvestal/fm1-loom/releases)

Installing is at your own risk, though it's hard to get stuck: the web installer can put M-VAVE's
firmware back, and an FM-1 that keeps crashing starts in a safe mode.

## Using Monster Machine

### Controls and navigation

The keyboard has 16 white keys in the bottom row and 11 black keys in the top row. Turn **ALGORITHM** to choose a track.
Press a page button, then turn **SELECT** to move through that button's pages. A button usually reopens its last-used
page; press it again to cycle forward through its pages (`HOME` toggles `Arrange` and `Song`). **KNOB 1–4** change the four values shown along the bottom of the
screen. **PRESETS** changes the current page's item, such as a sound or effect.

Press **SEL** for the current page's list. Turn **SELECT** to choose a row and **ALGORITHM** to change its value.
Press **SEL** to apply an action or enter a submenu; press **HOME** to go back. A question asks for **SEL** to confirm
or **HOME** to cancel. Hold **HOME** while turning a knob to restore its default. Hold **HOME** and press **REC** to
undo the last edit; hold **HOME** and press **PLAY** to redo it.

| Button | Pages and purpose |
| --- | --- |
| **HOME** | **Arrange** chooses scenes and sets tempo/groove; **Song** orders scenes into a song. |
| **SEQ** | **Steps** edits notes and hits; **Feel** changes groove and step movement; **Euclid** generates rhythms. |
| **EDIT** | Sound engine, note-playing behavior, and output. Pages vary by engine; kits and the conductor have specialized pages. |
| **ENV** | Amp, filter, filter-envelope, and modulation-envelope controls; kits and acid have specialized pages. |
| **LFO** | Track LFO controls and, where available, a second LFO page. |
| **FX** | Track Insert 1/2, Sends, performance Throws, and the global Vinyl page. |
| **ARP** | Players such as arp, strum, and hold; **Weave** combines patterns. |
| **GLO** | **Mix**, shared **FX I/II**, **Master EQ**, **Master FX**, **Master Filter**, **Master Out**, and global pages. |

### Sequencer: write, edit, and clear

On **Steps**, hold **SEQ** and play a note or chord. Release **SEQ**, then press white keys to place it on steps. Press
a step again to clear its notes. On a drum track, choose a sound with a black key, then use white keys to place or
remove that sound on steps. Tap **SEQ** to play live without changing the pattern.

#### Select, edit, and move notes

Hold a white step key to select that step. To edit several steps together, keep holding the first step, press the
other step keys, then turn a knob. With a step held, the knobs edit:

| Knob | Step value |
| --- | --- |
| **KNOB 1** | Velocity |
| **KNOB 2** | Note length |
| **KNOB 3** | Chance |
| **KNOB 4** | Pitch; a chord moves together |

While holding a step, turn **SELECT** to nudge it earlier or later by up to half a step. Press **OCT− / OCT+** to move
the selected step left or right on the grid. For chord notes, press **SEL** while holding the step to see its notes;
choose **REMOVE** to delete one tone. The same list has step copy/paste actions. To replace the chord, tap **SEQ**,
play the new notes, then tap **SEQ** again.

- **Clear one or more steps:** hold their white keys, press **SEL**, and choose **CLEAR STEP**. This removes their notes
  and locks. Choose **CLEAR STEP LOCKS** to remove only the locks.
- **Clear a whole pattern:** on **Steps**, press **SEL** and choose **CLEAR** in the Pattern section. Turn **ALGORITHM**
  to choose **Notes**, **Locks**, or **Notes and Locks**, then press **SEL**. This empties the selected pattern but
  keeps its numbered slot.
- **Silence a track without erasing its pattern:** turn **KNOB 1 (PATTERN)** to **–**.
- **Clear or delete a bar:** use **OCT− / OCT+** to choose the bar, press **SEL**, then choose **CLEAR BAR** to empty it
  or **DEL BAR** to remove it.

To record notes in real time, tap **REC** on Steps, then play. Press **OCT+** to tie a held note into another step;
press **OCT− / OCT+** without a key held to move the recording cursor. Hold **REC** while moving the cursor to clear a
step. Tap **REC** again to finish. Hold **SEL** and press **PLAY** to stop all currently sounding notes.

### Coral Chord & Monster UI

On melodic tracks (`T2–T8`), press **ARP** to cycle to the live **Coral** chord display (**ARP → Coral**), where **KNOB 1 (`CORAL`)** toggles chord generation `off` or `on` and the screen displays the active chord symbol and voicing notes in real time. On **EDIT → Output**, **KNOB 2 (`KEY`)** sets the tonic, **KNOB 3 (`SCALE`)** selects a scale, and **KNOB 4 (`QUANTIZE`)** chooses `Off`, `Basic`, or `Full`. The top-row black keys (`1–10`) select and latch chord forms, the rightmost black key (`11`) toggles `HOLD`, and the bottom white keys play roots.

**Monster UI & Navigation (Release 1.2):** Features a two-row floating boot splash parade, all five monsters (`Ghost`, `Mummy`, `Witch`, `Devil`, `Alien`) on **HOME → Arrange**, themed page watermarks (`Witch` behind synth/envelope waveforms, `Mummy` on `Coral` and inactive `Weave`, `Devil` on `FX` pages, `Alien` on `GLO` pages, and the **Mystery Van** when recording), taller `9 px` step cells, and tap-through page cycling across all section buttons.

### Effects

Track audio runs through **Insert 1 → Insert 2**. Track sends feed the two shared effects, **FX I** and **FX II**;
**Master FX** processes the overall mix. Choose an effect with **PRESETS**, shape it with **KNOB 1–3**, and set its
output **MIX** with **KNOB 4**. Press **SEL** for extra controls. Effects that need memory may show **no memory** and
be unavailable until another effect is turned off or reduced.

| Effect | What it does |
| --- | --- |
| Drive, Rat, Fold, Crush, Ring | Saturation, distortion, wave folding, lo-fi bit/sample-rate reduction, and ring modulation. |
| Tilt, Tape, Sampler, Lofi | Tone shaping, tape-like warmth/wobble, sampler character, and worn lo-fi sound. |
| Tremolo, Gate, Phaser, Univibe | Volume/pan motion, rhythmic chopping, sweeping notches, and a slow swirl. |
| Chorus, Juno, Autowah | Thickening, classic chorus, and playing-responsive filtering. |
| Delay, Rumble, Reverb | Timed echoes, kick-responsive bass resonance, and space. |
| DJFX | SP-404SX-style stereo loop/chop effect: **KNOB 1 (`LOOP`)** toggles loop freeze on/off, **KNOB 2 (`CHOP`)** sets slice length, **KNOB 3 (`SPEED`)** sweeps playback speed/direction (centered at `+1.0x`), and **KNOB 4 (`MIX`)** sets wet/dry mix. |

**Vinyl Sim** is a separate global SP-404SX processor, not an item in the effect list. On **FX → Vinyl**, **KNOB 1 (`VINYL`)** toggles `off`/`on`, **KNOB 2 (`COMP`)** sets warm grungy compression (`0–100`), **KNOB 3 (`NOISE`)** sets subtle vinyl hiss and dust (`0–100`), and **KNOB 4 (`WOW`)** sets deep pitch warble and flutter (`0–100`).

The design is in `docs/superpowers/specs/2026-10-15-xy1-design.md`.

Your projects and presets can be backed up to a computer and put back (the site's Backup page). Preset packs, and
Juno-106 or Prophet-5 banks of your own turned into knit sounds, go onto the FM-1 from the site's Presets page. Your
own samples and wavetables (Serum or Vital WAVs, for jacquard) load on the Samples page, or with
`tools/loom_samples.py` (see the manual).

## Building and testing

Monster Machine is an app (`app/`) on fm1-base, a git submodule (`base/`): clone with `--recursive`. See `BUILDING.md`.
`tests/run_tests.sh` runs everything on the host, silently (the audio goes to WAV files). `LICENSING.md` says
where the code comes from. Monster Machine is GPL-3.0-only as a whole (`COPYING`), for its acid engine and 909 models; most of its files are
MPL-2.0 (`LICENSE`), each on its own.

## Credits

### Fork Attribution
- **LOOM-8 (`charlesvestal/fm1-loom`)**: Built directly on Charles Vestal's LOOM-8 groovebox firmware, sound engines, sequencer, and UI framework.
- **CoralFlower**: Chord voicings, scale quantization, and top-row black-key latch workflow adapted from CoralFlower.

The platform: fm1-base and felucca-bsp (MPL-2.0), from Felucca by Leo Kuroshita (Hügelton Instruments), with his
permission (felucca-bsp#4). cane and voile: Mutable Instruments Braids by Emilie Gillet (MIT). acid: X0X's 303, from Open303 by Robin Schmidt (MIT), with jc303's Devilfish ranges by midilab (GPL-3.0) and dm-Rat's RAT drive by Dave Mollen (GPL-3.0). The reverb's PlayStation modes: PSXVerb (MIT); lush and lush S after Jon Dattorro's plate (the same design as Mutable Instruments' Clouds and Rings reverbs); shimmer after Chordism. The gate: Open-XY's Trance Gate (MIT). The x drums: after MACHINEDRUM by Omodaka9375 (MIT); sophie: Sophie by Matt Estela (MIT); clang: digisophie (MIT). The factory breaks: free loops by u/FCTRYBEATS,
with their permission; the plate reverb and the 909 kick, snare and clap: 9W9 by athousanddetails, under MPL-2.0 with his permission; the 909 kit models: 9W9's circuits by athousanddetails (GPL-3.0); the acid engine's and the 909 sampler's speed-ups: Optimist (GPL-3.0); the 909 hat: ER-99's sample by Matthew Cieplak, through 9W9 (GPL-3.0, in the sound bank only); the 909 cymbals (hat, open hat, ride, crash): ER-99's samples by Matthew Cieplak, through 9W9, played by 9W9's sampler (GPL-3.0, in the resource region beside the firmware); the singing bowl (tulle's texture): hollandm on Freesound (CC0); the recorded instruments: Versilian Studios Chamber
Orchestra 2 Community Edition (CC0). The fonts: Barlow and Terminus (SIL OFL 1.1). The second core's lessons: Melodee (keremimo) and Jangada (zednaked).
Bluetooth MIDI and Bluetooth audio: Optimist's own stack by Henri David (MPL-2.0, in fm1-base), with Android's SBC
encoder (Apache-2.0) and micro-ecc by Kenneth MacKay (BSD-2-Clause); the radio's start-up tables and calibration
after JieLi's AC79 SDK (Apache-2.0).
Monster Machine SD's USB drives: the USB host's mass-storage code in felucca-bsp follows MDJ by Midlife Crisis Management
(<https://mdj.mlcmgmt.workers.dev>, MPL-2.0).
The idea of a browser emulator: Groove OS.
The conductor's chord kept across a song's bar lines: a fix from [HeiaH-Shroom](https://github.com/HeiaH/HeiaH-Shroom), Lucien Kreiser's fork of LOOM-8.

Monster Machine's way of working owes a great deal to teenage engineering's OP-XY; Monster Machine is not affiliated with
teenage engineering.
