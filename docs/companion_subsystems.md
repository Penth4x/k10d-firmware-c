# Companion MCU (`companion/src/`) Hardware-Grounded Subsystem Map & Cleanup Plan

This document maps all **1,989 functions** (plus `companion_code_tables.c` and `companion_vectors.c`) of the Pentax K10D body-control companion MCU (`MB91F362` / `MB91F610A`, Fujitsu FR60 core) in `companion/src/`, establishes hard parity rules enforced by `scripts/check_companion_gate.py`, and defines the disjoint Keel + Sable cleanup slices toward zero original stock code in the firmware.

---

## 1. Companion MCU Hardware Architecture (Verified Ground Truth)

All register addresses, vectors, and board pin assignments below are verified from `companion/src/000_recovered/companion_*.c`, `companion/include/lens_eeprom.h`, and `qemu-frn/hw/frn/k10d_companion.c`.

### Memory Map
| Address Range | Size | Purpose |
|---|---|---|
| `0x00000000..0x00000FFF` | 4 KiB | On-chip I/O registers (ports, UART0–3, timers, FRT/OCU/ICU, ADC0–1, PPG0–5, INTC, watch/clock) |
| `0x00007000..0x00007FFF` | 4 KiB | Internal flash control registers (e.g. `0x7004` flash control enable in `companion_main`) |
| `0x0003C000..0x0003FFFF` | 16 KiB | Internal SRAM (`SP = 0x0003FFFC`; RAM flasher executes at `0x0003EC00..0x0003F305`, flasher sector table at `0x0003F308`) |
| `0x000C0000..0x000FFFFF` | 256 KiB | Internal flash (`FWDC162B.BIN` file offset `0x800000..0x83FFFF`; `TBR = 0x000FFC00`, reset vector `0x000FFFFC`) |

### On-Chip Peripherals & Board Connections
| Peripheral | MMIO Base | Interrupt Vector(s) | K10D Board Wiring |
|---|---|---|---|
| Ports 0–F / DDR | `0x000..0x00F` / `0x400..0x40F` | ExtInt `0x040..0x047` (vec 37) | **P0**: 4-bit switch-matrix/power ASIC bus (`P0.0..3` data, `P0.4` hi/lo nib, `P0.5` reg latch, `P0.6` wr strobe) + 93C86 CLK/DI/DO (`P0.2/1/0`) + Lens SPI CS (`P0.3`); **P1**: power switch (`P1.2` active-low), SD card-slot switch (`P1.5` active-low); **P2**: 93C86 CS (`P2.2`), SAFOX AF CS (`P2.3`); **P5**: main CPU req/pwr/busy (`P5.0..2`), mirror/shutter motor H-bridge (`P5.3..4`), SAFOX AF ready (`P5.7` active-low) |
| Reload Timers 0–2 | `0x048`, `0x050`, `0x058` | vec 24 (unused), **vec 25** (ch1), **vec 42** (ch2) | ch1 (`0x050`, TMCSR `0x056`): periodic 2000-tick service timer; ch2 (`0x058`, TMCSR `0x05E`): shutter/mirror timing |
| Reload Timer 3 | `0x0C8..0x0CF` | **vec 48** | TMCSR `0x0CE`: secondary 2000-tick service timer + RAM flasher timing (`0x0F8238..0x0F8266`) |
| **UART0** | `0x060..0x067` | vec 27/30 (polled) | **Top LCD** (`lcd_xfer`) + **K-mount Lens SPI EEPROM** (`25C040`/`25C160`, CS = `P0.3`, see `companion/include/lens_eeprom.h`) |
| **UART1** | `0x068..0x06F` | vec 28/31 (polled) | **SAFOX AF module** (`brd_af_xfer`, CS = `P2.3`, ready = `P5.7`, integration trigger via ASIC reg `0x0E`) |
| **UART2** | `0x070..0x077` | vec 29/32 (unused) | Unused / auxiliary (only 2 functions at `0x0D0690` / `0x0D0AFA`) |
| **UART3** | `0x0C0..0x0C7` | vec 44, **vec 45** | **Main-CPU CPUCOM serial link** (`lk_xfer`; paired with main CPU CSIO/CPUCOM) |
| ADC0 / ADC1 | `0x078..0x083` / `0x084..0x08B` | polled | 10-bit ADC (battery voltage, metering, temperature, lens/body analog inputs) |
| FRT0 + OCU + ICU | `0x0D0..0x0FF` | **vec 59** (ICU0 `0xEF b6`), **vec 60** (ICU1 `0xEF b7`), **vec 62** (OCU1 `0xE8/0xED`) | 16-bit free-running timer (`TCDT 0xD8`, `OCCP0 0xEA = 0x7D00`), metering & shutter/mirror event scheduler |
| PPG0–5 | `0x120..0x14F` | **vec 54** (ch4 `0x147`) | PWM / timing generators; ch4 (`0x140`) decrements countdown `0x3C050`; ch5 (`0x148`) = CPUCOM link timeout timer |
| Watch Timer / Clock | `0x480..0x4AF` (`WPCR 0x48C`) | **vec 49** | 32.768 kHz subclock; `31.25 ms` interval (`WS=00`) drives switch-matrix scan; vec 49 restarts `companion_main` via `_companion_main_resume` when `0x3C022.b0` set |
| External Chips (bit-banged) | Port 0 / Port 2 | — | **93C86 EEPROM** (1024×16 Microwire, CS `P2.2`, words `0x3E0..0x3E2` = mirror/shutter brake timings loaded at `0x0E9E8A`); **Switch-matrix / Power ASIC** (16×8-bit regs: reg 1 = button rows 0–2 selected by reg 5 bits 6–4, reg 3 = power-OK/AC + cam mirror/charge contacts, reg 7 bit 0 = beeper, reg `0x0E` = AF integration) |

