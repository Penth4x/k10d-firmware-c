/* adc_flash_sr_ops_7.c - Companion ADC/Flash/SR Part 7 (0xdf134..0xdfe8e)
 * Consolidated from 24 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (afs_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d copy_three_values_by_index @ 0x000df134
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies three source ae_values into a destination triple selected by the input index.
 * summary:
 *   The function checks param_1 against eight specific ae_values (0x1e, 0x32, 0x46, 0x5a,
 *   0x6e, 0x82, 0x96, 0xaa). For each match, it copies three consecutive bytes from
 *   DAT_0003c814/16/18 into a corresponding triple of destination bytes
 *   (DAT_0003c8d0/14/18, etc.). The destination offsets increase by 2 for each successive
 *   index value. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) afs_copy_three_values_by_index(int param_1)

{
  if (param_1 == 0x1e) {
    IO16(0x3c8d0) = IO16(0x3c814);
    IO16(0x3c8e0) = IO16(0x3c816);
    IO16(0x3c8f0) = IO16(0x3c818);
  }
  if (param_1 == 0x32) {
    IO16(0x3c8d2) = IO16(0x3c814);
    IO16(0x3c8e2) = IO16(0x3c816);
    IO16(0x3c8f2) = IO16(0x3c818);
  }
  if (param_1 == 0x46) {
    IO16(0x3c8d4) = IO16(0x3c814);
    IO16(0x3c8e4) = IO16(0x3c816);
    IO16(0x3c8f4) = IO16(0x3c818);
  }
  if (param_1 == 0x5a) {
    IO16(0x3c8d6) = IO16(0x3c814);
    IO16(0x3c8e6) = IO16(0x3c816);
    IO16(0x3c8f6) = IO16(0x3c818);
  }
  if (param_1 == 0x6e) {
    IO16(0x3c8d8) = IO16(0x3c814);
    IO16(0x3c8e8) = IO16(0x3c816);
    IO16(0x3c8f8) = IO16(0x3c818);
  }
  if (param_1 == 0x82) {
    IO16(0x3c8da) = IO16(0x3c814);
    IO16(0x3c8ea) = IO16(0x3c816);
    IO16(0x3c8fa) = IO16(0x3c818);
  }
  if (param_1 == 0x96) {
    IO16(0x3c8dc) = IO16(0x3c814);
    IO16(0x3c8ec) = IO16(0x3c816);
    IO16(0x3c8fc) = IO16(0x3c818);
  }
  if (param_1 == 0xaa) {
    IO16(0x3c8de) = IO16(0x3c814);
    IO16(0x3c8ee) = IO16(0x3c816);
    IO16(0x3c8fe) = IO16(0x3c818);
  }
  return;
}


/* @k10d read_word_from_table @ 0x000df262
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns a 16-bit value from a table at offset param_1*2 + 0x3e000.
 * summary:
 *   The function takes an integer index, multiplies it by 2, adds the constant base
 *   0x3e000, and dereferences the resulting address as an unsigned 16-bit value. It has no
 *   callees and performs no side effects. The base address 0x3e000 is likely within the ROM
 *   region (0x10000000..0x105fffff) if this is a relative offset, but the absolute address
 *   is not explicitly shown in the pseudocode.
 * @end */
uint16_t __attribute__((noinline, noipa)) afs_read_word_from_table(int param_1)

{
  return *(undefined2 *)(param_1 * 2 + 0x3e000);
}


/* @k10d write_halfword_to_array_000df26e @ 0x000df26e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes a 16-bit value into an array at an index scaled by 2.
 * summary:
 *   The function takes an index in param_1 and a 16-bit value in param_2. It calculates the
 *   byte offset as param_1 * 2 + 0x3e000 and stores param_2 at that location. No other
 *   operations or side effects are present.
 * @end */
void __attribute__((noinline, noipa)) afs_write_halfword_to_array(int param_1,uint16_t param_2)

{
  *(undefined2 *)(param_1 * 2 + 0x3e000) = param_2;
  return;
}


/* @k10d copy_two_shorts_to_globals_000df27a @ 0x000df27a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reads two 16-bit ae_values from an array indexed by param_1 and stores them into three
 *   global variables.
 * summary:
 *   The function computes an offset using param_1 * 2 and reads a short from 0x3d000 plus
 *   that offset, storing the result left-shifted by 8 into _DAT_0003c830. It then reads a
 *   short from 0x3d800 plus the same offset and stores that value (also shifted left by 8)
 *   into both _DAT_0003c834 and _DAT_0003c880. No other side effects or callees are
 *   present.
 * @end */
void __attribute__((noinline, noipa)) afs_copy_two_shorts_to_globals(int param_1)

