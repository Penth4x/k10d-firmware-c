# Software recovery after a failed flash (K10D 1.31, static)

Which paths in the firmware can rewrite flash, what each one needs, and what is left once
something goes wrong. Everything here was read from the decompile and this tree. **Nothing was
tested on a camera, and the raw-SD path was not run in the emulator.** Tags: **[static]** read
from code, **[inf]** inference. No firmware bytes are reproduced. Function names are the
current names in this tree; the address is the anchor.

See also `firmware-notes.md` → "Updater" for the file checks and the flasher sector order.

---

## TL;DR

1. **A normal MENU + power update cannot destroy the recovery loader.** Mode 0 never writes the
   boot block `0x100F0000–0x100FFFFF`, which is where the raw-SD recovery loader lives. [static]
2. **The raw-SD recovery loader is self-contained and needs no working application.** It reads
   the first 8 MB of the card **raw from sector 0**. It checks the model word and the markers,
   with **no checksum**, then runs its own flasher. [static]
3. **It is gated by two input lines that nothing in the application reads**
   (`0x50000107` bit 6 LOW, `0x50000106` bit 3 HIGH). Which hardware lines these are is
   **unknown**, and this is the main missing piece. [static] / [inf]
4. **It compares against the model word currently in flash** (`0x10000010`), not a constant.
   An update that dies while sector `0x10000000` is erased could leave nothing to match. [inf]
5. **`C:\KBCHG.BIN` overrides the model check on the factory (mode 1) path.** That is how a
   K10D-identity board is cross-flashed to Samsung GX10 firmware (and probably back). It also
   rewrites the boot block. [static]

---

## 1. Paths that write flash

| path | entered by | needs a booting app | version guard | writes boot block | control-CPU section |
|---|---|---|---|---|---|
| mode 0: `FWDC162B/C/D.BIN` | MENU + power, YES/NO prompt | yes | yes (main only) | **no** | B / C send it first |
| mode 1: `KB421.BIN` / `KB421B.BIN` / `KB421C.BIN` | `fwupdate_mode_flag_test` @`0x104685F4` = 0 (input not identified) | yes | **no** | **yes, last** | B / C send it first |
| boot-block raw SD | two strap inputs at reset | **no** | no | **yes, last** | **not loaded** |
| MODSET `DEBUG_MODE` etc. | `C:\MODSET.TXT` | yes | – | no (writes `0x10006000` / `0x107E0000`) | – |

- **The flasher that runs is always the one already in the camera** (copied from
  `0x10008154–0x10009705`, or from the boot block for raw SD). The file's own flasher only
  matters for the next update. [static]
- Every flasher **compares each sector before erasing** it. A re-flash of identical content
  writes nothing. [static]
- Mode 0 order: `0x10010000–0x100EFFFF` → `0x10100000–0x107FFFFF` (skips `0x107E0000`) →
  `0x10000000` → `0x10002000` → `0x10008000–0x1000FFFF`. [static]
  - A power cut leaves the boot block intact.
  - The worst windows are the header sector `0x10000000` (see §3) and the vector table
    sector `0x10002000`.

## 2. Boot-block raw-SD recovery loader

Code: `init_subsystem_and_enter_loop` @`0x100F0808`, `write_buffer_in_chunks_100f0a94`
@`0x100F0A94`, `check_sram_block_magic` @`0x100F08E0`, marker table `0x100F2024`. [static]

1. Reset → boot block only. `TBR = 0x10003C00`, no interrupts enabled, polled delays.
2. **Trigger:** `check_bit6_after_call` @`0x100F08A8` (10-unit delay, then port `0x50000107`
   bit 6 must be **0**) and `check_bit3_after_call` @`0x100F08C4` (20-unit delay, then port
   `0x50000106` bit 3 must be **1**). Both ports are set as inputs in `initialize_peripheral_register_block` @`0x100F00A6`. If either
   fails, it jumps normally to `0x10008000`.
