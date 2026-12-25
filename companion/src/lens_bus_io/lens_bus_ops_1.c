/* lens_bus_ops_1.c - Companion Lens Bus IO Operations Part 1 (0xee14c..0xef1fa)
 * Consolidated from 22 single-function .c files in companion/src/999_unassigned/.
 * Bit-banged Port 0/1/4/5/A protocol + PPG/FRT helpers.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"
#include "lens_bus_io.h"

/* @k10d increment_counter_and_toggle_flags @ 0x000ee14c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Increments a global counter, calls specific functions at thresholds 5, 10, 15, and 20,
 *   and toggles bits in several global variables.
 * summary:
 *   The function increments _DAT_0003c1e8 and invokes me_write_5_2,
 *   me_set_f_b3, or me_write_5_1 when the counter reaches 5, 10, or 15
 *   respectively. At 20, it resets the counter to 0 and calls me_set_f_b3. It then
 *   manipulates bits in bRam00000000 and several DAT_0000000x globals, calling
 *   cc_busy_wait_on_mode_flag(0x1ef) twice during the process.
 * @end */
void __attribute__((noinline, noipa)) increment_counter_and_toggle_flags(void)

{
  byte bVar1;
  
  IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
  if (IO16(0x3c1e8) == 5) {
    me_write_5_2();
  }
  if (IO16(0x3c1e8) == 10) {
    me_set_f_b3();
  }
  if (IO16(0x3c1e8) == 0xf) {
    me_write_5_1();
  }
  if (IO16(0x3c1e8) == 0x14) {
    IO16(0x3c1e8) = 0;
    me_set_f_b3();
  }
  BITS8(0x0).b7 = 0;
  IO8(0x1) = 0;
  IO8(0x1) = 0x51;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0x84;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 0x51;
  BITS8(0x4).b3 = 1;
  BITS8(0x6).b4 = 1;
  bVar1 = IO8(0x7);
  IO8(0x7) = bVar1 & 0xf0;
  bVar1 = IO8(0x7);
  IO8(0x7) = bVar1 | 5;
  cc_busy_wait_on_mode_flag(0x1ef);
  BITS8(0x0).b7 = 1;
  IO8(0x1) = 0;
  IO8(0x1) = 0xaa;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0x84;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 0x2a;
  BITS8(0x4).b3 = 0;
  BITS8(0x6).b4 = 0;
  bVar1 = IO8(0x7);
  IO8(0x7) = bVar1 & 0xf0;
  bVar1 = IO8(0x7);
  IO8(0x7) = bVar1 | 10;
  cc_busy_wait_on_mode_flag(0x1ef);
  return;
}