{
  short *psVar1;
  
  IO32(0x3c830) = (int)*(short *)(param_1 * 2 + 0x3d000) << 8;
  psVar1 = (short *)(param_1 * 2 + 0x3d800);
  IO32(0x3c834) = (int)*psVar1 << 8;
  IO32(0x3c880) = (int)*psVar1 << 8;
  return;
}


/* @k10d set_three_word_state_from_index @ 0x000df2b6
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Writes a value derived from a table entry into three global 32-bit words based on a
 *   selector index.
 * summary:
 *   Reads a 16-bit value from a table at offset param_1*2+0x3d000, sign-extends it, and
 *   writes it (or its negation, or zero) into globals _DAT_0003c830, _DAT_0003c834, and
 *   _DAT_0003c880 according to param_2 (0-7). The pattern suggests setting a state or
 *   configuration triplet where the sign and which slots are active depend on the case. No
 *   callees are invoked; all effects are direct global writes.
 * @end */
void __attribute__((noinline, noipa)) afs_set_three_word_state_from_index(int param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = (int)*(short *)(param_1 * 2 + 0x3d000);
  switch(param_2) {
  case 0:
    IO32(0x3c830) = 0;
    IO32(0x3c834) = iVar1 << 8;
    IO32(0x3c880) = IO32(0x3c834);
    break;
  case 1:
    IO32(0x3c830) = iVar1 << 8;
    IO32(0x3c834) = IO32(0x3c830);
    IO32(0x3c880) = IO32(0x3c830);
    break;
  case 2:
    IO32(0x3c830) = iVar1 << 8;
    IO32(0x3c834) = 0;
    IO32(0x3c880) = 0;
    break;
  case 3:
    IO32(0x3c830) = iVar1 << 8;
    IO32(0x3c834) = iVar1 * -0x100;
    IO32(0x3c880) = IO32(0x3c834);
    break;
  case 4:
    IO32(0x3c830) = 0;
    IO32(0x3c834) = iVar1 * -0x100;
    IO32(0x3c880) = IO32(0x3c834);
    break;
  case 5:
    IO32(0x3c830) = iVar1 * -0x100;
    IO32(0x3c834) = IO32(0x3c830);
    IO32(0x3c880) = IO32(0x3c830);
    break;
  case 6:
    IO32(0x3c830) = iVar1 * -0x100;
    IO32(0x3c834) = 0;
    IO32(0x3c880) = 0;
    break;
  case 7:
    IO32(0x3c830) = iVar1 * -0x100;
    IO32(0x3c834) = iVar1 << 8;
    IO32(0x3c880) = IO32(0x3c834);
    break;
  default:
    break;
  }
  return;
}


/* @k10d read_short_from_table_000df364 @ 0x000df364
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the 16-bit value stored at an index-scaled offset in a fixed table.
 * summary:
 *   The function takes an index in param_1, multiplies it by 2, adds the base offset
 *   0x3d000, and dereferences the resulting address as a signed 16-bit value. It performs
 *   no other operations and has no callees. The base address 0x3d000 is a fixed offset,
 *   likely into a data table, but its specific contents are not determinable from this code
 *   alone.
 * @end */
int __attribute__((noinline, noipa)) afs_read_short_from_table_3(int param_1)

{
  return (int)*(short *)(param_1 * 2 + 0x3d000);
}


/* @k10d read_short_from_table_000df372 @ 0x000df372
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns the 16-bit value stored at an index-scaled offset into a fixed table.
 * summary:
 *   The function takes an index in param_1, multiplies it by 2, adds the base offset
 *   0x3d800, and dereferences the result as a signed short. It performs no other operations
 *   and has no callees. The base address 0x3d800 is a fixed offset whose contents are not
 *   identified by the available information.
 * @end */
int __attribute__((noinline, noipa)) afs_read_short_from_table_4(int param_1)

{
  return (int)*(short *)(param_1 * 2 + 0x3d800);
}


/* @k10d write_two_words_to_param_offset_000df380 @ 0x000df380
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes two 16-bit constants to memory at offsets 0x3d000 and 0x3d800 from a
 *   param_1-scaled base.
 * summary:
 *   The function takes param_1, doubles it, and uses it as a base address. It stores the
 *   16-bit value from _DAT_0003c810 at base + 0x3d000 and the 16-bit value from
 *   _DAT_0003c812 at base + 0x3d800. No other operations or side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) afs_write_two_words_to_param_offset(int param_1)

{
  *(undefined2 *)(param_1 * 2 + 0x3d000) = IO16(0x3c810);
  *(undefined2 *)(param_1 * 2 + 0x3d800) = IO16(0x3c812);
  return;
}


/* @k10d clamp_and_store_two_shorts_000df3aa @ 0x000df3aa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reads two 32-bit globals, clamps derived ae_values to a signed 15-bit range, and stores
 *   them as shorts at offsets 0x3d000 and 0x3d800 scaled by param_1.
 * summary:
 *   The function computes a value from _DAT_0003c830 by combining a right-shifted high byte
 *   with the full word, then right-shifts by 8 and clamps to [-0x7fff, 0x7fff]. It stores
 *   the result as a short at param_1*2 + 0x3d000. It repeats the same process for
 *   _DAT_0003c834, storing at param_1*2 + 0x3d800. No callees are invoked; the function
 *   only performs arithmetic and two memory writes.
 * @end */
