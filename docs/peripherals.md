# K10D peripheral map (I/O census)

Built from `FRN_IOCENSUS` over **51 stock-firmware scenarios** (emulator build
`qemu-frn 0c17ba46d5`): the 3 gate scenarios + Keel's Batch 1-4 and card-present
(c1) sets. Each scenario emits a TSV of every I/O address either CPU touches
(reads, writes, widths, first PCs); the merged set is in
`/home/memorai/k10d-emu/census/*.0c17ba46d5.stock.tsv`.

Purpose: know, for the real hardware, which device registers the firmware uses and
how well the emulator models each -- the flash-prep risk surface. A companion
check runs the **candidate** image through the same census (the 6th comparison
axis) so a register the candidate touches that stock never does (or vice-versa) is
caught even when every rendered screen matches.

## Coverage

Stock-ROM function coverage grew with the scenario suite:
36.90% (3-gate baseline) -> 41.81% (+B1) -> 42.87% (+B2) -> 47.75% (+B3) ->
**50.14%** (8,040 / 16,035, +B4 including the door+MODSET service/debug path).

## Main CPU

17,613 unique non-SRAM I/O addresses touched. By block:

| Block | Status | Model | Notes |
|---|---|---|---|
| `0x000`-`0xfff` on-chip I/O (120 addrs) | PARTIAL | FRN core | DICR `0x44`, ICU, ports; core-handled |
| `0x40000000` CCD/AFE readout + OB | MODELLED | k10d_capture (vec 36) | |
| `0x40020000` converter LUT | MODELLED | k10d_img_write8 | |
| `0x40030000` JPEG codec | MODELLED | k10d_capture (vec 38) | |
| `0x40040000` AFE/CCD DMA | MODELLED | k10d_capture | |
| `0x40060000` keyport | MODELLED | frn_key_ops | rear buttons `0x40060080` |
| `0x40080000` (4 addrs, write-only) | IDENTIFIED | background | `init_mmio_ctrl_regs` display-config init (pc `0x10439584`); never read back |
| `0x40090000` watch counter | MODELLED | frn_wc_ops | |
| `0x400d0000` CCD deinterlace | MODELLED | k10d_capture (vec 42) | |
| `0x400e0000` RAW PEF/DNG codec | MODELLED | k10d_capture (vec 44) | |
| `0x400f0000` filter/scale + develop | MODELLED | k10d_capture | |
| `0x40100000`-`0x401bffff` B2Y develop LUT/work (~16k addrs) | RAM-LUT | capture SDRAM | develop LUT / work buffers, not registers |
| `0x40120000` B2Y | MODELLED | k10d_capture (vec 34) | |
| `0x401c0000` SD card door/detect (4) | STUBBED | frn_sdcard_ops | status `0x106/0x126`; `FRN_SDDOOR` overrides. Door-open is one of the service-menu gate conditions (see below) |
| `0x50000000` GPIO / strap (41) | MODELLED | frn_strap_ops / blk50 | recovery straps `0x106/0x107`, handshake `0x50000106` |
| `0x5c000000` serial (49) | MODELLED | op_helper | CPUCOM `0x5c004040/43`, ch2 `0x5c004020`, SR SPI `0x5c004000` |
| `0x66000000` (1) | STUBBED | blk66 | |
| `0x67000000` SDHCI (23) | MODELLED | frn_p67_ops | |
| `0x68000000` (21) | STUBBED | blk68 | |
| `0x6a000000` work SRAM (~4.3k) | RAM-LUT | -- | SRAM, mislabeled I/O by the census |
| `0x6b000000` imaging IRQ (6) | MODELLED | sram6b | |

No main-CPU block is an un-identified device.

## Companion CPU

191 unique on-chip I/O addresses, all modelled in `k10d_companion.c`.

**Baseline** (reached in `first_boot` and all runs): ports 0-F (Port0 = ASIC /
beeper / EEPROM bus, Port1 = power / card-slot, Port2/5 = AF, PortA = SPI,
PortD = main-CPU reset), reload timers ch0-3, serial ch0 = top-LCD (`0x60`-`0x63`),
serial ch2 (`0x70`-`0x73`), serial ch3 = peripheral link / beeper (`0xc0`-`0xc3`),
DDR/PFR, ICR, clock/watch timer (`0x48c`), external interrupts (`0x501`-`0x503`).

**Reached only outside `first_boot`** (21 addrs -- exercise these before flashing):
- `0x0081` ADC unit 0 -- 5 scenarios (power-off, AE-shoot, flash/WB presets, SR+flash)
- `0x009c`-`0x00ab` update / flash registers (16 addrs) -- `user_update` only
- `0x00d4` 16-bit FRT0/OC -- 23 scenarios (raw/drive/bracketing/modes/self-timer/play)
- `0x0142`/`0x0144`/`0x0147` PPG ch0-5 -- 7 scenarios (menus, levers, SR/flash)

## Stock vs candidate (6th axis)

Non-SRAM I/O touched-address parity is **100% identical (+0 / -0, rw=0)** across
every verified run, except two triaged-benign diffs:
- `b3_modset_debug_mode`: +1 `main:0x60` (one extra CPUCOM `Cmd:01` retry)
- `b3b_fn_flash_wb_presets`: -12 NULL reads the candidate correctly avoids
  (`decode_rle_image_rows` guard)

## Service / debug path (flash-prep)

The hidden service menu (`MODSET.TXT` token engine: `DEBUG_MODE`, `SCRIPT_EN_MODE`,
`EEPROM_STORE`, `CPU_ROM_STORE`, `DSP_ROM_STORE`, `SWITCH_TEST`, `WRITE_CF_VNDR`, ...)
is gated by `modset_dumper_menu_gate` (`0x1042fd5e`) as a 3-way OR:
`SCRIPT_EN_MODE` flag (`0x8001e2f0`) OR card-door-open (status item `0x0c`)
OR `DEBUG_MODE` flag (`0x8001e2fc`). Reachable on stock 1.31 by:
- boot with the SD card door open + `MODSET.TXT` on the card (no jig), or
- a power-on button combo (hold OK+DISP, release, then Fn,Fn,INFO,MENU), or
- USB vendor SCSI command `0x23`/`0x06` (the pktriggercord host service protocol).

`[CPU_ROM_STORE]` writes `KB421CPU.BIN` (companion firmware) to the card;
`[SWITCH_TEST]` opens the factory switch-test diagnostic. These give field-usable,
no-jig access to the service functions the eventual reflash needs.

## Bug classes this census + service testing flushed out

Nine hardware-I/O / runtime recompile-bug classes were fixed on `master`
(`0538209c`..`7d801359`), each with a gated checker -- including on-chip-I/O and
SDHC volatile widths, imaging-IRQ volatile loops, truncated `_cfg_*` structs, a
stale-reassigned local that corrupted RAW->JPEG, and the dropped stack-array init in
`match_service_token` that the door+MODSET debug-menu test exposed.