/* @k10d toggle_bit_flags_and_wait_000ee246 @ 0x000ee246
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Saves state, toggles specific bits in multiple global variables, calls helper
 *   functions, waits for a condition, and restores state.
 * summary:
 *   The function saves the ae_values of several global variables (DAT_00000004-0000000c,
 *   DAT_00000401-0000042c) to local variables. It then modifies these globals by clearing
 *   or setting specific bits (e.g., DAT_00000401 & 0xbf, DAT_00000403 | 0xfc). It calls
 *   me_write_5_3, then loops calling increment_counter_and_update_registers
 *   five times. It sets a bit in DAT_0000000a, waits in a loop calling
 *   increment_counter_and_update_registers until bit 2 of DAT_00000005 is set, then waits
 *   until it is cleared. Finally, it calls me_write_f_1 and restores all saved global
 *   ae_values.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_bit_flags_and_wait(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined1 uVar13;
  undefined1 uVar14;
  undefined1 uVar15;
  undefined1 uVar16;
  byte bVar17;
  
  uVar8 = IO8(0x401);
  uVar1 = IO8(0x1);
  uVar9 = IO8(0x403);
  uVar2 = IO8(0x3);
  uVar10 = IO8(0x404);
  uVar3 = IO8(0x4);
  uVar14 = IO8(0x424);
  uVar11 = IO8(0x405);
  uVar4 = IO8(0x5);
  uVar15 = IO8(0x425);
  uVar12 = IO8(0x406);
  uVar5 = IO8(0x6);
  uVar6 = IO8(0x9);
  uVar13 = IO8(0x40c);
  uVar7 = IO8(0xc);
  uVar16 = IO8(0x42c);
  BITS8(0x401).b6 = 0;
  BITS8(0x403).b2 = 1;
  BITS8(0x403).b3 = 1;
  BITS8(0x403).b4 = 1;
  BITS8(0x403).b5 = 1;
  BITS8(0x403).b6 = 1;
  BITS8(0x403).b7 = 1;
  bVar17 = IO8(0x424);
  IO8(0x424) = bVar17 & 0xfd;
  bVar17 = IO8(0x425);
  IO8(0x425) = bVar17 & 0x5f;
  bVar17 = IO8(0x405);
  IO8(0x405) = bVar17 | 0xa0;
  bVar17 = IO8(0x42c);
  IO8(0x42c) = bVar17 & 0xe7;
  bVar17 = IO8(0x40c);
  IO8(0x40c) = bVar17 | 0x18;
  bVar17 = IO8(0x424);
  IO8(0x424) = bVar17 & 0xf7;
  BITS8(0x404).b3 = 1;
  BITS8(0xb).b1 = 1;
  IO16(0x3c1e8) = 0;
  me_write_5_3();
  bVar17 = 0;
  do {
    increment_counter_and_update_registers();
    bVar17 = bVar17 + 1;
  } while (bVar17 < 5);
  BITS8(0xa).b7 = 1;
  bVar17 = IO8(0x5);
  while ((bVar17 & 4) == 0) {
    increment_counter_and_update_registers();
    bVar17 = IO8(0x5);
  }
  bVar17 = IO8(0x5);
  while ((bVar17 & 4) != 0) {
    increment_counter_and_update_registers();
    bVar17 = IO8(0x5);
  }
  BITS8(0xa).b7 = 0;
  me_write_f_1();
  bVar17 = IO8(0xb);
  IO8(0xb) = bVar17 & 0xfd;
  IO8(0x401) = uVar8;
  IO8(0x1) = uVar1;
  IO8(0x403) = uVar9;
  IO8(0x3) = uVar2;
  IO8(0x404) = uVar10;
  IO8(0x4) = uVar3;
  IO8(0x424) = uVar14;
  IO8(0x405) = uVar11;
  IO8(0x5) = uVar4;
  IO8(0x425) = uVar15;
  IO8(0x406) = uVar12;
  IO8(0x6) = uVar5;
  IO8(0x9) = uVar6;
  IO8(0x40c) = uVar13;
  IO8(0xc) = uVar7;
  IO8(0x42c) = uVar16;
  return;
}

/* @k10d increment_counter_and_update_registers @ 0x000ee3e4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Increments a global counter, conditionally calls three sub-functions at specific
 *   ae_values, and writes a sequence of ae_values to a block of globals.
 * summary:
 *   The function increments _DAT_0003c1e8 and checks for ae_values 5, 10, 15, and 20 to
 *   trigger calls to me_write_5_4, me_write_f_1, and
 *   me_write_5_3. It then performs two sets of bitwise OR and AND operations
 *   on globals DAT_00000003 through DAT_0000000c, calling cc_busy_wait_on_mode_flag(0x1ef)
 *   after each set. The specific roles of the globals and callees are not determinable from
 *   the provided context.
 * @end */
void __attribute__((noinline, noipa)) increment_counter_and_update_registers(void)