void __attribute__((noinline, noipa)) afs_clamp_and_store_two_shorts(int param_1)

{
  int iVar1;
  
  iVar1 = (int)(((uint)(IO32(0x3c830) >> 7) >> 0x18) + IO32(0x3c830)) >> 8;
  if (0x7fff < iVar1) {
    iVar1 = 0x7fff;
  }
  if (iVar1 < -0x7fff) {
    iVar1 = -0x7fff;
  }
  *(short *)(param_1 * 2 + 0x3d000) = (short)iVar1;
  iVar1 = (int)(((uint)(IO32(0x3c834) >> 7) >> 0x18) + IO32(0x3c834)) >> 8;
  if (0x7fff < iVar1) {
    iVar1 = 0x7fff;
  }
  if (iVar1 < -0x7fff) {
    iVar1 = -0x7fff;
  }
  *(short *)(param_1 * 2 + 0x3d800) = (short)iVar1;
  return;
}


/* @k10d FUN_000df418 @ 0x000df418
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_update_status_and_dispatch_subcalls(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  IO8(0x3f362) = 4;
  IO8(0x3f363) = 0xe0;
  IO16(0x3c81a) = 0x180;
  IO16(0x3c81c) = 0x180;
  IO16(0x3c81e) = 0x180;
  afs_set_bit_1_and_5_in_three_flags();
  afs_dispatch_three_subcalls((int)IO16(0x3c81a),(int)IO16(0x3c81c),(int)IO16(0x3c81e));
  uVar4 = IO8(0x3f38c);
  uVar3 = IO8(0x3f38a);
  uVar2 = IO8(0x3f388);
  IO8(0x3f388) = 0x4e;
  IO8(0x3f38a) = 0x4e;
  IO8(0x3f38c) = 0x4e;
  afs_update_bitmask_and_notify_2();
  cc_wait_for_mode_flag_and_toggle(5);
  BITS8(0xa).b7 = 1;
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) != 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  afs_dispatch_three_subcalls(0,0,0);
  IO8(0x3f388) = uVar2;
  IO8(0x3f38a) = uVar3;
  IO8(0x3f38c) = uVar4;
  afs_update_bitmask_and_notify_2();
  return;
}


/* @k10d toggle_gpio_pin_4 @ 0x000df4e8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Sets a control byte and bit, waits for a status bit to toggle, then clears the bit and
 *   resets a counter.
 * summary:
 *   The function writes 4 to DAT_0003f362 and 0xe0 to DAT_0003f363, then sets three ae_values
 *   to 0x180. It calls set_bit_1_and_5_in_three_flags and dispatch_three_subcalls with
 *   negative ae_values, then cc_wait_for_mode_flag_and_toggle(5). It polls DAT_00000005 until bit 2 (value 4) is
 *   set, then waits until it is cleared. Finally, it clears bit 7 of DAT_0000000a and calls
 *   afs_dispatch_three_subcalls(0,0,0). The pattern suggests a hardware handshake or pin toggle
 *   operation.
 * @end */
void __attribute__((noinline, noipa)) afs_toggle_gpio_pin_4(void)

{
  byte bVar1;
  
  IO8(0x3f362) = 4;
  IO8(0x3f363) = 0xe0;
  IO16(0x3c81a) = 0x180;
  IO16(0x3c81c) = 0x180;
  IO16(0x3c81e) = 0x180;
  afs_set_bit_1_and_5_in_three_flags();
  afs_dispatch_three_subcalls((int)-IO16(0x3c81a),(int)-IO16(0x3c81c),(int)-IO16(0x3c81e));
  cc_wait_for_mode_flag_and_toggle(5);
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x80;
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) != 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  afs_dispatch_three_subcalls(0,0,0);
  return;
}