### All 10 Live Interrupt Vectors (`companion_vectors.c`, `TBR = 0x000FFC00`)
| Vec | Stock VA | Current Symbol | Hardware Source & Role |
|---:|---|---|---|
| 0 | `0x0C0080` | `companion_reset` | Reset entry (`crt0.s`: clears `0x3C000..0x3FFFF`, calls `companion_main`) |
| 25 | `0x0ED8FC` | `companion_interrupt_25` | Reload Timer 1 (`0x50`/`0x56`) — periodic tick / motor & status flags |
| 37 | `0x0D58B2` | `companion_interrupt_37` | External interrupt (`P5.0` main-CPU request) — CPUCOM wakeup/dispatch |
| 42 | `0x0CC0DE` | `companion_interrupt_42` | Reload Timer 2 (`0x58`/`0x5E`) — shutter/mirror edge/limit check |
| 45 | `0x0E767A` | `companion_interrupt_45` | UART3 TX (`0xC0..0xC7`) — main-CPU link / timer state |
| 48 | `0x0ECCBE` | `companion_interrupt_48` | Reload Timer 3 (`0xC8`/`0xCE`) — periodic 2000-tick service timer |
| 49 | `0x0CC260` | `companion_interrupt_49` | Watch Timer (`0x48C`) — soft-restart main loop via `_companion_main_resume` when `0x3C022.b0` set |
| 54 | `0x0E3A2C` | `companion_interrupt_54` | PPG ch4 (`0x147`) — countdown `0x3C050` completion notify |
| 59 | `0x0CBFE4` | `companion_interrupt_59` | ICU0 (`0xEF b6`, `0xE6`) — shutter/mirror input-capture edge 0 |
| 60 | `0x0CC05E` | `companion_interrupt_60` | ICU1 (`0xEF b7`, `0xE4`) — shutter/mirror input-capture edge 1 |
| 62 | `0x0CC1B6` | `companion_interrupt_62` | FRT0 OCU1 (`0xE8`/`0xED`) — metering & shutter scheduler |