3. **Stage 1:** read SD **sector 0, count 1** into `0x84000000`. Pass if:
   - word `+0x10` == flash word `0x10000010` (the installed model), and
   - marker at `+0x1F8` == `model*0x10001, 0xA55A5AA5`.
4. **Stage 2:** read sectors `0 … 0x3FFF` (8 MB, 256 sectors per call) into `0x84000000`. Pass
   if the model word and all three main markers match (`0x1F8`, `0xFFFF0`, `0x7FFFF8`).
   **No word-sum check.**
5. Set `0x5000010E` bit 0, copy the 1096-byte recovery flasher from the boot block to
   `0x80000000`, `CALL 0x80000002`. It writes the mode-1 sector list, with the boot block
   last.

On failure:
- **Stage 1 fails** (card read fails, or the model word / `0x1F8` marker does not match): the
  function returns and the camera **boots normally**. Trying the trigger with no card, or with
  the wrong card, is harmless. [static]
- **Stage 2 fails** (the 8 MB read fails, or a marker does not match): `__halt()`. Nothing has
  been written yet. [static]

**Power loss during recovery is the one unrecoverable case.** The flasher erases
`0x10010000–0x100EFFFF` in a loop that stops before the boot block, writes the header, vector and
`0x10008000` sectors, then rewrites the 64 KB boot block (`0x100F0000`, length `0x8000`) as its
**last** step. The mode-1 path ends the same way. If power is lost during that final step, the
recovery loader itself is gone, and no software path is left. Use a full battery or the AC
adapter. [static] / [inf]

**Card format that follows [inf]:** the main section (`FWDC162B.BIN` bytes
`0x000000–0x7FFFFF`) written raw from sector 0, e.g.
`head -c 8388608 FWDC162B.BIN | dd of=/dev/<card> bs=512`.
- There is no partition table or FAT: the image's bytes `0x1FE/0x1FF` are part of the marker,
  so a PC will report the card as unformatted afterwards.
- Unverified:
  - whether the boot-block SD driver takes sector or byte addresses;
  - whether it supports SDHC (plan on a ≤ 2 GB standard SD card);
  - whether the card needs any initialisation beyond what the driver does.

Not restored by this path: the `0xC0000` CPU section and the per-unit sectors
`0x10006000` / `0x107E0000` (they are not in the mode-1 list either).

## 3. Weak point: the reference model word

Stages 3 and 4 compare against `DAT_10000010`. That word sits in sector `0x10000000`, which
mode 0 erases and rewrites near the end. If power is lost between that erase and the program
step, the word reads `0xFFFFFFFF`, and no normal image passes stage 1 [inf].

A matching image would need model word `0xFFFFFFFF` and markers `0xFFFEFFFF, 0xA55A5AA5`
(the 32-bit product). That is **untested speculation**: verify it in the emulator before
building such an image.

## 4. Mode 1 and `KBCHG.BIN`: model override / cross-flash

- `render_display_layer_content` @`0x1046A036` loads the KB file. On success it calls
  `load_file_into_heap_buffer` @`0x10467CEC`. That function reads `C:\KBCHG.BIN`, parses it
  with `%ld` (`0x105A8070`), stores the value at ctx+`0x25C` and shows "KB%03d DETECT.". [static]
- `populate_update_status_fields` @`0x10467C78` sets ctx+`0x254` = ctx+`0x25C` if that is
  non-zero, else the camera's own model. `check_table_entry_match` @`0x1046861C` checks the
  file's model word and markers against **ctx+`0x254`**. [static]
- Only the mode-1 flows load it: `run_update_task_loop` @`0x10467E18` via
  `call_helper_with_zero_arg_1046a260`, `run_update_state_machine` @`0x10468070` via
  `call_helper_with_constant_two_1046a27c`, `run_sequential_state_machine_10467f2c` via
  `call_helper_with_flag_one_1046a298`. The `FWDC162*` flows never read it, and ctx+`0x25C`
  is zeroed in `populate_struct_with_obfuscated_bytes` @`0x10467B06`. [static]