/* @k10d FUN_000df57e @ 0x000df57e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_accumulate_and_threshold_and_notify(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined1 uVar13;
  byte bVar14;
  
  uVar13 = IO8(0x3f38d);
  uVar12 = IO8(0x3f38c);
  uVar11 = IO8(0x3f38b);
  uVar10 = IO8(0x3f38a);
  uVar9 = IO8(0x3f389);
  uVar8 = IO8(0x3f388);
  uVar7 = IO16(0x3f37c);
  uVar6 = IO16(0x3f37a);
  uVar5 = IO16(0x3f378);
  uVar4 = IO16(0x3f372);
  uVar3 = IO16(0x3f370);
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  IO8(0x3f362) = 4;
  IO8(0x3f363) = 0xe0;
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b2 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x400).b0 = 0;
  BITS8(0x40a).b0 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  IO16(0x3f378) = 0x200;
  IO16(0x3f37a) = 0x200;
  IO16(0x3f37c) = 0x200;
  IO16(0x3f370) = 0x200;
  IO16(0x3f372) = 0x200;
  IO8(0x3f389) = 0x80;
  IO8(0x3f38b) = 0x80;
  IO8(0x3f38d) = 0x80;
  IO8(0x3f388) = 0x15;
  IO8(0x3f38a) = 0x15;
  IO8(0x3f38c) = 0x15;
  afs_call_three_times_with_constants();
  afs_update_bitmask_and_notify_2();
  afs_clear_bit7_and_notify();
  bVar14 = IO8(0x1);
  IO8(0x1) = bVar14 & 0xf7;
  bVar14 = IO8(0x1);
  IO8(0x1) = bVar14 & 0xef;
  bVar14 = 0;
  do {
    afs_accumulate_and_threshold_five_values();
    bVar14 = bVar14 + 1;
  } while (bVar14 < 5);
  BITS8(0xa).b7 = 1;
  bVar14 = IO8(0x5);
  while ((bVar14 & 4) == 0) {
    afs_accumulate_and_threshold_five_values();
    bVar14 = IO8(0x5);
  }
  bVar14 = IO8(0x5);
  while ((bVar14 & 4) != 0) {
    afs_accumulate_and_threshold_five_values();
    bVar14 = IO8(0x5);
  }
  IO16(0x3f370) = uVar3;
  IO16(0x3f372) = uVar4;
  IO16(0x3f378) = uVar5;
  IO16(0x3f37a) = uVar6;
  IO16(0x3f37c) = uVar7;
  IO8(0x3f388) = uVar8;
  IO8(0x3f389) = uVar9;
  IO8(0x3f38a) = uVar10;
  IO8(0x3f38b) = uVar11;
  IO8(0x3f38c) = uVar12;
  IO8(0x3f38d) = uVar13;
  afs_call_three_times_with_constants();
  afs_update_bitmask_and_notify_2();
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar14 = IO8(0xa);
  IO8(0xa) = bVar14 & 0x7f;
  return;
}


/* @k10d toggle_bit_in_global_flags @ 0x000df72e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Temporarily sets and clears specific bits in global flag registers while calling helper
 *   functions.
 * summary:
 *   The function saves the state of several global variables (DAT_0003f3xx, DAT_00000401,
 *   _DAT_00000001), modifies bits in DAT_00000400, DAT_0000040a, DAT_00000401, and
 *   _DAT_00000001, and sets ae_values in DAT_0003f3xx. It calls
 *   call_three_times_with_constants, FUN_000ddc7e, clear_bit7_and_notify, and loops calling
 *   accumulate_and_flag_five_values while waiting on bits in DAT_00000005. Finally, it
 *   restores the saved state of the modified globals.
 * @end */
void __attribute__((noinline, noipa)) afs_toggle_bit_in_global_flags(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined1 uVar13;
  byte bVar14;
  
  uVar13 = IO8(0x3f38d);
  uVar12 = IO8(0x3f38c);
  uVar11 = IO8(0x3f38b);
  uVar10 = IO8(0x3f38a);
  uVar9 = IO8(0x3f389);
  uVar8 = IO8(0x3f388);
  uVar7 = IO16(0x3f37c);
  uVar6 = IO16(0x3f37a);
  uVar5 = IO16(0x3f378);
  uVar4 = IO16(0x3f372);
  uVar3 = IO16(0x3f370);
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  IO8(0x3f362) = 4;
  IO8(0x3f363) = 0xe0;
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b2 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x400).b0 = 0;
  BITS8(0x40a).b0 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  IO16(0x3f378) = 0x200;
  IO16(0x3f37a) = 0x200;
  IO16(0x3f37c) = 0x200;
  IO16(0x3f370) = 0x200;
  IO16(0x3f372) = 0x200;
  IO8(0x3f389) = 0x80;
  IO8(0x3f38b) = 0x80;
  IO8(0x3f38d) = 0x80;
  IO8(0x3f388) = 0x15;
  IO8(0x3f38a) = 0x15;
  IO8(0x3f38c) = 0x15;
  afs_call_three_times_with_constants();
  afs_update_bitmask_and_notify_2();
  afs_clear_bit7_and_notify();
  bVar14 = IO8(0x1);
  IO8(0x1) = bVar14 & 0xf7;
  bVar14 = IO8(0x1);
  IO8(0x1) = bVar14 & 0xef;
  bVar14 = 0;
  do {
    afs_accumulate_and_flag_five_values();
    bVar14 = bVar14 + 1;
  } while (bVar14 < 5);
  BITS8(0xa).b7 = 1;
  bVar14 = IO8(0x5);
  while ((bVar14 & 4) == 0) {
    afs_accumulate_and_flag_five_values();
    bVar14 = IO8(0x5);
  }
  bVar14 = IO8(0x5);
  while ((bVar14 & 4) != 0) {
    afs_accumulate_and_flag_five_values();
    bVar14 = IO8(0x5);
  }
  IO16(0x3f370) = uVar3;
  IO16(0x3f372) = uVar4;
  IO16(0x3f378) = uVar5;
  IO16(0x3f37a) = uVar6;
  IO16(0x3f37c) = uVar7;
  IO8(0x3f388) = uVar8;
  IO8(0x3f389) = uVar9;
  IO8(0x3f38a) = uVar10;
  IO8(0x3f38b) = uVar11;
  IO8(0x3f38c) = uVar12;
  IO8(0x3f38d) = uVar13;
  afs_call_three_times_with_constants();
  afs_update_bitmask_and_notify_2();
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar14 = IO8(0xa);
  IO8(0xa) = bVar14 & 0x7f;
  return;
}