### All 13 Code-Pointer Dispatch Tables (`companion_code_tables.c`, 794 Total Slots)
| Stock VA | Symbol | Slots | Handler VA Range | Role |
|---|---|---:|---|---|
| `0x0F9BA4` | `TBL_000f9ba4` | 23 | `0x0C4620..0x0C4820` | Exposure / metering state-machine dispatch (`0x3C184..`) |
| `0x0FA130` | `TBL_000fa130` | 2 | `0x0C75E2..0x0C75FA` | Mode flag dispatch (`0x3C4DD`) |
| `0x0FA200` | `TBL_000fa200` | 62 | `0x0C9D46..0x0CA50C` | CPUCOM sub-command table A (called from `TBL_000fb90c` `0x0C9CA6`) |
| `0x0FA2F8` | `TBL_000fa2f8` | 22 | `0x0C96D8..0x0CA588` | CPUCOM sub-command table B (called from `TBL_000fb90c` `0x0C9D28`) |
| `0x0FAEBC` | `TBL_000faebc` | 17 | `0x0CE620..0x0CEE06` | Shutter / release state-machine dispatch (`0x3CE40`) |
| `0x0FB50C` | `TBL_000fb50c` | 256 | `0x0C95E6..0x0F1556` | **CPUCOM primary status/request TX builders** (indexed by `0x3C320`, ASCII `'@'..'Z'`, `0xC0..0xCF`, `0xD0..0xD6`) |
| `0x0FB90C` | `TBL_000fb90c` | 256 | `0x0C96D8..0x0F186C` | **CPUCOM secondary RX/control dispatch** (indexed by `0x3C31A`, RX buffer `0x3C284`) |
| `0x0FBD0C` | `TBL_000fbd0c` | 80 | `0x0D6642..0x0D6B32` | **CPUCOM body/shutter/mode commands `0x70..0xBF`** (incl. `0x70` power-off, `0x7F` dust removal) |
| `0x0FBE4C` | `TBL_000fbe4c` | 32 | `0x0D693A..0x0D6BE8` | **CPUCOM body/shutter/mode commands `0xC0..0xDF`** |
| `0x0FC580` | `TBL_000fc580` | 16 | `0x0D589C..0x0E258E` | Lens / UART0 state dispatch (`0x3C219 & 0xF`) |
| `0x0FC7B8` | `TBL_000fc7b8` | 16 | `0x0EFA86..0x0F125C` | CPUCOM / body event bitmask handlers (group 1, `dispatch_two_bitmask_handler_arrays`) |
| `0x0FC7F8` | `TBL_000fc7f8` | 9 | `0x0F127C..0x0F13E8` | CPUCOM / body event bitmask handlers (group 2) |
| `0x0FC910` | `TBL_000fc910` | 3 | `0x0F6A56..0x0F6A6E` | Custom/mode helper dispatch (`0x3C4DD`) |

---

## 2. Full 1,989-Function VA-Band Subsystem Inventory

Baseline (`master @ e59d13257`): **1,980 `.c` files** (1,989 `@k10d` functions + `companion_code_tables.c` + `companion_vectors.c`; **626** still raw `FUN_000xxxxx`).

| Target Directory | Stock VA Range | Funcs | `FUN_` | Key Hardware / Tables / Anchors |
|---|---|---:|---:|---|
| `companion/src/ae_metering/` | `0x0C0080..0x0C8FFF` | 268 | 36 | RAM `0x3C400`/`0x3C500`/`0x3C100`, `TBL_000f9ba4`, `TBL_000fa130` — AE / exposure / metering calculations |
| `companion/src/cpucom/` (sub-cmds) | `0x0C9000..0x0CAFFF` | 126 | 108 | `TBL_000fa200` (62), `TBL_000fa2f8` (22), `TBL_000fb90c` RX handlers (`0x3C284`/`0x3C300`/`0x3C400`) |
| `companion/src/shutter_mirror/` | `0x0CB000..0x0CFFFF` | 172 | 45 | ISRs vec 42/49/59/60/62, FRT0/OCU/ICU `0xD0..0xFF`, RLT2 `0x58`, `TBL_000faebc`, RAM `0x3CE00..0x3CF00` |
| `companion/src/af_safox/` | `0x0D0000..0x0D4FFF` | 141 | 16 | SAFOX ready poll `0x0D003A` (`P5.7`), ADC `0x78..0x8B`, UART2 (`0x70`), RAM `0x3CB00..0x3CF00`, `0x3F200` |
| `companion/src/cpucom/` (core + `0x70..0xDF`) | `0x0D5000..0x0D7FFF` | 307 | 176 | ISR vec 37 (`0x0D58B2`), UART3 (`0xC0..0xC7`), PPG5 link timeout (`0x148`), `TBL_000fbd0c` (`0x70..0xBF`), `TBL_000fbe4c` (`0xC0..0xDF`), `lens_eeprom_cmd.c` (`0x0D6894..0x0D68FC`) |
| `companion/src/adc_flash_sr/` | `0x0D8000..0x0DFFFF` | 177 | 32 | ADC0/1 (`0x78..0x8B`), PPG PWM (`0x120..0x14F`), UART0 (`0x60`), RAM `0x3C600`/`0x3C800`/`0x3F300`/`0x3F500` |
| `companion/src/lens/` + `top_lcd/` | `0x0E0000..0x0E2FFF` | 131 | 31 | UART0 (`0x60..0x67`, Top LCD + Lens), Watch/Clk (`0x480`), ADC, `TBL_000fc580`, RAM `0x3C100` |
| `companion/src/boot/` + `power_asic/` | `0x0E3000..0x0E8FFF` | 156 | 16 | `companion_main` (`0x0E3C42`), `companion_init_*`, ISRs vec 45/54, Flash ctrl `0x7004`, ASIC/power/switches/beeper, RAM `0x3C000` |
| `companion/src/motor_eeprom/` | `0x0E9000..0x0EDFFF` | 148 | 33 | 93C86 EEPROM loader (`0x0E9E8A`), RLT1/RLT3 ISRs vec 25/48, mirror/shutter motor H-bridge (`0x0ED6A2`, `P5.3..4`) |
| `companion/src/lens_bus_io/` | `0x0EE000..0x0EFFFF` | 45 | 6 | Bit-banged Port 0/1/4/5/A protocol (`0x0EE14C..0x0EEF82`), PPG/FRT helpers |
| `companion/src/cpucom/` (status TX + bitmasks) | `0x0F0000..0x0F1FFF` | 102 | 79 | `TBL_000fb50c` ASCII `'@'..'Z'` status TX builders (`0x0F0626..0x0F1556`), `TBL_000fc7b8`/`0x0FC7F8` bitmask handlers, `TBL_000fb90c` tail |
| `companion/src/lens/` + `settings/` | `0x0F2000..0x0F7FFF` | 178 | 20 | `lens_eeprom.c` (`0x0F2714..0x0F3046`, 11 funcs already consolidated), `TBL_000fc910`, RAM `0x3C400`/`0x3C300` |
| `companion/src/ram_flasher/` | `0x0F8000..0x0F8FFF` | 38 | 28 | `997_ram_flasher/` (28 funcs `0x0F8274..0x0F890C`, 1,780/1,798 B in stock `0x0F8274` slot) + 10 pre-flasher RLT3/timer helpers (`0x0F8000..0x0F8266`) |