- The camera's model is the model word of its installed firmware. Flashing another model's
  image changes the camera's identity, boot block included. [static] / [inf]

**Samsung GX10 service images** (a factory service package; no files are included here) [static]:
- They carry model `0x1AD` (= 429) in the header, in all markers and in the boot-block marker.
  Their sum-compensation words are `0xFFFFFFFF`, so the sum check is skipped.
- Their layout is identical to 1.31: boot block, recovery loader, flasher and update code have
  the same logic, with relocated RAM addresses and a different model constant. Their
  service-file names are `KB429.BIN` / `KB429B.BIN` / `KB429C.BIN`, and `KBCHG` is present.
- In that package, a GX10 image named `kb421b.bin` sits next to a `KBCHG.BIN` holding `429`.
  That is the conversion kit: a board that identifies as 421 accepts it on the mode-1 path and
  becomes a GX10.

What follows for recovery [inf]:
- **Mode 1 with the stock K10D image** (`FWDC162B.BIN` renamed `KB421B.BIN`, or its first
  `0x800000` bytes as `KB421.BIN`) should pass: model 421, markers, real sums, no version
  guard. This is the software equivalent of the service manual's "FW for replacing T100", and
  it can rewrite a damaged boot block **while the app still boots**. The selector input is
  still unknown.
- **The raw-SD loader accepts whichever model is in the flash header.** A body whose header
  holds 429 (converted, or a conversion that was interrupted after sector `0x10000000`)
  needs a 429 image, and a GX10 image's first 8 MB fits. Keeping a 421 and a 429 image covers
  both states.
- **Converting back** (GX10 → K10D with `KBCHG.BIN` = `421` and a K10D image named
  `KB429B.BIN`) is plausible, since the GX10 builds contain the same string, but their code was
  not traced.
- Without `KBCHG.BIN`, a wrong-model image is rejected by the marker check, which is harmless.

## 5. Decision tree [inf]

1. **The LCD or video-out shows anything** → the app runs. Try, in order:
   1. `FWDC162B.BIN` with MENU + power;
   2. `FWDC162D.BIN` (main only, skips the CPU window);
   3. mode 1 with `KB421B.BIN` / `KB421.BIN`, once the selector is known.
2. **Nothing at all** → raw-SD loader: strap inputs + raw card. If the K10D image is refused,
   the header may hold another model (see §3 / §4).
3. Neither works → SD flex/slot, then board level.

**Before anything goes wrong:**
- `MODSET.TXT` with only `[EEPROM_STORE]` makes a `KB421.EEP` backup. Static read: no write to
  the camera.
- Keep raw recovery cards ready.
- Never let a modified image touch the boot block, the flasher (`0x8154–0x9706`) or the update
  code. `scripts/fw_verify.py verify --ref` flags this.

## 6. Open, ordered by value

1. **Which hardware lines are `0x50000107.6` / `0x50000106.3`?** Cheapest next step: model
   both ports in `qemu-system-frn -M k10d` (not modelled today; its `0x106`/`0x126` registers
   belong to the `0x401C0000` SD-door block), attach a raw card image, and run stages 1–4 up
   to `CALL 0x80000002`. The service manual's undocumented "RESET SW" contact in the battery
   chamber is one hardware candidate (pure hypothesis).
2. Sector vs byte addressing and SDHC support in the boot-block SD driver.
3. The input behind `fwupdate_mode_flag_test` (`test_flag_clear(ctx+0x234)`, object from
   `populate_object_fields_from_globals`).
4. Can the boot block or the main ROM repair a broken `0xC0000` CPU section?
5. GX10 → K10D back-conversion in the GX10 updater.

**Naming [inf]:** "KB" + 3 digits is an internal model number (421 = K10D, 429 = GX10),
separate from the EXIF model ID in header word `0x14`. A plausible reading is *kaihatsu bangō*
(development number), so `KBCHG` = "KB change". Nothing in the firmware confirms it.