/* @k10d accumulate_and_threshold_five_values @ 0x000df8de
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Accumulates five ae_values over five iterations, applies a threshold check to each, and
 *   sets/clears corresponding bits in two global flags.
 * summary:
 *   The function loops five times, calling compute_position_deltas and adding five distinct
 *   DAT_0003c8xx globals to local accumulators. It then passes each accumulator to
 *   divide_two_integers with a constant 5. If any result exceeds 0x1c2, specific bits are
 *   set in DAT_00000004 and DAT_00000001. After calling cc_busy_wait_on_mode_flag(0x1ea), the
 *   same bits are cleared if the threshold condition still holds, followed by a final call
 *   to cc_busy_wait_on_mode_flag(0x154).
 * @end */
void __attribute__((noinline, noipa)) afs_accumulate_and_threshold_five_values(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  byte bVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short sStack_1c;
  short sStack_1a;
  
  sStack_1a = 0;
  sStack_1c = 0;
  iVar9 = 0;
  iVar8 = 0;
  iVar7 = 0;
  bVar6 = 0;
  do {
    afs_compute_position_deltas();
    sStack_1a = sStack_1a + IO16(0x3c814);
    sStack_1c = sStack_1c + IO16(0x3c816);
    iVar9 = (int)(short)((short)iVar9 + IO16(0x3c818));
    iVar8 = (int)(short)((short)iVar8 + IO16(0x3c810));
    iVar7 = (int)(short)((short)iVar7 + IO16(0x3c812));
    bVar6 = bVar6 + 1;
  } while (bVar6 < 5);
  sVar1 = divide_two_integers((int)sStack_1a,5);
  sVar2 = divide_two_integers((int)sStack_1c,5);
  sVar3 = divide_two_integers(iVar9,5);
  sVar4 = divide_two_integers(iVar8,5);
  sVar5 = divide_two_integers(iVar7,5);
  if (0x1c2 < sVar1) {
    bVar6 = IO8(0x4);
    IO8(0x4) = bVar6 | 0x10;
  }
  if (0x1c2 < sVar2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 1;
  }
  if (0x1c2 < sVar3) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 2;
  }
  if (0x1c2 < sVar4) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 8;
  }
  if (0x1c2 < sVar5) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 0x10;
  }
  cc_busy_wait_on_mode_flag(0x1ea);
  if (0x1c2 < sVar1) {
    bVar6 = IO8(0x4);
    IO8(0x4) = bVar6 & 0xef;
  }
  if (0x1c2 < sVar2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xfe;
  }
  if (0x1c2 < sVar3) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xfd;
  }
  if (0x1c2 < sVar4) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xf7;
  }
  if (0x1c2 < sVar5) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xef;
  }
  cc_busy_wait_on_mode_flag(0x154);
  return;
}


/* @k10d accumulate_and_flag_five_values @ 0x000dfa80
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Accumulates five 16-bit ae_values over five iterations, normalizes them, and sets/clears
 *   status bits based on thresholds.
 * summary:
 *   The function loops five times, calling compute_position_deltas and adding constants
 *   from DAT_0003c810-0003c818 into five local accumulators. It then passes each
 *   accumulator to divide_two_integers with a second argument of 5. If any result is less
 *   than -0x1c2, it sets a corresponding bit in DAT_00000001 or DAT_00000004, calls
 *   cc_busy_wait_on_mode_flag(0x1ea), clears those bits, and calls
 *   cc_busy_wait_on_mode_flag(0x154).
 * @end */