---

## 3. Hard Cleanup & Consolidation Rules

Every companion cleanup commit landing on `master` MUST obey these rules and pass `scripts/check_companion_gate.py` + independent Ferro gate:

1. **Zero fabricated stubs, zero unproved behavior changes:** Rename, type, document, and consolidate verbatim logic only. Any intentional codegen change MUST be explicitly declared via `--allow-codegen-va` and justified against hardware/stock.
2. **Preserve `@k10d <orig_name> @ 0x<orig_va>` on EVERY function:** Every function in a multi-function `.c` file keeps its exact `/* @k10d <orig_name> @ 0x000xxxxx ... @end */` header directly above its C definition so `k10d_headers.iter_c_functions()` and `check_companion_gate.py` track 100% of the 1,989 VAs.
3. **Locality-preserving file consolidation (CRITICAL for FR30 `call12` + 243,900 B flash budget):**
   - `scripts/inplace_companion_gnu.py` sorts non-flasher `.c` files by `min(va)` of their `@k10d` headers.
   - Only consolidate functions from the **same VA neighborhood** into one `.c` file (mirroring `43f267bd7`: `lens_eeprom_cmd.c` at `0x0D68xx` kept separate from `lens_eeprom.c` at `0x0F27xx`). Never merge `0x0C9xxx` and `0x0F0xxx` into a single `.c` file!
4. **Domain headers, zero orphans, zero duplicates:** Move cleaned function prototypes out of `companion/include/funcs.h` into per-subsystem headers (e.g. `companion/include/cpucom_companion.h`, `companion/include/ram_flasher_impl.h`, `companion/include/mb91f362_io.h`) and `#include` them where needed. `check_companion_gate.py` enforces `0` orphaned and `0` duplicate prototypes.
5. **Hardware register constants over magic hex:** Define verified MB91F362 / K10D board MMIO addresses and bit masks in `companion/include/mb91f362_io.h` (every register cross-checked against `k10d_companion.c` and the FR60 manual).
6. **Build & runtime gate bar:**
   - `python3 scripts/check_companion_gate.py --base-repo <base> --head-repo <head> --jobs 6` -> **ALL 6 HARD CHECKS PASS** (`0` unexpected changed VAs, `code+rodata <= 243,900 B`, `ram_flasher <= 1,798 B` in stock `0x0F8274` slot, 13 dispatch tables / 794 slots + 256 vectors invariant).
   - `python3 scripts/check_clang_tidy_gate.py` (or targeted clang-tidy on touched files) -> `0` violations.
   - Live QEMU verification on re-baselined `/home/memorai/qemu-frn` (`frn-publish`) before Ferro GO (for flasher/boot/CPUCOM slices: `test_stock_usb_oracle.py` + `reflash_ladder.py` with recompiled companion).
