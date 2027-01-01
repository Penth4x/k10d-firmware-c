# Pentax K10D NuCORE NDX-2240 AFE & Timing Generator Reference

Hardware notes, verified real-silicon characterization (Body #1 `38BA18BB`), safety hazards, and open experimental directions for the Pentax K10D's dual **NuCORE NDX-2240** CleanCapture AFE + Timing Generator (direct successor to the NDX-1260).

> **Sources in this repo:** `cpu/src/common/apex_mode_ctrl.c`, `cpu/src/common/capture_sequence_ctrl.c`, `cpu/src/imaging/ae_ev_offset_ctrl.c`, `custom/k10d_shooting.c`, `custom/k10d_lua_ui.c`.

---

## 1. Signal Chain & Dual-Field / Dual-Channel Architecture

The Sony **ICX493AQA** (10.2 MP interline CCD) reads out in **2 sequential fields × 2 parallel ADC channels** (4 PRIME CCD DMA planes, 1952 × 1312 × 12-bit packed = `0x3A9E00` B per plane):

| Field | Sensor Rows | Chip 0 (`ch0`) | Chip 1 (`ch1`) | PRIME DMA Offsets (`g_ccd_buf_raw`) |
| --- | --- | --- | --- | --- |
| Field 0 | Even (`0, 2, 4, ...`) | **R** | **Gr** | `+0x000000` (R), `+0x3A9E00` (Gr) |
| Field 1 | Odd (`1, 3, 5, ...`) | **Gb** | **B** | `+0xAFDA00` (Gb), `+0x753C00` (B) |

Because stock `capture_sequence_ctrl.c` rewrites the NuCORE SPI gain register `0x85d` **between Field 0 and Field 1**, each of the 4 Bayer channels (`R`, `Gr`, `Gb`, `B`) can be given an independent analog PGA gain in a single capture without pixel-rate SPI toggling.

---

## 2. Verified NuCORE NDX-2240 SPI Register Map (SPI Ch2)

Written via `apex_send_two_byte_pairs_over_ch2(afe, reg, ch0_val, ch1_val)` (AFE space `0x000..0x8ff`) and `apex_send_two_word_pair_over_ch2(afe, reg, val, 1)` (TG space `0x1000..0x1429`).

| Register | Subsystem | Meaning & Verified Behavior |
| --- | --- | --- |
| `0x0044` | AFE Coarse Pre-Gain | 3-tier analog pre-gain (`+0 / +6 / +12 dB`, stock tiers `0 / 1 / 2` mapped from min channel gain `<0x6001`, `<0xc001`, else `2`). **Unbuffered / immediate-switch:** per-chip switching works cleanly, but per-field switching requires waiting for Field 0 DMA to finish before writing. |
| `0x0045` | AFE CDS Phase | 4-bit CDS sample-and-hold phase delay (`0..15`). Shifts where the AFE samples the CCD reset/video waveform. |
| `0x0049`, `0x80`/`0x81` | **22-Bit ADC Self-Cal** | Broadcast `0x808=0x8000` + `0x049=0x100` triggers on-chip 22-bit pipelined ADC capacitor-ratio self-calibration (`apex_mode_ctrl.c:1174`): `0x808` reads `0x140f` (busy) for `~8–10 ms`, then raises bit 15 (`0x940f` done). `0x080`/`0x081` is the 9-stage 2-bit/stage calibration weight RAM (`0x00..0x26`, `1×/2×/3×` per stage, bit 6 ignored): pre-cal both chips hold default `0x002fe4c4` at `0x25/0x26`; post-cal each die produces stable individualized full-scale weights (`0x00250a91` Chip 0, `0x00257934` Chip 1, verified 5/5 on Body #1). |
| `0x0800` | AFE Control | Soft reset / clock control (`0x8000`, `0x7f`, `0x00`). |
| `0x0801` | **HAZARD** | Stock init writes `2` (`apex_mode_ctrl.c:2259`). **DO NOT WRITE `1` or `3`** — wedges Chip 1 (`Gr`/`Gb`) to dead zero until full battery/AC power-cycle! |
| `0x0802` | AFE Mode | Written `9`, `0xb`, or `0` during readout setup. |
| `0x0808..0x080b` | AFE Status/Clamp | Cleared (`0xffff`) before readout; read back via `apex_read_four_values_via_helper_10410730`. |
| `0x0840` | AFE Config | Mode/enable mask (`0x6100` / `0x3100` / `0x8100`, bit `0x10` flag). |
| `0x084b` | OB Clamp Loop | Stock writes `0x100` before each field. |
| `0x085d` | **Fine Analog PGA** | 12-bit fine analog PGA gain (`0..1535`, `0..+48.13 dB`, VSYNC-buffered!). Rewritten cleanly between Field 0 and Field 1 with **zero crosstalk** between `R/Gr` and `Gb/B`. |
| `0x0861..0x0864`, `0x0868..0x086b` | **Analog OB Offset DACs** | Coarse (`>> 5`) and fine (`(val & 0x1f) << 2`) optical-black clamp offset DACs (`apex_mode_ctrl.c:518-531`). Stock clamps OB near `~0.4 ADU`. |
| `0x1000..0x11ff` | TG Microcode Bank A | 363-word (`0x16b`) ROM table (`0x1059b76c`) uploaded at init (ends `0000 047a 0000`). |
| `0x1200..0x13ff` | TG Microcode Bank B | 399-word (`0x18f`, `0x1059b2b8`) or 289-word (`0x121`, `0x1059ba42`) ROM table selected by `field_0xc2` (both end `004c 0020 0000`). |
| `0x1400` | TG Enable | `0` = stop / load, `1` = run. |
| `0x1402..0x1409` | TG Timing Counters | Programmable H/V readout and timing parameters (`apex_store_six_values_and_notify` / `apex_store_and_notify_seven_values`). |
| `0x140d`, `0x140e` | TG Pulse Pattern | Written `0x4924` / `0x0924` (repeating 3-bit pattern) or `0`. |
| `0x1428` | TG Sequence Mode | Stock writes `0`, `2`, `3`, `4`, `0xb`. |

---

## 3. Real-Silicon Limits Verified on Body #1 (`38BA18BB`)

Tested via the built-in opt-in Lua lab hooks (`cam.afe_gains`, `cam.afe_dig_gains`, `cam.afe_spi_read/write/patch/log`, `cam.ccd_pack`, `cam.afe_info` — all disabled by default with zero stock impact):

- **Analog PGA ceiling:** Verified linear analog scaling all the way to **`ISO 102,400`** (`+60.13 dB` = `1024×`, `tier=2` + `0x85d=1535`).
- **Single-shot Dual-ISO HDR (`0x85d` split):** Verified up to **`+8.0 EV` (`249.3×`)** split between channels/fields with zero `R/Gr/B` crosstalk.
- **12-bit headroom & K10D ISO-invariance:** Practical Dual-ISO sweet spot is **`+3..+5 EV`**; above `+6 EV`, 12-bit headroom collapses (`99.4% -> 97.8% -> 88.8% -> 66.5%`). Because the K10D's CCD + NuCORE chain is already fairly ISO-invariant compared to Canon 5D2/5D3, single-shot Dual-ISO gains are modest rather than dramatic.
- **Bit depth (`0x4000c240..c540`):** PRIME CCD-IF packing controls remain exposed via `cam.ccd_pack(...)` for further probing (avoid `0x801`!).

---

## 4. Five Experimental ADC / AFE / TG Ideas to Explore Next

### 1. True Astro Bias Pedestal (`0x861..0x864`, `0x868..0x86b`, `0x84b`)
- **Problem:** Stock K10D clamps optical black down to `~0.4 ADU`, hard-clipping the negative half of the dark read-noise Gaussian to `0` and biasing faint deep-sky star stacks upward.
- **Idea:** Lift the analog black-level offset DACs to `+64` or `+128 ADU` pre-ADC so dark frames capture the full symmetric `±5σ` read-noise distribution, matching dedicated cooled astrophotography CCDs.
- **Effort:** ~5 minutes to prototype via `cam.afe_spi_patch(...)` (high value for PentH4X Astro).

### 2. Analog Charge-Domain CCD Binning & Fast TG Readout (`0x1428`, `0x1402..0x1409`, `0x1000..0x13ff`)
- **Physics:** The NuCORE NDX-2240 is both the AFE and the CCD Timing Generator. Stock only invokes a small subset of `0x1428` modes (`0, 2, 3, 4, 0xb`).
- **Idea:** Discover or write a TG V-skip / 2× or 4× vertical charge-binning microcode sequence (summing multiple rows into the CCD horizontal shift register *before* the sense node).
- **Payoff:** True noiseless analog binning (`2×–4×` signal for one read-noise hit) **and** `2×–4×` faster CCD readout — directly boosting **Electronic-Shutter Live View** from `~2.5 fps` to `~8–15 fps` as well as enabling high-fps low-res bursts.

### 3. Global Electronic Shutter Past `1/4000 s` & High-Speed Flash Sync (CCD VOD via TG)
- **Status:** Partially unlocked! We already proved reversible Mirror-Up + Curtain-1-Open + NuCORE electronic-shutter readout on Body #1 (`6e1006c4c`, full on-camera Electronic-Shutter Live View + 1:1 Focus Peaking + live `cmd 0xc7` thermistor safety).
- **Next step:** Drive short sub-millisecond VOD electronic shutter drain timing directly through the NuCORE TG while holding the mechanical shutter open -> `1/16,000 s+` true global shutter, silent zero-actuation bursts, and unrestricted high-speed flash sync (like the Nikon D70/D40 Sony interline CCD trick).

### 4. Per-Channel Pre-ADC White Balance (IR / H-alpha / Tungsten)
- **Idea:** Use independent `R / Gr / Gb / B` analog PGA gains (`0x85d`) to boost starved Bayer channels **before** the 12-bit ADC (e.g., `+3 EV` on `B` under tungsten, or rebalanced `R`/`B` behind an IR-pass or H-alpha filter).
- **Payoff:** All 4 channels utilize the full 12-bit ADC dynamic range instead of digitally multiplying a 7–8-bit channel in post.

### 5. Diagnostic & Mad-Scientist Registers (`0x45`, `0x49`, `0x80`/`0x81`)
- **CDS Sample-Phase Delay (`0x45`, 4-bit `0..15`):** Sweep per-body CDS sample timing to find the exact minimum read-noise sweet spot — or intentionally detune it for real analog-circuit ringing/glitch aesthetics.
- **On-Chip Measurement Bus (`0x49` + `0x80`/`0x81`, `apex_mode_ctrl.c:1174`):** Read out and decode the dual 32-bit internal measurements from both NuCORE chips (likely die temperature, internal reference, or clock/gain calibration).

---

## 5. Decoded NuCORE NDX-2240 TG Sequencer 16-Bit ISA (Initial Spec)

Disassembled from the three stock ROM tables uploaded over SPI Ch2 by `apex_write_pattern_values_to_object()` (`cpu/src/common/apex_mode_ctrl.c:2402`, exact FR30 ROM loop counts verified at `0x10412294 / 0x10412322 / 0x104123d6` = `0x121 / 0x18f / 0x16b`):
- **Bank A (`0x1000..0x116a`):** **363** × 16-bit words (`0x16b`) from ROM `0x1059b76c` (uploaded with `0x1429 = 0x1000`; standby loop `+0x029..+0x043`, capture setup `+0x044..+0x076`, active exposure/drain `+0x077..+0x12e`, pin-sequenced teardown `+0x12f..+0x16a`, closing with `0000 047a 0000` `JMP L_07a`).
- **Bank B (`0x1200..0x13ff`):** **399** words (`0x18f`) from ROM `0x1059b2b8` (`field_0xc2 == 0`) or **289** words (`0x121`) from ROM `0x1059ba42` (`field_0xc2 != 0`, Body #1) (uploaded with `0x1429 = 0`; dual-field vertical transfer & line loops + V1–V4 edge-setup subroutines, closing with `004c 0020 0000` `OUT r4c, A; RET; NOP`).
- **Toolchain & Custom Readout Microcode:** Bit-exact disassembler/assembler + static CCD safety verifier at `scripts/nucore_tg_asm.py` (`1,051/1,051` stock words round-trip verified), custom Bank B1 readout programs in `custom/tg/` (`bank_b1_stock.tg`, `bank_b1_single_field.tg`, `bank_b1_vbin2x.tg`, `bank_b1_vbin4x.tg`, `bank_b1_roi_center.tg`), and build-independent zero-flash PIC/KR30 uploader RAM kernel at `custom/kernels/nucore_tg_upload.c`.

The entire sequencer uses **~12 instruction families** with a 9-bit PC (`0x000..0x1ff` per 512-word bank), a 12-bit accumulator `A`, and exact **1-clock-per-instruction** timing (verified to the single cycle in `Bank B1` `L_0ce`: `155+58+18+323+303+20+2478 = 3,355` wait clocks + `26` instruction cycles = **`3,381` = `0xd35`** written to `OUT r4e, A`):

| Encoding | Mnemonic | Confidence | Semantics |
| --- | --- | --- | --- |
| `0x0000` | `NOP` | `inferred-strong` | 1-cycle no-op |
| `0x0008..0x000f` | `LD_EXT ext[0..7]` | `inferred-strong` | Load host SPI timing register `0x1402..0x1409` into `A` (immediately stored to `cfg[0..8]` via `03x3` at `A+0x002..0x010` and `A+0x04c..0x05a`) |
| `0x0010` | `HALT` | `inferred-strong` | Stop Bank B sequencer at end of Field 1 (`B0+0x09c`, `B1+0x09c`) |
| `0x0018` | `OP_0018` | `inferred-hypothesis` | End-of-teardown frame/event strobe (`A+0x161`, followed by `0000; 00ed; ...; JMP L_07a`) |
| `0x0020` | `RET` | `inferred-strong` | Return from `CALL` subroutine (terminates every Bank B0/B1 callee, including `B0+0x18d` & `B1+0x11f`) |
| `0x0040..0x005f` | `OUT reg, A` | `inferred-strong` | Write `A` to TG waveform timing reg (`0x40/41`, `0x42/43`, `0x50/51`, `0x52/53` = V1–V4 rise/fall edges; `0x4c`/`0x4e`/`0x5c`/`0x5f` = period/line/ctrl) |
| `0x0080..0x00ff` | `WAIT N` | `inferred-strong` | Short delay of `N = (w - 0x80)` cycles (`0..127`) |
| `0x0243`, `0x02a3`, `0x02b3` | `MOV rX, A` | `inferred-strong` | Load internal counter/port latch (`0x0243` = outer `DJNZ` loop counter `C0`; `0x02a3`/`0x02b3` = output port latches) |
| `0x0303..0x0383`, `0x03f3` | `MOV cfg[n], A` | `inferred-hypothesis` | Write TG setup/mode register (`0..8`, `15`) |
| `0x0400 \| a9` / `0x0600 \| a9` | `JMP` / `CALL` | `inferred-strong` | Unconditional 9-bit jump / subroutine call (`BankB0` vs `BankB1` shifts all `CALL` targets by `0x2d` / `0x49` / `0x42` matching exact subroutine offsets) |
| `0x09xx` (`09e4`) | `LD_C0 imm8` | `inferred-hypothesis` | Load outer loop counter `C0` with 8-bit immediate (`0xe4 = 228`) before `00ff 28xx` `DJNZ` (`B0+0xb4`, `B0+0xe1`, `B1+0xb4`) |
| `0x0axx` (`0a50`, `0a60`) | `GATE/EVT` | `inferred-hypothesis` | Sub-line event/gate strobe around `b800 02a3` (`A+0xf6`, `A+0xf9`) |
| `0x0bxx` (`0b00/01/09/ff`) | `CTL_B imm8` | `inferred-hypothesis` | Field/sync control (`0b00` = Field 0, `0b01` = Field 1, `0b09` = readout phase, `0bff` = clear/mask) |
| `0x0cxx` (`0c00..0c11`, `0c80..0c83`) | `CTL_C imm8` | `inferred-hypothesis` | Transfer phase select (`0c00..0c03`, `0c10..0c11`) and sequencer init/mode latch (`0c80/82/83`) |
| `0x0d2c`, `0x0f32`, `0x8e0c`, `0x9003` | `CTL_MISC` | `inferred-hypothesis` | Internal counter/mode/bank sync ops (`9003 8e0c` opens init/re-entry at `A+0x01a` and `A+0x044`) |
| `0x14xx` / `0x15xx` / `0x18xx` / `0x1cxx` | `PIN_OP` | `inferred-strong` (`18/1c`) / `inferred-hypothesis` (`14/15`) | I/O port ops (`18xx` = SET port with `A`; `1cxx` = CLR port with `A`; `14a3` = masked write/XOR on port `a3`; `1586` = port/mux config at `A+0x073`) |
| `0x19xx` | `PULSE mask` | `inferred-strong` | Strobe transfer/clock bitmask (`1901 -> 1902 -> 1904 -> 1908` = 4-phase CCD transfer strobes) |
| `0x2600 \| a9` | `WAIT_A` | `inferred-strong` | Self-loop (`a9 == pc`) decrementing `A` down to 0 (e.g. `b143 260c` = wait 323 ticks) |
| `0x2800 \| a9` | `DJNZ` | `inferred-strong` | Decrement `C0` (`0x0243` / `0x09xx`) and branch to `a9` (e.g. `b3de 0243 ... 28ff` = loop `990` lines) |
| `0x2a00 \| a9` (`2a/2b`) | `BR_SYNC a9` | `inferred-hypothesis` | Conditional branch skipping `c400 0bff` sync wait (`A+0x8c`, `A+0xc1`, `A+0x114`, `B0+0xb9`, `B0+0xe6`, `B1+0xb9`) |
| `0x2c00 \| a9` (`2c/2d`) | `BR_LINE a9` | `inferred-hypothesis` | Conditional branch inside active readout line loop (`A+0x99`, `A+0xd1`, `A+0x123`) — likely compares against `0x1402..0x1409` line thresholds |
| `0x2e00 \| a9` (`2edd`) | `BR_END a9` | `inferred-hypothesis` | Secondary field/line-end branch (`A+0xda`) |
| `0x4000..0x4dff` (`40ab`, `4444`, `44a7`, `4844`, `4d2b`, `4d2f`) | `BR_MODE a9` | `inferred-hypothesis` | External `0x1428` mode/trigger branches (`4444` exits standby loop `+0x29..+0x43` to `+0x44`; `4844` returns to `+0x44` on mode change; `4d2b`/`4d2f` dispatch teardown `+0x12b`/`+0x12f`) |
| `0xBxxx` | `LDI imm12` | `inferred-strong` | Load 12-bit immediate (`w & 0xfff`) into accumulator `A` (297 words, 29% of all 3 banks) |
| `0xc200` / `0xc400` | `WAIT_SYNC` | `inferred-hypothesis` | Stall until H/V sync or sequencer trigger event |

### Verified Pentax V1–V4 Waveform Subroutines (Bank B0)
- **`+0x136` / `+0x14b` (Fast Paired V-Flush):** `V1/V2 = 5..44` (or `5..46`), `V3/V4 = 83..122` (or `87..128`), `r0x5c = 0x80c`, period `r0x4c = 156` (or `164`). Safe 2.3×-faster vertical line flush/skip.
- **`+0x160` / `+0x177` (4-Phase Active Readout):** `V1 = 54..122`, `V2 = 20..88`, `V3 = 156..224`, `V4 = 190..258` (or `56..128`, `20..92`, `164..236`, `200..272`), `r0x5c = 0x80c`, `r0x5f = 2`, period `r0x4c = 352` (or `372`).

### QEMU-FRN Modeling Goals (for Ferro)
Modeling the NuCORE SPI Ch2 TG SRAM (`0x1000..0x13ff`), control/counters (`0x1400..0x1429`), and this ~12-opcode sequencer in `qemu-frn` will let us:
1. Run unmodified stock `BankA`/`BankB0`/`BankB1` microcode and verify exact line count / field timing against PRIME CCD-IF (`0x4000c240..c540`).
2. Assert CCD clock safety invariants (no stuck-high V1–V4 phases, no illegal overlap) before testing custom microcode on real Body #1 silicon.
3. Prototype custom TG patterns — **ROI center-crop** (fast V-flush top/bottom for 10+ fps 1:1 Live View), **2×/4× analog vertical charge binning**, and **single-field monochrome readout** — end-to-end in QEMU first.