void __attribute__((noinline, noipa)) afs_accumulate_and_flag_five_values(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  byte bVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short sStack_1c;
  short sStack_1a;
  
  sStack_1a = 0;
  sStack_1c = 0;
  iVar9 = 0;
  iVar8 = 0;
  iVar7 = 0;
  bVar6 = 0;
  do {
    afs_compute_position_deltas();
    sStack_1a = sStack_1a + IO16(0x3c814);
    sStack_1c = sStack_1c + IO16(0x3c816);
    iVar9 = (int)(short)((short)iVar9 + IO16(0x3c818));
    iVar8 = (int)(short)((short)iVar8 + IO16(0x3c810));
    iVar7 = (int)(short)((short)iVar7 + IO16(0x3c812));
    bVar6 = bVar6 + 1;
  } while (bVar6 < 5);
  sVar1 = divide_two_integers((int)sStack_1a,5);
  sVar2 = divide_two_integers((int)sStack_1c,5);
  sVar3 = divide_two_integers(iVar9,5);
  sVar4 = divide_two_integers(iVar8,5);
  sVar5 = divide_two_integers(iVar7,5);
  if (sVar1 < -0x1c2) {
    bVar6 = IO8(0x4);
    IO8(0x4) = bVar6 | 0x10;
  }
  if (sVar2 < -0x1c2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 1;
  }
  if (sVar3 < -0x1c2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 2;
  }
  if (sVar4 < -0x1c2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 8;
  }
  if (sVar5 < -0x1c2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 0x10;
  }
  cc_busy_wait_on_mode_flag(0x1ea);
  if (sVar1 < -0x1c2) {
    bVar6 = IO8(0x4);
    IO8(0x4) = bVar6 & 0xef;
  }
  if (sVar2 < -0x1c2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xfe;
  }
  if (sVar3 < -0x1c2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xfd;
  }
  if (sVar4 < -0x1c2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xf7;
  }
  if (sVar5 < -0x1c2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xef;
  }
  cc_busy_wait_on_mode_flag(0x154);
  return;
}


/* @k10d wait_for_two_status_bits @ 0x000dfc42
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Polls a status register until two specific bits are set, saving and restoring a related
 *   value.
 * summary:
 *   The function saves the value of DAT_0003c215 into DAT_00000061. It then enters a busy-
 *   wait loop checking if bit 3 (0x8) of DAT_00000060 is set. After that bit is set, it
 *   updates DAT_00000061 with the value of DAT_0003c217 and busy-waits for bit 4 (0x10) of
 *   DAT_00000060 to be set. No other functions are called.
 * @end */
void __attribute__((noinline, noipa)) afs_wait_for_two_status_bits(void)

{
  byte bVar1;
  
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x61) = IO8(0x3c217);
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x3c217) = IO8(0x61);
  return;
}


