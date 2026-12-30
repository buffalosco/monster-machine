# Custom Firmware Features (Release 1.1)

This fork builds on **fm1-loom** with custom DSP effects, harmonic chord generation, and UI enhancements tailored for the FM-1 hardware.

---

## 1. CoralFlower Scale & Chord Engine (`ARP` / `Players` -> `Coral`)
Real-time scale quantization and harmonic chord generation for melodic synth tracks (available on tracks 1–8 excluding drum kits, MIDI tracks, and slice tracks).

* **How to access:** Select a melodic synth track and press **`ARP` (`Players`)** repeatedly (or turn **`SELECT`**) until you reach the **`Coral`** page.
* **Controls (Knobs 1–4):**
  * **Knob 1 — `CORAL` (`on` / `off`):** Enables or bypasses the CoralFlower harmonic engine on the selected track.
  * **Knob 2 — `KEY` (`C` – `B`):** Sets the root tonic note for scale quantization and chord voicing.
  * **Knob 3 — `SCALE` (27 scales):** Selects the active scale (`major`, `minor`, `maj pent`, `min pent`, `dorian`, `mixolyd`, `lydian`, `phrygian`, `locrian`, `harm min`, `mel min`, `blues`, `maj blues`, `harm maj`, `phryg dom`, `lyd dom`, `altered`, `whole`, `dim wh`, `dim hw`, `hungar`, `dbl harm`, `hirajo`, `in sen`, `iwato`, `kumoi`, `chrom`).
  * **Knob 4 — `QUANTIZE` (`off` / `basic` / `full`):** Controls how incoming notes snap to the active key and scale.
* **Top-Row LEDs:** Lights up active chord degree buttons and hold state across the top keys while playing.

---

## 2. SP-404SX Vinyl Sim (`FX` -> `Vinyl`)
A gritty, master-bus vinyl emulator inspired by the Roland SP-404SX, applied across the melodic bus.

* **How to access:** Press **`FX`** and turn **`SELECT`** until you reach the **`Vinyl`** page.
* **Controls (Knobs 1–4):**
  * **Knob 1 — `VINYL` (`0` – `100`):** Master wet/dry blend, vintage bandpass narrowing (`75 Hz` high-pass to `4.5 kHz` roll-off), and asymmetric transistor saturation (`0` = fully bypassed).
  * **Knob 2 — `COMP` (`0` – `100`):** Fast-attack, pumping lo-fi compressor that squashes peaks and brings up room tone and surface crackle between hits.
  * **Knob 3 — `NOISE` (`0` – `100`):** Blends analog surface hiss with multi-sample decaying dust pops and vinyl crackle bursts.
  * **Knob 4 — `WOW` (`0` – `100`):** Simulates warped-record pitch drift using a dual-rate (`0.65 Hz` slow warp + `5.8 Hz` flutter) interpolated delay line.
* **Reset Shortcut:** Press **`HOME` + Knob** to reset any parameter back to its default (`VINYL: 0`, `COMP: 50`, `NOISE: 40`, `WOW: 25`).

---

## 3. DJFX Looper (`FX` / `Master FX` Catalog)
A performance stutter/looper effect appended to the shared effects catalog (`EF_DJFX`) with a dedicated 4-block ring buffer so it never starves standard track delays or reverbs.

---

## 4. Custom UI Sprites & Arrange Page Graphics
* **Page Group Header Icons:** Displays custom pixel-art icons (`Ghost`, `Witch`, `Devil`, `Mummy`, `Alien`, and `Van` when recording) in the top-right header bar based on the active button group.
* **Arrange (`Home`) Mummy Sprite:** Displays the Mummy sprite in the open center column between the track pattern lanes and the scene selector.

---

## Building & Testing from Source
```bash
# Run the full host unit & UI scenario test suite
./tests/run_tests.sh

# Build standard firmware package (app/build/monstermachine.fwsc)
./build.sh

# Build Release 1.1 firmware package (diagnostics stripped for maximum Flash/SRAM headroom)
./build.sh --release 1.1


## Release 1.2 Quality-of-Life & UI Upgrades
- **Upgraded Steps Blueprint & Playhead Cursor:** Taller `9 px` bar rows with `5 px` note heads, 4-beat quarter ticks, 4-bar auto-follow during playback, and a full-step high-contrast playhead cursor.
- **All-Button Tap-Through Page Cycling:** Repeated taps on `SEQ`, `EDIT`, `ENV`, `LFO`, `FX`, `ARP`, and `GLO` cycle forward through that button's pages (`HOME` toggles `Arrange` and `Song`).
- **Balanced Metronome Click Level:** Lowered default metronome click volume to `35%` for comfortable monitoring while recording.

### Coral Chord & Title Screen Upgrades (Included in Release 1.2)
- **Coral Chord Visual Display (`ARP -> Coral`):** Displays the live chord symbol (e.g., `Cmaj7`, `F#min9`, `G7/B`), individual voicing notes, and an 11-black-key latch strip.
- **Animated Monster Parade Boot Splash:** Extended startup splash screen featuring the Mystery Van driving across behind all five lined-up monsters (`Ghost`, `Witch`, `Devil`, `Mummy`, `Alien`).

## Release 1.2 Updates
- **SP-404SX Vinyl Sim (`FX → Vinyl`):** **KNOB 1 (`VINYL`)** is now a direct `off`/`on` toggle; **KNOB 2 (`COMP`)** controls pumping compression; **KNOB 3 (`NOISE`)** controls vinyl hiss/crackle; **KNOB 4 (`WOW`)** drives a 128-sample pitch-warble and flutter delay line (`0–100`).
- **DJFX Looper (`DJFX`):** **KNOB 1 (`LOOP`)** toggles freeze on/off with guaranteed buffer capture before locking; **KNOB 2 (`CHOP`)** sets chop length; **KNOB 3 (`SPEED`)** sweeps speed/direction around `+1.0x`; **KNOB 4 (`MIX`)** controls wet/dry balance.
- **Coral Chord (`ARP → Coral`):** Dedicated live chord symbol and note-voicing readout with **KNOB 1 (`CORAL`)** on/off toggle, 10 black-key chord form latches, `HOLD` on key 11, and scale quantization in **EDIT → Output**.
- **Spooky Monster UI:** Two-row floating boot splash parade, all 5 monsters on **HOME → Arrange**, **Witch** behind synth/envelope waveforms, **Mummy** on **Coral** and empty **Weave**, **Devil** on **FX** pages, **Alien** on **GLO** pages, and **Mystery Van** during recording.

## Release 1.2
- **Vinyl Sim:** `ON/OFF` toggle, warm `COMP`, subtle `NOISE`, 128-sample `WOW` warble.
- **DJFX Looper:** `LOOP` freeze toggle, `CHOP`, `SPEED`, `MIX`.
- **Coral Chord & Monster UI:** `ARP → Coral` live display, 5 monsters on `Arrange`, page watermarks.