{
  byte bVar1;
  
  IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
  if (IO16(0x3c1e8) == 5) {
    me_write_5_4();
  }
  if (IO16(0x3c1e8) == 10) {
    me_write_f_1();
  }
  if (IO16(0x3c1e8) == 0xf) {
    me_write_5_3();
  }
  if (IO16(0x3c1e8) == 0x14) {
    IO16(0x3c1e8) = 0;
    me_write_f_1();
  }
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 3;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 | 0x54;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x80;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 | 0x54;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0x5b;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 | 4;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0x1f;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0x50;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 & 0xf;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0x50;
  BITS8(0xa).b5 = 1;
  bVar1 = IO8(0xc);
  IO8(0xc) = bVar1 & 0xe7;
  bVar1 = IO8(0xc);
  IO8(0xc) = bVar1 | 0x10;
  cc_busy_wait_on_mode_flag(0x1ef);
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 3;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 | 0xa8;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x80;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 | 0x2a;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0x5b;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 | 0xa0;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0x1f;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0xb0;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 & 0xf;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0xa0;
  BITS8(0xa).b5 = 0;
  bVar1 = IO8(0xc);
  IO8(0xc) = bVar1 & 0xe7;
  bVar1 = IO8(0xc);
  IO8(0xc) = bVar1 | 8;
  cc_busy_wait_on_mode_flag(0x1ef);
  return;
}

/* @k10d wait_for_bit2_toggle @ 0x000ee56e
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Sets bit 7 of DAT_00000401, polls DAT_00000005 bit 2 until it clears then sets, and
 *   restores the original state.
 * summary:
 *   The function saves DAT_00000401 and _DAT_00000001, sets bits 0x1, 0x2, 0x4, 0x8, 0x20,
 *   0x40, 0x80 (0xdb) in DAT_00000401, and sets bit 7 of DAT_0000000a. It calls
 *   toggle_status_bits_based_on_flags_000ee5d4 five times, then polls DAT_00000005 bit 2 in
 *   two loops (waiting for clear, then for set), calling
 *   toggle_status_bits_based_on_flags_000ee5d4 during each wait. Finally it restores
 *   DAT_00000401, _DAT_00000001, and clears bit 7 of DAT_0000000a. The role of
 *   DAT_00000401, DAT_00000005, and DAT_0000000a is not determinable from the pseudocode
 *   alone.
 * @end */