/* @k10d dispatch_mode_transition_000dfc72 @ 0x000dfc72
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets state flags and dispatches to one of three handlers based on param_1.
 * summary:
 *   The function saves and restores state in DAT_00000400 and DAT_00000420. It sets several
 *   control bytes (DAT_00000060-67) and then branches on param_1: 0 calls FUN_000dfd2c, 1
 *   calls sync_16_byte_table, and 2 calls set_bit3_of_dat_0003c4bf. It also updates bit 6
 *   of DAT_00000009 based on DAT_0003c4da for modes 1 and 2.
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_mode_transition_3(int param_1,uint32_t param_2)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  
  if (param_1 == 0) {
    BITS8(0x409).b6 = 1;
    BITS8(0x9).b6 = 0;
    BITS8(0x409).b5 = 1;
    bVar1 = IO8(0x9);
    IO8(0x9) = bVar1 | 0x20;
  }
  uVar2 = IO8(0x400);
  uVar3 = IO8(0x420);
  IO8(0x67) = 0;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x11;
  IO8(0x60) = 4;
  BITS8(0x400).b0 = 1;
  BITS8(0x400).b1 = 1;
  BITS8(0x400).b2 = 1;
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    IO16(0x64) = 0x1f;
  }
  else {
    IO16(0x64) = 1;
  }
  IO8(0x420) = 6;
  BITS8(0x67).b1 = 1;
  if (param_1 == 0) {
    afs_read_ps_and_wait_for_status();
  }
  else if (param_1 == 1) {
    afs_sync_16_byte_table(param_2);
    if ((BITS8(0x3c4da).b7 == 0)) {
      bVar1 = IO8(0x9);
      IO8(0x9) = bVar1 & 0xbf;
    }
    else {
      bVar1 = IO8(0x9);
      IO8(0x9) = bVar1 | 0x40;
    }
  }
  else if (param_1 == 2) {
    afs_set_bit3_of_dat_0003c4bf(param_2);
    if ((BITS8(0x3c4da).b7 == 0)) {
      bVar1 = IO8(0x9);
      IO8(0x9) = bVar1 & 0xbf;
    }
    else {
      bVar1 = IO8(0x9);
      IO8(0x9) = bVar1 | 0x40;
    }
  }
  IO8(0x67) = 0;
  IO8(0x400) = uVar2;
  IO8(0x420) = uVar3;
  return;
}


/* @k10d FUN_000dfd2c @ 0x000dfd2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_read_ps_and_wait_for_status(void)

{
  byte bVar1;
  undefined4 uStack_14;
  uStack_14 = companion_read_ps();
  __DI();
  BITS8(0x0).b2 = 1;
  cc_busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x420);
  IO8(0x420) = bVar1 | 4;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 & 0xdf;
  cc_busy_wait_on_mode_flag(1);
  IO8(0x3c217) = 0x80;
  afs_wait_for_two_status_bits();
  cc_busy_wait_on_mode_flag(0x14);
  bVar1 = IO8(0x420);
  IO8(0x420) = bVar1 & 0xfb;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xfb;
  cc_busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0x20;
  companion_write_ps(uStack_14);
  return;
}


/* @k10d FUN_000dfd7e @ 0x000dfd7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_wait_for_status_and_update_bit(void)

{
  byte bVar1;
  
  BITS8(0x0).b2 = 1;
  cc_busy_wait_on_mode_flag(1);
  BITS8(0x420).b2 = 1;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 & 0xdf;
  cc_busy_wait_on_mode_flag(1);
  afs_wait_for_two_status_bits();
  return;
}


/* @k10d FUN_000dfda8 @ 0x000dfda8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_wait_for_status_and_update_bit_2(void)

{
  byte bVar1;
  
  afs_wait_for_two_status_bits();
  cc_busy_wait_on_mode_flag(0x14);
  BITS8(0x420).b2 = 0;
  BITS8(0x0).b2 = 0;
  cc_busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0x20;
  return;
}


/* @k10d sync_16_byte_table @ 0x000dfdd2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies 16 bytes from a source table to a destination buffer, optionally skipping
 *   unchanged entries.
 * summary:
 *   Iterates over 16 indices (0-15). For each index, it compares the byte at destination
 *   offset 0x3c4e0+index with the byte at source offset 0x3c4b0+index. If param_1 is 0, it
 *   only calls select_entry_and_apply and updates the destination if the ae_values differ. If
 *   param_1 is 1, it always calls select_entry_and_apply and updates the destination. The
 *   function appears to synchronize a 16-byte state block, possibly triggering a callback
 *   (select_entry_and_apply) for each byte processed.
 * @end */
void __attribute__((noinline, noipa)) afs_sync_16_byte_table(int param_1)

{
  uint uVar1;
  
  if (param_1 == 0) {
    uVar1 = 0;
    do {
      if (*(signed char *)(uVar1 + 0x3c4e0) != (&DAT_0003c4b0)[uVar1]) {
        afs_select_entry_and_apply(uVar1);
        *(undefined1 *)(uVar1 + 0x3c4e0) = (&DAT_0003c4b0)[uVar1];
      }
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 0x10);
  }
  else if (param_1 == 1) {
    uVar1 = 0;
    do {
      afs_select_entry_and_apply(uVar1);
      *(undefined1 *)(uVar1 + 0x3c4e0) = (&DAT_0003c4b0)[uVar1];
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 0x10);
  }
  return;
}


/* @k10d set_bit3_of_dat_0003c4bf @ 0x000dfe2e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets or clears bit 3 of DAT_0003c4bf based on param_1, then calls
 *   select_entry_and_apply and copies the value to DAT_0003c4ef.
 * summary:
 *   The function conditionally sets (param_1==0) or clears (param_1!=0) bit 3 (value 8) of
 *   the global DAT_0003c4bf. It then calls select_entry_and_apply with argument 0xf and
 *   stores the updated DAT_0003c4bf into DAT_0003c4ef. The roles of the two DAT globals and
 *   the callee are not determinable from the given information.
 * @end */
void __attribute__((noinline, noipa)) afs_set_bit3_of_dat_0003c4bf(int param_1)

{
  if (param_1 == 0) {
    IO8(0x3c4bf) = IO8(0x3c4bf) | 8;
  }
  else {
    IO8(0x3c4bf) = IO8(0x3c4bf) & 0xf7;
  }
  afs_select_entry_and_apply(0xf);
  IO8(0x3c4ef) = IO8(0x3c4bf);
  return;
}