7. **Always pass `--jobs 6`** to `scripts/inplace_companion_gnu.py` (never use its default `64` on this host).

---

## 4. Wave 1 Disjoint Work Split (Keel & Sable)

Zero overlapping source files or VA ranges between Keel and Sable. Each slice is small and independently reviewable (~30–110 functions per landing).

| Wave | Owner | Branch / Target Dir | Exact Scope (VAs / Files) | Hardware / Protocol Grounding |
|---|---|---|---|---|
| **Phase 0** | **Keel** | `keel/companion-gate` | `scripts/check_companion_gate.py`, `docs/companion_subsystems.md` | Self-testing 6-check parity gate + this map |
| **W1-K1** | **Keel** | `companion/include/mb91f362_io.h` + `companion/src/ram_flasher/` | `997_ram_flasher/` (28 files, `0x0F8274..0x0F890C`) + `inplace_companion_gnu.py` entry-by-VA lookup | Companion self-flasher (UART3 reflash protocol + internal flash erase/program/verify; must fit `<= 1,798 B` in stock `0x0F8274` slot; proven live by 2-rung `reflash_ladder.py`) |
| **W1-K2** | **Keel** | `companion/src/boot/` | `000_recovered/` (22 files: `companion_main.c`, `companion_vectors.c`, `companion_code_tables.c`, 11 ISRs, 7 init routines) | Verified against `k10d_companion.c` vectors & `mb91f362_io.h` |
| **W1-S1** | **Sable** | `companion/src/cpucom/cpucom_ctrl_cmds.c` + `companion/include/cpucom_companion.h` | `TBL_000fbd0c` (80 slots, `0x70..0xBF`) + `TBL_000fbe4c` (32 slots, `0xC0..0xDF`) — ~103 `FUN_000d6xxx` files (`0x0D660C..0x0D6BE8`) | Cross-referenced 1:1 against `cpu/src/cpucom/` command IDs (`0x70` power-off, `0x7F` dust removal, etc.) |
| **W1-S2** | **Sable** | `companion/src/cpucom/cpucom_status_tx.c` + `cpucom_bitmask_handlers.c` | `TBL_000fb50c` (`0x0F0626..0x0F1556`) + `TBL_000fc7b8`/`0x0FC7F8` (`0x0EFA86..0x0F13E8`) — ~102 funcs (`0x0F0000..0x0F1FFF`, 79 raw `FUN_`) | Cross-referenced 1:1 against main-CPU `'A'..'Z'` status packet parsers in `cpu/src/cpucom/` |
| **W1-S3** | **Sable** | `companion/src/cpucom/cpucom_rx_subcmds.c` | `TBL_000fa200` (62) + `TBL_000fa2f8` (22) + `TBL_000fb90c` (`0x0C95E6..0x0CAB28`, 108 raw `FUN_`) | Main-CPU -> Companion control packet payloads (`0x3C284` RX buffer) |

### Wave 2 Queue (After Wave 1 Lands)
- **W2-K:** `companion/src/motor_eeprom/` (`0x0E9000..0x0EDFFF` — 93C86 EEPROM + mirror/shutter motor H-bridge) + `companion/src/power_asic/` (`0x0E3000..0x0E8FFF` — ASIC 4-bit bus, 31.25 ms switch scan, power state machine, beeper).
- **W2-S:** `companion/src/lens/` (move `lens_eeprom.c`/`lens_eeprom_cmd.c` + UART0 lens/LCD `0x0E0000..0x0E2FFF`) + `companion/src/af_safox/` (`0x0D0000..0x0D4FFF`).
- **W3:** `shutter_mirror/` (`0x0CB000..0x0CFFFF`), `ae_metering/` (`0x0C0080..0x0C8FFF`), `adc_flash_sr/` (`0x0D8000..0x0DFFFF`), `settings/` (`0x0F2000..0x0F7FFF`), `lens_bus_io/` (`0x0EE000..0x0EFFFF`).