void __attribute__((noinline, noipa)) wait_for_bit2_toggle(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  bVar3 = 0;
  do {
    lbus_toggle_status_bits_flags_a();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    lbus_toggle_status_bits_flags_a();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    lbus_toggle_status_bits_flags_a();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}

/* @k10d toggle_status_bits_based_on_flags_000ee5d4 @ 0x000ee5d4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets and clears specific bits in three RAM variables based on the state of bits in
 *   DAT_0003c000.
 * summary:
 *   The function reads DAT_0003c000 and conditionally sets bits in DAT_00000004,
 *   DAT_00000001, and bRam00000000. It then calls busy_wait_on_mode_flag with 0x1ea, clears
 *   the previously set bits, and calls busy_wait_on_mode_flag with 0x104. The specific
 *   roles of the RAM variables and the meaning of the bit patterns are not determinable
 *   from the provided context.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_status_bits_flags_a(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((BITS8(0x3c000).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c000).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c000).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c000).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c000).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c000).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c000).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  if ((BITS8(0x3c000).b7 != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(0x1ea);
  if ((BITS8(0x3c000).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c000).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c000).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c000).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c000).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c000).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c000).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  if ((BITS8(0x3c000).b7 != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(0x104);
  return;
}

/* @k10d toggle_bit_and_wait_for_flag_000ee6d4 @ 0x000ee6d4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets a bit in a control register, waits for a status flag to toggle, then restores the
 *   original state.
 * summary:
 *   The function saves the current value of DAT_00000401 and sets bits 0, 1, 3, and 6
 *   (0xdb). It calls toggle_status_bits_based_on_flags_000ee73a five times, then sets bit 7
 *   of DAT_0000000a. It waits for bit 2 of DAT_00000005 to clear, then waits for it to set,
 *   calling toggle_status_bits_based_on_flags_000ee73a in both loops. Finally, it restores
 *   DAT_00000401 and DAT_0000000a to their original ae_values.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_bit_wait_flag_a(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  bVar3 = 0;
  do {
    lbus_toggle_status_bits_flags_b();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    lbus_toggle_status_bits_flags_b();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    lbus_toggle_status_bits_flags_b();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}

/* @k10d toggle_status_bits_based_on_flags_000ee73a @ 0x000ee73a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets and clears specific bits in DAT_00000001, DAT_00000004, and bRam00000000 based on
 *   the state of bits in DAT_0003c000.
 * summary:
 *   The function first calls configure_timer_channels. It then iterates through bits 0-7 of
 *   DAT_0003c000, setting corresponding bits in DAT_00000001, DAT_00000004, or bRam00000000
 *   if the source bit is set or clear (depending on the specific bit). It calls
 *   cc_busy_wait_on_mode_flag(0x1ea), then clears the same bits it previously set, and finally
 *   calls cc_busy_wait_on_mode_flag(0x104). The pattern suggests a pulse or temporary state
 *   change for these status flags.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_status_bits_flags_b(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((BITS8(0x3c000).b0 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c000).b1 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c000).b2 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c000).b3 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c000).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c000).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c000).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  if ((BITS8(0x3c000).b7 == 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(0x1ea);
  if ((BITS8(0x3c000).b0 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c000).b1 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c000).b2 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c000).b3 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c000).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c000).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c000).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  if ((BITS8(0x3c000).b7 == 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(0x104);
  return;
}

/* @k10d toggle_bit_and_wait_for_flag_000ee83a @ 0x000ee83a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets a bit in a control word, polls a status flag until it clears then sets, and
 *   restores the original state.
 * summary:
 *   The function saves the current value of DAT_00000401 and sets bits 0, 1, 3, 6, and 7
 *   (mask 0xdb). It calls toggle_status_bits_based_on_flags_000ee8a0 five times, then sets
 *   bit 7 of DAT_0000000a. It enters two polling loops calling
 *   toggle_status_bits_based_on_flags_000ee8a0: first waiting for bit 2 of DAT_00000005 to
 *   clear, then waiting for it to set. Finally, it restores DAT_00000401 and DAT_0000000a
 *   to their original ae_values.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_bit_wait_flag_b(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  bVar3 = 0;
  do {
    lbus_toggle_status_bits_flags_c();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    lbus_toggle_status_bits_flags_c();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    lbus_toggle_status_bits_flags_c();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}

/* @k10d toggle_status_bits_based_on_flags_000ee8a0 @ 0x000ee8a0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets and clears specific bits in three global variables based on the state of bits in
 *   DAT_0003c035.
 * summary:
 *   The function reads DAT_0003c035 and conditionally sets bits in DAT_00000004,
 *   DAT_00000001, and bRam00000000. It then calls busy_wait_on_mode_flag with 0x1ea, clears
 *   the same bits it previously set, and calls busy_wait_on_mode_flag with 0x104. The
 *   pattern suggests a pulse or toggle operation on status flags.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_status_bits_flags_c(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((BITS8(0x3c035).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c035).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c035).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c035).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c035).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c035).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c035).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  if ((BITS8(0x3c035).b7 != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(0x1ea);
  if ((BITS8(0x3c035).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c035).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c035).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c035).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c035).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c035).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c035).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  if ((BITS8(0x3c035).b7 != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(0x104);
  return;
}

/* @k10d wait_for_bit_toggle @ 0x000ee9a0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets a flag, waits for a status bit to set then clear, and restores the original flag
 *   state.
 * summary:
 *   The function saves the value of DAT_00000401, sets bits 0, 1, 3, 6, and 7 (mask 0xdb),
 *   and calls toggle_status_bits_based_on_flags_000eea06 five times. It then sets bit 7 of
 *   DAT_0000000a and polls DAT_00000005 bit 2 (value 4) in two loops: first waiting for it
 *   to be set, then waiting for it to be cleared, calling
 *   toggle_status_bits_based_on_flags_000eea06 during each wait. Finally, it restores
 *   DAT_00000401, _DAT_00000001, and clears bit 7 of DAT_0000000a.
 * @end */
void __attribute__((noinline, noipa)) wait_for_bit_toggle(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  bVar3 = 0;
  do {
    lbus_toggle_status_bits_flags_d();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    lbus_toggle_status_bits_flags_d();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    lbus_toggle_status_bits_flags_d();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}

/* @k10d toggle_status_bits_based_on_flags_000eea06 @ 0x000eea06
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets and clears specific bits in three global variables based on the state of bits in
 *   DAT_0003c035.
 * summary:
 *   The function reads DAT_0003c035 and conditionally sets bits in DAT_00000004,
 *   DAT_00000001, and bRam00000000. It then calls busy_wait_on_mode_flag with 0x1ea, clears
 *   the previously set bits, and calls busy_wait_on_mode_flag with 0x104. The specific
 *   roles of the global variables and the callees are unknown.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_status_bits_flags_d(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((BITS8(0x3c035).b0 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c035).b1 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c035).b2 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c035).b3 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c035).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c035).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c035).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  if ((BITS8(0x3c035).b7 == 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(0x1ea);
  if ((BITS8(0x3c035).b0 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c035).b1 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c035).b2 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c035).b3 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c035).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c035).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c035).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  if ((BITS8(0x3c035).b7 == 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(0x104);
  return;
}

/* @k10d toggle_bit_and_wait_for_flag_000eeb06 @ 0x000eeb06
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets a bit in a control register, waits for a status flag to toggle, then restores the
 *   register.
 * summary:
 *   The function saves the state of DAT_00000401, sets bits 0, 1, 3, 6, and 7 (mask 0xdb),
 *   and calls toggle_status_bits_based_on_flags_000eeb6c five times. It then sets bit 7 of
 *   DAT_0000000a and polls DAT_00000005 for bit 2 to clear, then for bit 2 to set, calling
 *   toggle_status_bits_based_on_flags_000eeb6c during each wait. Finally, it restores the
 *   original ae_values of DAT_00000401, _DAT_00000001, and clears bit 7 of DAT_0000000a.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_bit_wait_flag_c(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  bVar3 = 0;
  do {
    lbus_toggle_status_bits_flags_e();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    lbus_toggle_status_bits_flags_e();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    lbus_toggle_status_bits_flags_e();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}

/* @k10d toggle_status_bits_based_on_flags_000eeb6c @ 0x000eeb6c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets and clears specific bits in three global variables based on the state of bits in
 *   DAT_0003c036.
 * summary:
 *   The function first calls configure_timer_channels. It then iterates through bits 0-7 of
 *   DAT_0003c036, setting corresponding bits in DAT_00000004, DAT_00000001, or bRam00000000
 *   if the source bit is 0 or 1 (depending on the specific bit). It calls
 *   cc_busy_wait_on_mode_flag(0x1ea), then clears the same bits it previously set, and finally
 *   calls cc_busy_wait_on_mode_flag(0x104). The logic appears to pulse specific status flags.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_status_bits_flags_e(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((BITS8(0x3c036).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c036).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c036).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c036).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c036).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c036).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c036).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  if ((BITS8(0x3c036).b7 != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(0x1ea);
  if ((BITS8(0x3c036).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c036).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c036).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c036).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c036).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c036).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c036).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  if ((BITS8(0x3c036).b7 != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(0x104);
  return;
}

/* @k10d toggle_bit_and_wait_for_flag_000eec6c @ 0x000eec6c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets a bit in a control register, waits for a status flag to toggle, then restores the
 *   original state.
 * summary:
 *   The function saves the current value of DAT_00000401 and sets bits 0, 1, 3, and 6
 *   (0xdb). It calls toggle_status_bits_based_on_flags_000eecd2 five times, then sets bit 7
 *   of DAT_0000000a. It polls DAT_00000005 bit 2, calling
 *   toggle_status_bits_based_on_flags_000eecd2 until the bit is clear, then again until the
 *   bit is set. Finally, it restores DAT_00000401, DAT_00000001, and clears bit 7 of
 *   DAT_0000000a.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_bit_wait_flag_d(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  bVar3 = 0;
  do {
    lbus_toggle_status_bits_flags_f();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    lbus_toggle_status_bits_flags_f();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    lbus_toggle_status_bits_flags_f();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}

/* @k10d toggle_status_bits_based_on_flags_000eecd2 @ 0x000eecd2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets and clears specific bits in three RAM variables based on the state of bits in
 *   DAT_0003c036.
 * summary:
 *   The function reads DAT_0003c036 and conditionally sets bits in DAT_00000004,
 *   DAT_00000001, and bRam00000000. It then calls busy_wait_on_mode_flag with 0x1ea, clears
 *   the previously set bits, and calls busy_wait_on_mode_flag with 0x104. The specific
 *   roles of the RAM variables and the callees are unknown.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_status_bits_flags_f(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((BITS8(0x3c036).b0 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c036).b1 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c036).b2 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c036).b3 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c036).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c036).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c036).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  if ((BITS8(0x3c036).b7 == 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(0x1ea);
  if ((BITS8(0x3c036).b0 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c036).b1 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c036).b2 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c036).b3 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c036).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c036).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c036).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  if ((BITS8(0x3c036).b7 == 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(0x104);
  return;
}

/* @k10d toggle_bit_and_wait_for_flag_000eedd2 @ 0x000eedd2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bits in DAT_00000401 and DAT_0000000a, polls DAT_00000005 bit 2, and restores
 *   original ae_values.
 * summary:
 *   The function saves the current state of DAT_00000401 and _DAT_00000001. It sets bits 0,
 *   1, 3, 6, and 7 of DAT_00000401 (OR with 0xdb) and bit 7 of DAT_0000000a. It calls
 *   toggle_status_bits_based_on_flags_000eee38 five times, then waits in a loop for bit 2
 *   of DAT_00000005 to clear, and then waits for it to set, calling
 *   toggle_status_bits_based_on_flags_000eee38 during both waits. Finally, it restores the
 *   original ae_values of DAT_00000401, _DAT_00000001, and clears bit 7 of DAT_0000000a.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_bit_wait_flag_e(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  bVar3 = 0;
  do {
    lbus_toggle_status_bits_flags_g();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    lbus_toggle_status_bits_flags_g();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    lbus_toggle_status_bits_flags_g();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}

/* @k10d toggle_status_bits_based_on_flags_000eee38 @ 0x000eee38
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets and then clears specific bits in two global variables based on the state of bits
 *   in DAT_0003c037.
 * summary:
 *   The function first calls configure_timer_channels. It then performs a series of
 *   conditional bitwise OR operations on DAT_00000004 and DAT_00000001, driven by the bits
 *   of DAT_0003c037. After calling cc_busy_wait_on_mode_flag(0x1ea), it performs corresponding
 *   bitwise AND operations to clear the same bits that were set. Finally, it calls
 *   cc_busy_wait_on_mode_flag(0x104). The pattern suggests a temporary modification of status
 *   or control flags.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_status_bits_flags_g(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((BITS8(0x3c037).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c037).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c037).b2 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c037).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c037).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c037).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c037).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(0x1ea);
  if ((BITS8(0x3c037).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c037).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c037).b2 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c037).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c037).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c037).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c037).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(0x104);
  return;
}

/* @k10d wait_for_flag_transition @ 0x000eef1c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls a status flag until it clears and then until it sets, calling a helper routine
 *   during each wait.
 * summary:
 *   The function saves and modifies a byte at DAT_00000401 (ORing with 0xdb) and a word at
 *   DAT_00000001. It calls FUN_000eef82 five times in a loop. It then sets bit 7 of
 *   DAT_0000000a and enters two polling loops: first waiting for bit 2 of DAT_00000005 to
 *   clear, then waiting for it to set, calling FUN_000eef82 in each iteration. Finally, it
 *   restores the original ae_values of DAT_00000401, DAT_00000001, and clears bit 7 of
 *   DAT_0000000a.
 * @end */
void __attribute__((noinline, noipa)) wait_for_flag_transition(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  bVar3 = 0;
  do {
    lbus_fn_ef82();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    lbus_fn_ef82();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    lbus_fn_ef82();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}

/* @k10d FUN_000eef82 @ 0x000eef82
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) lbus_fn_ef82(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((BITS8(0x3c037).b0 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c037).b1 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c037).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c037).b3 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c037).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c037).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c037).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(0x1ea);
  if ((BITS8(0x3c037).b0 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c037).b1 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c037).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c037).b3 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c037).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c037).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c037).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(0x104);
  return;
}

/* @k10d wait_for_bit4_toggle @ 0x000ef066
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets a flag, polls DAT_00000005 bit 2 until it toggles, and restores the initial state.
 * summary:
 *   The function saves and modifies DAT_00000401 and _DAT_00000001, then calls
 *   toggle_status_flags_with_delays five times. It sets bit 7 of DAT_0000000a and enters
 *   two polling loops that call toggle_status_flags_with_delays while waiting for bit 2 of
 *   DAT_00000005 to change state. Finally, it restores the saved ae_values and clears bit 7 of
 *   DAT_0000000a.
 * @end */
void __attribute__((noinline, noipa)) wait_for_bit4_toggle(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  bVar3 = 0;
  do {
    toggle_status_flags_with_delays();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    toggle_status_flags_with_delays();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    toggle_status_flags_with_delays();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}

/* @k10d toggle_status_flags_with_delays @ 0x000ef0cc
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Sets and clears specific bits in multiple status registers based on conditions in
 *   DAT_0003c003-0003c005, with timed delays between phases.
 * summary:
 *   The function first calls configure_timer_channels and clears bit 6 of DAT_00000405. It
 *   then calls write_masked_field_and_call_two_routines and write_nibble_to_ram_region,
 *   followed by a 100-unit delay via busy_wait_on_mode_flag. It sets bits in DAT_00000004,
 *   DAT_00000001, and bRam00000000 based on the state of bits in DAT_0003c003,
 *   DAT_0003c004, and DAT_00000005. After a 500-unit delay, it clears the same bits it just
 *   set, followed by a 120-unit delay. The pattern suggests a pulse or handshake sequence
 *   on status/control flags.
 * @end */
void __attribute__((noinline, noipa)) toggle_status_flags_with_delays(void)

{
  byte bVar1;
  
  configure_timer_channels();
  BITS8(0x405).b6 = 0;
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) | 4);
  cc_busy_wait_on_mode_flag(100);
  write_nibble_to_ram_region(0x14);
  clear_low_nibble_and_write();
  if ((BITS8(0x3c003).b4 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c003).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c003).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c003).b7 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c004).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c004).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c004).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(500);
  if ((BITS8(0x3c003).b4 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c003).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c003).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c003).b7 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c004).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c004).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c004).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(0x78);
  return;
}

/* @k10d toggle_bit_and_wait_for_flag_000ef1fa @ 0x000ef1fa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets a bit in a control register, polls a status flag until it clears then sets, and
 *   restores the original state.
 * summary:
 *   The function saves the current value of DAT_00000401, sets bits 0, 1, 3, and 6 (0xdb),
 *   and calls blink_status_flags five times. It then sets bit 7 of DAT_0000000a and enters
 *   two polling loops on bit 2 of DAT_00000005, calling blink_status_flags in each
 *   iteration. Finally, it restores the original ae_values of DAT_00000401, _DAT_00000001, and
 *   clears bit 7 of DAT_0000000a.
 * @end */
void __attribute__((noinline, noipa)) lbus_toggle_bit_wait_flag_f(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  bVar3 = 0;
  do {
    blink_status_flags();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    blink_status_flags();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    blink_status_flags();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}