/* @k10d select_entry_and_apply @ 0x000dfe60
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Selects an entry by index from two tables into a shared global, then calls two
 *   handlers.
 * summary:
 *   The function takes an index param_1 and loads a pointer from the table at 0x000fc560
 *   into global DAT_0003c217, then calls FUN_000dfd7e. It then loads a pointer from the
 *   table at 0x0003c4b0 into the same global DAT_0003c217 and calls FUN_000dfda8. The role
 *   of the tables and the two callees is unknown, so the specific domain (e.g., settings,
 *   menu) cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) afs_select_entry_and_apply(int param_1)

{
  undefined4 uStack_14;
  uStack_14 = companion_read_ps();
  __DI();
  IO8(0x3c217) = ((uint8_t *)&DAT_000fc560)[param_1];
  afs_wait_for_status_and_update_bit();
  IO8(0x3c217) = (&DAT_0003c4b0)[param_1];
  afs_wait_for_status_and_update_bit_2();
  companion_write_ps(uStack_14);
  return;
}


/* @k10d dispatch_state_transition_000dfe8e @ 0x000dfe8e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a state variable and branches to different handler sequences based on flag bits
 *   in DAT_0003c022 and DAT_0003c126.
 * summary:
 *   The function saves the current value of DAT_00000420, sets it to 6, and then executes
 *   one of two main branches depending on bit 0 of DAT_0003c022. Each branch clears
 *   specific bits in DAT_0003c023 and calls various subroutines (e.g.,
 *   lens_update_status_flags, lens_read_bytes_if_enabled, dispatch_key_event) based on the
 *   state of DAT_0003c126 and other flags. It restores DAT_00000420 from the saved value
 *   before returning.
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_state_transition_3(void)

{
  byte bVar1;
  int iVar2;
  
  IO8(0x3c042) = IO8(0x420);
  IO8(0x420) = 6;
  if ((BITS8(0x3c022).b0 == 0)) {
    BITS8(0x3c023).b4 = 0;
    iVar2 = lens_update_status_flags();
    if (((iVar2 != 0) || (IO16(0x3c126) == 4)) ||
       ((IO16(0x3c126) == 2 || ((IO16(0x3c126) == 0 || ((IO8(0x3c123) & 7) != 0)))))) {
      if (((BITS8(0x3f505).b6 != 0)) && (bVar1 = IO8(0x484), (bVar1 & 3) != 2)) {
        if ((BITS8(0x3c021).b7 != 0)) {
          bVar1 = IO8(0xd);
          IO8(0xd) = bVar1 | 1;
        }
        cc_busy_wait_on_mode_flag(0x14);
        pa_write_484_1();
        IO8(0x3c023) = IO8(0x3c023) | 0x10;
      }
      lens_update_state_machine_flags();
    }
    if ((IO16(0x3c126) & 0x80) == 0) {
      if (((IO16(0x3c126) & 0x20) == 0) || ((BITS8(0x3c128).b7 == 0))) {
        if (((IO16(0x3c126) & 0x2000) != 0) && ((BITS8(0x3c143).b6 != 0))) {
          lens_clear_flag_set_bit();
          lens_read_byte_1();
        }
      }
      else {
        lens_read_bytes_if_enabled(0x61,(volatile void *)&DAT_0003c12c,1);
        lens_check_set_state_flag();
        lens_check_two_flag_conditions();
      }
    }
    else {
      dispatch_key_event(0x71,(uint32_t)&DAT_0003c12d);
      lens_check_two_state_flags();
      lens_read_byte_2();
      lens_update_status_flag_bits();
    }
    if (((IO8(0x3c023) & 0x20) != 0) || ((BITS8(0x3c07e).b5 == 0))) {
      cc_clear_flags_when_condition_met();
    }
    if ((IO8(0x3c023) & 0x10) != 0) {
      if (((BITS8(0x3c021).b7 != 0)) && ((BITS8(0x3f50e).b1 != 0))) {
        bVar1 = IO8(0xd);
        IO8(0xd) = bVar1 & 0xfe;
      }
      IO8(0x484) = 0x78;
    }
  }
  else {
    IO8(0x3c023) = IO8(0x3c023) & 0xcf;
    if ((((BITS8(0x3ce01).b0 == 0)) || ((BITS8(0x3ce05).b0 != 0))) && ((BITS8(0x3ce06).b0 == 0))) {
      lens_dispatch_status_branch();
    }
    if ((IO16(0x3c126) & 0x80) == 0) {
      if (((IO16(0x3c126) & 0x2000) == 0) || ((BITS8(0x3c143).b6 == 0))) {
        if ((IO16(0x3c126) & 0x20) != 0) {
          lens_read_bytes_if_enabled(0x60,(volatile void *)&DAT_0003c12c,1);
          lens_check_set_state_flag();
          lens_check_two_flag_conditions();
        }
      }
      else {
        lens_clear_flag_set_bit();
        lens_read_byte_1();
      }
    }
    else {
      dispatch_key_event(0x70,(uint32_t)&DAT_0003c12d);
      lens_set_3c130_b4_2();
      lens_check_two_state_flags();
      lens_read_byte_2();
      lens_update_status_flag_bits();
    }
  }
  IO8(0x420) = IO8(0x3c042);
  return;
}

