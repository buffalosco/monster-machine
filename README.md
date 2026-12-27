# LOOM-8 CoralFlower + SP-404SX Edition (Spooky UI)

A custom fork of charlesvestal/fm1-loom for the M-VAVE FM-1, blending LOOM-8's sound engines with CoralFlower's chord/sequencer workflow, SP-404SX-inspired performance features, and a custom spooky Scooby-Doo-inspired UI.

What's New

**• CoralFlower Chord Mode & Toplock** (Outputs):
	• Toggle CORAL (off / on) per synth track on Play 2 (Knob 1) alongside Key (Knob 2), Scale (Knob 3, 27 scales), and Quantize (Knob 4: off, basic, full).
	
	• Tap any black key (or multi-key combination) to latch chord types with toplock LED feedback, and play the white keys to trigger scale-quantized chords.
	
**• CoralFlower-Style Sequencer Workflow:**
	• Adapts LOOM-8's sequencer flow to match CoralFlower's intuitive, chord-driven composition style.
	
**• SP-404SX-Inspired Performance & Sampling Features:**
	• Adds hands-on SP-404SX-style performance workflow and sample/effect features to the FM-1. **DJFX Looper** (GLO/FX I) and **Vinyl Sim** 5th page of FX menu
	
**• Spooky UI & Custom Sprites:**
	• Features custom on-screen pixel sprites and visual touches loosely inspired by classic Scooby-Doo mystery vibes.

Quick Start

1. Flash the .fwsc firmware file onto your FM-1.
2. Select any track hit Edit and scroll using the select knob to Outputs.
3. Turn Knob 1 (CORAL) to on, and set your Key, Scale, and Quantize mode.
4. Tap a black key to lock a chord type, then play or sequence with the white keys.


# LOOM-8 for the M-VAVE FM-1

LOOM-8 turns the M-VAVE FM-1 into a pocket groovebox: eight instrument tracks, each in its own colour, on
fourteen engines (nine synths: knit, rayon, jacquard, bellows, cane, voile, lace, tartan and acid, a TB-303; a sample player, a break slicer, a grain cloud, a drum kit, and MIDI out to drive another synth), 176 factory presets and 64 of your own; a sequencer of up to 256 steps with step tricks and parameter locks; players (arp,
strum, hold); weave, which crosses two patterns (bar by bar, step by step, or one's rhythm with the other's
notes); throws (momentary effects); a conductor track that moves the song through a progression; two
send-effect tracks (the reverb with lush, lush S and the PlayStation's reverbs among its modes), a mixer with EQ
and a compressor on the master, scenes and a song. MIDI over USB, Bluetooth and the TRS jack. Built on
[fm1-base](https://github.com/charlesvestal/fm1-base) and [felucca-bsp](https://github.com/hugelton/felucca-bsp),
from [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (Hügelton Instruments), with X0X's sequencer
discipline and Polly's menu paradigm.

- **Read the manual**: [docs/MANUAL.md](docs/MANUAL.md), with a ten-minute quick start, worked examples, and a cheat sheet of every page and setting
- **Try it in your browser** (no FM-1 needed): <https://charlesvestal.github.io/fm1-loom/emu/>
- **Install it** (Chrome or Edge, with the FM-1 plugged in): <https://charlesvestal.github.io/fm1-loom/install/>
- **LOOM-8 SD**, for samples from a card: <https://charlesvestal.github.io/fm1-loom/install/card/>. It needs a FAT32 card of 32 GB or less, in the m-card mod or as a USB drive.
- **Download the firmware file**: [releases](https://github.com/charlesvestal/fm1-loom/releases)

Installing is at your own risk, though it's hard to get stuck: the web installer can put M-VAVE's
firmware back, and an FM-1 that keeps crashing starts in a safe mode.

The design is in `docs/superpowers/specs/2026-10-15-xy1-design.md`.

Your projects and presets can be backed up to a computer and put back (the site's Backup page). Preset packs, and
Juno-106 or Prophet-5 banks of your own turned into knit sounds, go onto the FM-1 from the site's Presets page. Your
own samples and wavetables (Serum or Vital WAVs, for jacquard) load on the Samples page, or with
`tools/loom_samples.py` (see the manual).

## Building and testing

LOOM-8 is an app (`app/`) on fm1-base, a git submodule (`base/`): clone with `--recursive`. See `BUILDING.md`.
`tests/run_tests.sh` runs everything on the host, silently (the audio goes to WAV files). `LICENSING.md` says
where the code comes from. LOOM-8 is GPL-3.0-only as a whole (`COPYING`), for its acid engine and 909 models; most of its files are
MPL-2.0 (`LICENSE`), each on its own.

## Credits

The platform: fm1-base and felucca-bsp (MPL-2.0), from Felucca by Leo Kuroshita (Hügelton Instruments), with his
permission (felucca-bsp#4). cane and voile: Mutable Instruments Braids by Emilie Gillet (MIT). acid: X0X's 303, from Open303 by Robin Schmidt (MIT), with jc303's Devilfish ranges by midilab (GPL-3.0) and dm-Rat's RAT drive by Dave Mollen (GPL-3.0). The reverb's PlayStation modes: PSXVerb (MIT); lush and lush S after Jon Dattorro's plate (the same design as Mutable Instruments' Clouds and Rings reverbs); shimmer after Chordism. The gate: Open-XY's Trance Gate (MIT). The x drums: after MACHINEDRUM by Omodaka9375 (MIT); sophie: Sophie by Matt Estela (MIT); clang: digisophie (MIT). The factory breaks: free loops by u/FCTRYBEATS,
with their permission; the plate reverb and the 909 kick, snare and clap: 9W9 by athousanddetails, under MPL-2.0 with his permission; the 909 kit models: 9W9's circuits by athousanddetails (GPL-3.0); the acid engine's and the 909 sampler's speed-ups: Optimist (GPL-3.0); the 909 hat: ER-99's sample by Matthew Cieplak, through 9W9 (GPL-3.0, in the sound bank only); the 909 cymbals (hat, open hat, ride, crash): ER-99's samples by Matthew Cieplak, through 9W9, played by 9W9's sampler (GPL-3.0, in the resource region beside the firmware); the singing bowl (tulle's texture): hollandm on Freesound (CC0); the recorded instruments: Versilian Studios Chamber
Orchestra 2 Community Edition (CC0). The fonts: Barlow and Terminus (SIL OFL 1.1). The second core's lessons: Melodee (keremimo) and Jangada (zednaked).
Bluetooth MIDI and Bluetooth audio: Optimist's own stack by Henri David (MPL-2.0, in fm1-base), with Android's SBC
encoder (Apache-2.0) and micro-ecc by Kenneth MacKay (BSD-2-Clause); the radio's start-up tables and calibration
after JieLi's AC79 SDK (Apache-2.0).
LOOM-8 SD's USB drives: the USB host's mass-storage code in felucca-bsp follows MDJ by Midlife Crisis Management
(<https://mdj.mlcmgmt.workers.dev>, MPL-2.0).
The idea of a browser emulator: Groove OS.
The conductor's chord kept across a song's bar lines: a fix from [HeiaH-Shroom](https://github.com/HeiaH/HeiaH-Shroom), Lucien Kreiser's fork of LOOM-8.

LOOM-8's way of working owes a great deal to teenage engineering's OP-XY; LOOM-8 is not affiliated with
teenage engineering.
