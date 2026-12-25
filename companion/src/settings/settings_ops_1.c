/* settings_ops_1.c - Companion Settings Operations Part 1 (0xf200c..0xf3072)
 * Consolidated from 25 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d initialize_512_entry_table @ 0x000f200c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Initializes a 512-entry structure by calling setup functions and a per-entry
 *   initialization routine in a loop.
 * summary:
 *   The function calls several initialization routines (set_bit_1_and_5_in_three_flags,
 *   clear_state_block, etc.) and cc_wait_for_mode_flag_and_toggle(10). It then iterates 512 times (0x200),
 *   calling cc_wait_for_mode_flag_and_toggle(1), compute_position_deltas, and a toggling function
 *   afs_step_3d_offset_by_table(alternating between 0 and 1 for the first argument). It also
 *   calls clamp_and_flag_range_limits, call_two_unnamed_helpers, and per-entry initializers
 *   write_three_words_to_buffer_000f2100 and write_three_words_to_struct with the loop
 *   index. Finally, it calls afs_dispatch_three_subcalls(0,0,0).
 * @end */
void __attribute__((noinline, noipa)) initialize_512_entry_table(void)

{
  bool bVar1;
  ushort uVar2;
  
  bVar1 = false;
  afs_set_bit_1_and_5_in_three_flags();
  afs_clear_state_block();
  afs_clear_six_word_globals();
  afs_clear_tenth_global_words();
  cc_wait_for_mode_flag_and_toggle(10);
  uVar2 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (bVar1) {
      afs_step_3d_offset_by_table(1,0,0,0);
    }
    else {
      afs_step_3d_offset_by_table(0,0,0,0);
      bVar1 = true;
    }
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
    write_three_words_to_buffer((int)(short)uVar2);
    write_three_words_to_struct((int)(short)uVar2);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x200);
  afs_dispatch_three_subcalls(0,0,0);
  return;
}

/* @k10d swap_three_short_values @ 0x000f209c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads three 16-bit ae_values from offsets 0x3d000, 0x3d400, 0x3d800 in a buffer and swaps
 *   them with three global constants.
 * summary:
 *   The function takes a pointer (param_1), doubles it to get a byte offset, and performs
 *   three read-modify-write operations. For each of the three offsets (0x3d000, 0x3d400,
 *   0x3d800), it reads the current 16-bit value, shifts it left by 8 bits (zero-extending
 *   to 32 bits), stores it in a corresponding global variable (DAT_0003c830, DAT_0003c834,
 *   DAT_0003c880), and then writes a new 16-bit constant (DAT_0003c814, DAT_0003c816,
 *   DAT_0003c818) to that same memory location. The specific meaning of the buffer and the
 *   constants is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) swap_three_short_values(int param_1)

{
  param_1 = param_1 * 2;
  IO32(0x3c830) = (int)*(short *)(param_1 + 0x3d000) << 8;
  *(short *)(param_1 + 0x3d000) = IO16(0x3c814);
  IO32(0x3c834) = (int)*(short *)(param_1 + 0x3d400) << 8;
  *(short *)(param_1 + 0x3d400) = IO16(0x3c816);
  IO32(0x3c880) = (int)*(short *)(param_1 + 0x3d800) << 8;
  *(short *)(param_1 + 0x3d800) = IO16(0x3c818);
  return;
}

/* @k10d write_three_words_to_buffer_000f2100 @ 0x000f2100
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes three 16-bit constants from a source table into a destination buffer at fixed
 *   offsets.
 * summary:
 *   The function doubles the input pointer and writes three undefined2 ae_values from
 *   DAT_0003c814, DAT_0003c816, and DAT_0003c818 to offsets 0x3d000, 0x3d400, and 0x3d800
 *   relative to the scaled pointer. No callees are invoked. The role of the destination
 *   buffer and the constants is not determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) write_three_words_to_buffer(int param_1)

{
  param_1 = param_1 * 2;
  *(undefined2 *)(param_1 + 0x3d000) = IO16(0x3c814);
  *(undefined2 *)(param_1 + 0x3d400) = IO16(0x3c816);
  *(undefined2 *)(param_1 + 0x3d800) = IO16(0x3c818);
  return;
}

/* @k10d write_three_words_to_struct @ 0x000f213c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes three 16-bit constants from a global table into a struct at offsets 0x3dc00,
 *   0x3e000, and 0x3e400.
 * summary:
 *   The function takes a pointer (param_1), doubles it to compute a base address, and
 *   stores three specific 16-bit ae_values (_DAT_0003c81a, _DAT_0003c81c, _DAT_0003c81e) at
 *   fixed offsets within that structure. It has no callees and performs no other side
 *   effects. The role of the target structure and the meaning of the stored constants are
 *   not determinable from the provided code.
 * @end */
void __attribute__((noinline, noipa)) write_three_words_to_struct(int param_1)

{
  param_1 = param_1 * 2;
  *(undefined2 *)(param_1 + 0x3dc00) = IO16(0x3c81a);
  *(undefined2 *)(param_1 + 0x3e000) = IO16(0x3c81c);
  *(undefined2 *)(param_1 + 0x3e400) = IO16(0x3c81e);
  return;
}

/* @k10d read_short_from_table_000f2178 @ 0x000f2178
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the 16-bit value at index param_1 in a table located at 0x3d000.
 * summary:
 *   The function computes an address by doubling param_1 and adding the base 0x3d000, then
 *   dereferences it as a signed 16-bit integer and returns the result. It performs no other
 *   operations and has no callees. The base address 0x3d000 is not identified in the
 *   provided brief, so the specific data table is unknown.
 * @end */
int __attribute__((noinline, noipa)) read_short_from_table(int param_1)

{
  return (int)*(short *)(param_1 * 2 + 0x3d000);
}

/* @k10d read_short_from_table_000f2186 @ 0x000f2186
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the 16-bit value at an offset computed from param_1 times 2 plus a fixed base.
 * summary:
 *   The function takes an integer index, multiplies it by 2, adds the constant 0x3d400, and
 *   dereferences the result as a short. It has no callees and performs no side effects. The
 *   base address 0x3d400 is not identified in the provided brief, so the table's purpose is
 *   unknown.
 * @end */
int __attribute__((noinline, noipa)) read_short_from_table_1(int param_1)

{
  return (int)*(short *)(param_1 * 2 + 0x3d400);
}

/* @k10d read_short_from_table_000f2194 @ 0x000f2194
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns the 16-bit value at an offset computed from param_1 times 2 plus a fixed base.
 * summary:
 *   The function computes an address as param_1 * 2 + 0x3d800, dereferences it as a short,
 *   and returns the value. No callees are invoked and no side effects are visible. The base
 *   address 0x3d800 is not identified in the provided brief, so the table's purpose is
 *   unknown.
 * @end */
int __attribute__((noinline, noipa)) read_short_from_table_2(int param_1)

{
  return (int)*(short *)(param_1 * 2 + 0x3d800);
}

/* @k10d copy_two_shorts_to_globals_000f21a2 @ 0x000f21a2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads two 16-bit ae_values from an array indexed by param_1 and stores them into three
 *   global variables.
 * summary:
 *   The function computes an offset using param_1 * 2 and reads a short from 0x3d000 plus
 *   that offset, storing the result left-shifted by 8 into _DAT_0003c830. It then reads a
 *   short from 0x3d800 plus the same offset and stores it (also shifted left by 8) into
 *   both _DAT_0003c834 and _DAT_0003c880. No callees are invoked, and the role of the
 *   global variables is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) copy_two_shorts_to_globals(int param_1)

{
  short *psVar1;
  
  IO32(0x3c830) = (int)*(short *)(param_1 * 2 + 0x3d000) << 8;
  psVar1 = (short *)(param_1 * 2 + 0x3d800);
  IO32(0x3c834) = (int)*psVar1 << 8;
  IO32(0x3c880) = (int)*psVar1 << 8;
  return;
}

/* @k10d set_three_word_pattern @ 0x000f21de
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a value derived from a table entry into three global 32-bit words based on a 0-7
 *   selector.
 * summary:
 *   Reads a 16-bit value from a table indexed by param_1 (offset 0x3d000). Based on param_2
 *   (0-7), it sets three globals (_DAT_0003c830, _DAT_0003c834, _DAT_0003c880) to
 *   combinations of the value shifted left by 8, the value shifted left by 24 (or
 *   multiplied by -0x100), or zero. The specific pattern of which word gets which value
 *   varies by case.
 * @end */
void __attribute__((noinline, noipa)) set_three_word_pattern(int param_1,uint32_t param_2)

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

/* @k10d write_halfword_to_array_000f2298 @ 0x000f2298
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes a 16-bit value into an array at an index computed from param_1.
 * summary:
 *   The function stores the 16-bit value in param_2 into memory at the address (param_1 * 2
 *   + 0x3e000). It has no callees and performs a single memory write. The base address
 *   0x3e000 is an unknown global or static array.
 * @end */
void __attribute__((noinline, noipa)) write_halfword_to_array(int param_1,uint16_t param_2)

{
  *(undefined2 *)(param_1 * 2 + 0x3e000) = param_2;
  return;
}

/* @k10d write_two_words_to_param_offset_000f22a4 @ 0x000f22a4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes two 16-bit constants to memory at param_1*2+0x3d000 and param_1*2+0x3d800.
 * summary:
 *   The function takes a single integer parameter and uses it as an index to compute two
 *   memory addresses separated by 0x800 bytes. It stores the 16-bit ae_values from
 *   _DAT_0003c810 and _DAT_0003c812 at these computed locations. No other operations or
 *   side effects are visible in the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) write_two_words_to_param_offset(int param_1)

{
  *(undefined2 *)(param_1 * 2 + 0x3d000) = IO16(0x3c810);
  *(undefined2 *)(param_1 * 2 + 0x3d800) = IO16(0x3c812);
  return;
}

/* @k10d read_short_from_table_000f22ce @ 0x000f22ce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the 16-bit value at an offset computed from param_1 times 2 plus a fixed base.
 * summary:
 *   The function multiplies param_1 by 2, adds the constant 0x3d000, and dereferences the
 *   result as a short. It performs a simple table lookup with no side effects and no
 *   callees. The base address 0x3d000 is not identified in the provided brief.
 * @end */
int __attribute__((noinline, noipa)) read_short_from_table_3(int param_1)

{
  return (int)*(short *)(param_1 * 2 + 0x3d000);
}

/* @k10d read_short_from_table_000f22dc @ 0x000f22dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the 16-bit value at index param_1 in a table located at 0x3d800.
 * summary:
 *   The function computes an offset by doubling param_1 and adding it to the base address
 *   0x3d800, then dereferences the result as a signed 16-bit integer. It performs no other
 *   operations, has no callees, and does not modify any state. The base address 0x3d800 is
 *   not identified in the provided brief, so the specific data table is unknown.
 * @end */
int __attribute__((noinline, noipa)) read_short_from_table_4(int param_1)

{
  return (int)*(short *)(param_1 * 2 + 0x3d800);
}

/* @k10d clamp_and_store_two_values_000f22ea @ 0x000f22ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reads two 32-bit globals, clamps each to a signed 15-bit range, and stores them as
 *   16-bit ae_values at offsets derived from param_1.
 * summary:
 *   The function extracts a value from _DAT_0003c830 and _DAT_0003c834 using a bit-shift
 *   and add sequence, then clamps the result to the range [-0x7fff, 0x7fff]. It writes the
 *   first clamped value to *(short *)(param_1 * 2 + 0x3d000) and the second to *(short
 *   *)(param_1 * 2 + 0x3d800). No callees are invoked, and the specific meaning of the
 *   globals or the destination memory region is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) clamp_and_store_two_values(int param_1)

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

/* @k10d clamp_and_store_two_values_000f2358 @ 0x000f2358
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reads two 32-bit globals, clamps each to a signed 15-bit range, and stores them as
 *   16-bit ae_values at offsets derived from param_1.
 * summary:
 *   The function extracts a value from _DAT_0003c830 and _DAT_0003c834 using a bit-shift
 *   and add sequence, then clamps the result to the range [-0x7fff, 0x7fff]. It writes the
 *   first clamped value to *(short *)(param_1 * 2 + 0x3e400) and the second to *(short
 *   *)(param_1 * 2 + 0x3e800). No callees are invoked, and the specific meaning of the
 *   globals or the destination memory region is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) clamp_and_store_two_values_1(int param_1)

{
  int iVar1;
  
  iVar1 = (int)(((uint)(IO32(0x3c830) >> 7) >> 0x18) + IO32(0x3c830)) >> 8;
  if (0x7fff < iVar1) {
    iVar1 = 0x7fff;
  }
  if (iVar1 < -0x7fff) {
    iVar1 = -0x7fff;
  }
  *(short *)(param_1 * 2 + 0x3e400) = (short)iVar1;
  iVar1 = (int)(((uint)(IO32(0x3c834) >> 7) >> 0x18) + IO32(0x3c834)) >> 8;
  if (0x7fff < iVar1) {
    iVar1 = 0x7fff;
  }
  if (iVar1 < -0x7fff) {
    iVar1 = -0x7fff;
  }
  *(short *)(param_1 * 2 + 0x3e800) = (short)iVar1;
  return;
}

/* @k10d run_sequenced_delayed_initialization @ 0x000f23c6
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * purpose:
 *   Executes a fixed sequence of initialization calls interleaved with repeated timed delay
 *   loops and flag updates.
 * summary:
 *   The function saves two global bytes, calls a small set of setup routines, then performs
 *   multiple loops that call cc_wait_for_mode_flag_and_toggle(1) followed by one of several delay-like
 *   functions (update_global_state_flags, update_state_flags_and_status_byte,
 *   initialize_state_block, update_status_flags_and_counters_000de274) for fixed iteration
 *   counts. It also toggles bits in DAT_0003c214, DAT_00000002, and DAT_0003c804, sets
 *   DAT_0003c8c8 to 0/2, and runs a second loop calling a group of functions
 *   (compute_position_deltas, FUN_000dbc14, clamp_accumulated_values,
 *   update_two_offset_values, call_two_unnamed_helpers) plus
 *   write_two_halfwords_to_array/write_three_words_to_buffer_000f2100 with an incrementing
 *   index. Finally it restores the saved bytes and clears some flags.
 * @end */
void __attribute__((noinline, noipa)) run_sequenced_delayed_initialization(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  short sVar5;
  int iVar4;
  
  uVar3 = IO8(0x3f3b1);
  uVar2 = IO8(0x3f3b0);
  afs_clear_state_block();
  afs_clear_six_word_globals();
  afs_clear_tenth_global_words();
  afs_set_bit7_and_notify();
  BITS8(0x3c214).b0 = 1;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 1;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 2;
  run_timed_polling_loop();
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_update_global_state_flags(1000);
    sVar5 = sVar5 + 1;
  } while (sVar5 < 200);
  IO8(0x3c8c8) = 0;
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_update_state_flags_and_status_byte(1000);
    sVar5 = sVar5 + 1;
  } while (sVar5 < 500);
  IO8(0x3c8c8) = 2;
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_update_state_flags_and_status_byte(1000);
    sVar5 = sVar5 + 1;
  } while (sVar5 < 2000);
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_initialize_state_block(1000);
    sVar5 = sVar5 + 1;
  } while (sVar5 < 100);
  IO8(0x3f3b0) = 0;
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_update_status_flags_and_counters(1000);
    sVar5 = sVar5 + 1;
  } while (sVar5 < 0x78);
  BITS8(0x3c804).b2 = 1;
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    afs_update_pid_loops_and_store();
    afs_clamp_accumulated_values();
    afs_update_two_offset_values();
    afs_call_two_unnamed_helpers();
    sVar5 = sVar5 + 1;
  } while (sVar5 < 1000);
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xfe;
  iVar4 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    afs_update_pid_loops_and_store();
    afs_clamp_accumulated_values();
    afs_update_two_offset_values();
    afs_call_two_unnamed_helpers();
    write_two_halfwords_to_array(iVar4);
    write_three_words_to_buffer(iVar4);
    iVar4 = (int)(short)((short)iVar4 + 1);
  } while (iVar4 < 0x7d);
  BITS8(0x3c804).b2 = 0;
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_update_global_state_flags(1000);
    sVar5 = sVar5 + 1;
  } while (sVar5 < 200);
  wait_for_status_flag();
  BITS8(0x3c214).b0 = 0;
  IO8(0x3c8c8) = 0;
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_update_state_flags_and_status_byte(1000);
    sVar5 = sVar5 + 1;
  } while (sVar5 < 500);
  IO8(0x3f3b0) = uVar2;
  IO8(0x3f3b1) = uVar3;
  return;
}

/* @k10d write_two_halfwords_to_array @ 0x000f2594
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes two 16-bit constants from DAT_0003c810 into an array indexed by param_1.
 * summary:
 *   The function stores the 16-bit value at DAT_0003c810 to offset 0x3dc00 and the value at
 *   DAT_0003c812 to offset 0x3e000, both relative to a base address computed as param_1 *
 *   2. No other operations or side effects are present. The role of the target memory
 *   region and the constants is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) write_two_halfwords_to_array(int param_1)

{
  *(undefined2 *)(param_1 * 2 + 0x3dc00) = IO16(0x3c810);
  *(undefined2 *)(param_1 * 2 + 0x3e000) = IO16(0x3c812);
  return;
}

/* @k10d FUN_000f25be @ 0x000f25be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) run_sequenced_state_initialization(void)

{
  short sVar2;
  int iVar1;
  
  afs_clear_state_block();
  afs_clear_six_word_globals();
  afs_clear_tenth_global_words();
  afs_set_bit7_and_notify();
  IO8(0x3c8c8) = 0;
  sVar2 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_update_state_flags_and_status_byte(1000);
    sVar2 = sVar2 + 1;
  } while (sVar2 < 500);
  IO8(0x3c8c8) = 2;
  sVar2 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_update_state_flags_and_status_byte(1000);
    sVar2 = sVar2 + 1;
  } while (sVar2 < 2000);
  iVar1 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    afs_update_pid_loops_and_store();
    clamp_and_store_two_shorts(iVar1);
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 1000);
  IO8(0x3c8c8) = 0;
  sVar2 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_update_state_flags_and_status_byte(1000);
    sVar2 = sVar2 + 1;
  } while (sVar2 < 500);
  return;
}

/* @k10d clamp_and_store_two_shorts_000f2676 @ 0x000f2676
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clamps two 16-bit ae_values to [-32767, 32767] and stores them at offsets 0x3d000 and
 *   0x3d800 relative to param_1*2.
 * summary:
 *   Reads globals _DAT_0003c820 and _DAT_0003c824, clamps each to the signed 16-bit range,
 *   and writes the results as shorts to memory locations param_1*2+0x3d000 and
 *   param_1*2+0x3d800. No callees are invoked. The target memory region is not identified
 *   in the brief, so the semantic role of the stored ae_values is unknown.
 * @end */
void __attribute__((noinline, noipa)) clamp_and_store_two_shorts(int param_1)

{
  int iVar1;
  
  iVar1 = IO32(0x3c820);
  if (0x7fff < IO32(0x3c820)) {
    iVar1 = 0x7fff;
  }
  if (iVar1 < -0x7fff) {
    iVar1 = -0x7fff;
  }
  *(short *)(param_1 * 2 + 0x3d000) = (short)iVar1;
  iVar1 = IO32(0x3c824);
  if (0x7fff < IO32(0x3c824)) {
    iVar1 = 0x7fff;
  }
  if (iVar1 < -0x7fff) {
    iVar1 = -0x7fff;
  }
  *(short *)(param_1 * 2 + 0x3d800) = (short)iVar1;
  return;
}

/* @k10d wait_and_write_byte_000f2912 @ 0x000f2912
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Waits for a status flag, writes a byte to a data register, then waits for a second
 *   status flag.
 * summary:
 *   The function first stores the value of DAT_00000061 into DAT_0003c215. It then busy-
 *   waits until bit 3 (value 8) of DAT_00000060 is set. Next, it writes the input parameter
 *   param_1 into DAT_00000061 and busy-waits until bit 4 (value 0x10) of DAT_00000060 is
 *   set. Finally, it returns param_1. The pattern suggests a simple synchronous I/O or
 *   handshake operation using two status bits and a data register.
 * @end */
uint8_t __attribute__((noinline, noipa)) wait_and_write_byte(uint8_t param_1)

{
  byte bVar1;
  undefined1 uVar2;
  
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x61) = param_1;
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  uVar2 = IO8(0x61);
  return uVar2;
}

/* @k10d check_and_update_status_flags @ 0x000f2a2c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks two specific bits in status registers and, if set, executes a sequence of
 *   hardware operations and updates a result byte.
 * summary:
 *   The function first checks if bit 5 of DAT_0003c126 and bit 6 of DAT_0003c143 are set.
 *   If both conditions are met, it calls a series of functions
 *   (write_masked_field_and_call_two_routines, busy_wait_on_mode_flag, etc.) with various
 *   parameters, likely configuring or triggering hardware components. It then reads ae_values
 *   from DAT_0003c100 and DAT_0003c10f, processes them via lens_subtract_popcount, and sets
 *   DAT_0003c122 to 0x11 if the results are non-zero. Finally, it sets bit 6 of
 *   DAT_0003c143 and returns the value of DAT_0003c122. The function also preserves the
 *   value of DAT_00000420 across the operation.
 * @end */
uint8_t __attribute__((noinline, noipa)) check_and_update_status_flags(void)

{
  undefined1 uVar1;
  byte bVar2;
  int iVar3;
  undefined4 uStack_18;
  
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    uStack_18 = companion_read_ps();
    __DI();
    uVar1 = IO8(0x420);
    write_masked_field_and_call_two_routines(7,IO8(0x3c008) | 0xc);
    write_masked_field_and_call_two_routines(0x17,0xf0);
    bVar2 = IO8(0x484);
    if ((bVar2 & 3) == 2) {
      cc_busy_wait_on_mode_flag(0x41);
    }
    pa_read_3c012(8);
    write_masked_field_and_call_two_routines(0x17,0xe0);
    cc_busy_wait_on_mode_flag(0x14);
    update_ram_byte_bits(0x1f);
    write_ram_config_bytes();
    cc_call_subroutine_with_0x1e();
    lens_fill_buffer_repeated_byte((volatile void *)&DAT_0003c100,0x20);
    lens_fill_buffer_repeated_byte((volatile void *)&DAT_0003c140,8);
    iVar3 = lens_subtract_popcount(IO8(0x3c100) >> 3,2);
    if ((iVar3 != 0) || (iVar3 = lens_subtract_popcount(IO8(0x3c10f) & 7,2), iVar3 != 0)) {
      IO8(0x3c122) = 0x11;
    }
    configure_two_parameter_state(1,0);
    IO8(0x3c143) = IO8(0x3c143) | 0x40;
    IO8(0x420) = uVar1;
    companion_write_ps(uStack_18);
  }
  return IO8(0x3c122);
}

/* @k10d poll_keypad_with_retry @ 0x000f2d5c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Checks two status flags, then polls a key input routine up to three times, writing the
 *   result to a global byte.
 * summary:
 *   The function first checks bits 0x20 and 0x40 in DAT_0003c126 and DAT_0003c143. If both
 *   are set, it calls FUN_000f3072, then enters a loop (max 3 iterations) that clears
 *   DAT_0003c122, sets bit 1 of bRam00000000, and calls lens_wait_and_write_byte with
 *   param_1 and param_2 to read key data. If DAT_0003c122 equals 0x08 (backspace), it calls
 *   configure_two_parameter_state and busy_wait_on_mode_flag, decrementing the retry
 *   counter; otherwise it exits the loop. Finally it calls clear_bit_and_set_flag and
 *   returns the value in DAT_0003c122.
 * @end */
signed char __attribute__((noinline, noipa)) poll_keypad_with_retry(byte param_1,uint8_t param_2)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  undefined4 uStack_28;
  undefined1 uStack_21;
  
  bVar2 = false;
  iVar4 = 0;
  iVar3 = 3;
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    bVar2 = true;
  }
  if (bVar2) {
    uStack_28 = companion_read_ps();
    __DI();
    uStack_21 = IO8(0x420);
    update_status_flags_and_counters_a();
    do {
      IO8(0x3c122) = '\0';
      BITS8(0x0).b1 = 1;
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 & 0xf7;
      if ((param_1 & 0xf0) == 0x80) {
        iVar4 = lens_poll_flags_and_return_state(5);
      }
      if (iVar4 == 0) {
        lens_wait_and_write_byte(param_1);
        lens_wait_and_write_byte(param_2);
        if ((param_1 & 0xf0) == 0x80) {
          iVar4 = lens_write_3c122_2(200);
        }
      }
      if (IO8(0x3c122) == '\b') {
        configure_two_parameter_state(0,1);
        configure_two_parameter_state(1,1);
        iVar3 = iVar3 + -1;
        cc_busy_wait_on_mode_flag(0x14);
      }
      else {
        iVar3 = 0;
      }
    } while (iVar3 != 0);
    clear_bit_and_set_flag();
    IO8(0x420) = uStack_21;
    companion_write_ps(uStack_28);
  }
  return IO8(0x3c122);
}

/* @k10d poll_input_and_fill_buffer @ 0x000f2e1c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls an input source and copies the resulting bytes into a caller-provided buffer.
 * summary:
 *   The function checks two status bits in DAT_0003c126 and DAT_0003c143 to determine if an
 *   input event is ready. If ready, it initializes state, waits for data via
 *   lens_fn_0e1d48, and then loops to read bytes using
 *   wait_for_flag_and_return_state, storing them into the buffer pointed to by param_3
 *   until param_4 bytes are read. It returns the last status byte read from DAT_0003c122.
 * @end */
signed char __attribute__((noinline, noipa)) poll_input_and_fill_buffer(byte param_1,uint8_t param_2,volatile uint8_t *param_3,short param_4)

{
  byte bVar1;
  bool bVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  undefined4 uStack_2c;
  uint uStack_28;
  undefined1 uStack_21;
  
  bVar2 = false;
  iVar4 = 0;
  iVar5 = 3;
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    bVar2 = true;
  }
  if (bVar2) {
    uStack_2c = companion_read_ps();
    __DI();
    uStack_21 = IO8(0x420);
    update_status_flags_and_counters_a();
    do {
      IO8(0x3c122) = '\0';
      BITS8(0x0).b1 = 1;
      BITS8(0x0).b3 = 0;
      uStack_28 = param_1 & 0xf0;
      if (uStack_28 == 0x80) {
        iVar4 = lens_poll_flags_and_return_state(5);
      }
      if (iVar4 == 0) {
        lens_wait_and_write_byte((signed char)param_1);
        lens_wait_and_write_byte(param_2);
        bVar1 = IO8(0x0);
        IO8(0x0) = bVar1 | 8;
        if (uStack_28 == 0x80) {
          iVar4 = lens_write_3c122_2(200);
        }
        else {
          cc_busy_wait_on_mode_flag(0x5a);
        }
        if (iVar4 == 0) {
          do {
            uVar3 = wait_for_flag_and_return_state();
            *param_3 = uVar3;
            param_3 = param_3 + 1;
            param_4 = param_4 + -1;
          } while (param_4 != 0);
        }
      }
      if (IO8(0x3c122) == '\b') {
        configure_two_parameter_state(0,1);
        configure_two_parameter_state(1,1);
        iVar5 = iVar5 + -1;
        cc_busy_wait_on_mode_flag(0x14);
      }
      else {
        iVar5 = 0;
      }
    } while (iVar5 != 0);
    clear_bit_and_set_flag();
    IO8(0x420) = uStack_21;
    companion_write_ps(uStack_2c);
  }
  return IO8(0x3c122);
}

/* @k10d send_two_byte_command_with_payload @ 0x000f2f14
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Sends a two-byte command followed by a payload buffer to a peripheral, with retry logic
 *   and status checks.
 * summary:
 *   The function checks two status bits in DAT_0003c126 and DAT_0003c143 to determine if a
 *   communication channel is ready. If ready, it enters a retry loop (up to 3 attempts)
 *   where it sends param_1 and param_2 as a command pair via lens_wait_and_write_byte,
 *   then transmits the buffer pointed to by param_3 (length param_4) byte-by-byte via
 *   update_state_and_wait_flag. It handles specific command codes (0x80, 0xa9/0xa2) with
 *   different timing or follow-up calls. The function returns the value of DAT_0003c122,
 *   which appears to be a status or response byte.
 * @end */
signed char __attribute__((noinline, noipa)) send_two_byte_command_with_payload(uint param_1,short param_2,volatile uint8_t *param_3,short param_4)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  undefined4 uStack_2c;
  uint uStack_28;
  int iStack_24;
  undefined1 uStack_1d;
  
  bVar2 = false;
  iVar3 = 0;
  iStack_24 = 3;
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    bVar2 = true;
  }
  if (bVar2) {
    uStack_2c = companion_read_ps();
    __DI();
    uStack_1d = IO8(0x420);
    update_status_flags_and_counters_a();
    do {
      IO8(0x3c122) = '\0';
      BITS8(0x0).b1 = 1;
      BITS8(0x0).b3 = 0;
      uStack_28 = param_1 & 0xf0;
      if (uStack_28 == 0x80) {
        iVar3 = lens_poll_flags_and_return_state(5);
      }
      if (iVar3 == 0) {
        lens_wait_and_write_byte(param_1 & 0xff);
        lens_wait_and_write_byte((signed char)param_2);
        bVar1 = IO8(0x0);
        IO8(0x0) = bVar1 & 0xf7;
        if (uStack_28 == 0x80) {
          iVar3 = lens_write_3c122_2(200);
        }
        else if ((param_1 == 0xa9) && (param_2 == 0xa2)) {
          cc_wait_for_mode_flag_and_toggle(500);
        }
        else {
          cc_busy_wait_on_mode_flag(0x5a);
        }
        if (iVar3 == 0) {
          do {
            update_state_and_wait_flag(*param_3);
            param_3 = param_3 + 1;
            param_4 = param_4 + -1;
            if ((param_1 == 0xa9) && (param_2 == 0xa2)) {
              cc_busy_wait_on_mode_flag(0xfa);
            }
          } while (param_4 != 0);
        }
      }
      if (IO8(0x3c122) == '\b') {
        configure_two_parameter_state(0,1);
        configure_two_parameter_state(1,1);
        iStack_24 = iStack_24 + -1;
        cc_busy_wait_on_mode_flag(0x14);
      }
      else {
        iStack_24 = 0;
      }
    } while (iStack_24 != 0);
    clear_bit_and_set_flag();
    IO8(0x420) = uStack_1d;
    companion_write_ps(uStack_2c);
  }
  return IO8(0x3c122);
}

/* @k10d FUN_000f3072 @ 0x000f3072
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) update_status_flags_and_counters_a(void)

{
  byte bVar1;
  
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) | 0xc);
  BITS8(0x403).b4 = 0;
  BITS8(0x503).b4 = 1;
  write_masked_field_and_call_two_routines(0x17,0xf0);
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    cc_busy_wait_on_mode_flag(0x41);
  }
  pa_read_3c012(8);
  write_masked_field_and_call_two_routines(0x17,0xe0);
  cc_busy_wait_on_mode_flag(0x14);
  write_masked_field_and_call_two_routines(0x17,0xf0);
  update_ram_byte_bits(0x1f);
  write_ram_config_bytes();
  return;
}

/* @k10d read_halfword_from_table @ 0x000f228c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the 16-bit value at an offset computed as param_1 * 2 + 0x3e000.
 * summary:
 *   The function takes an integer index, multiplies it by 2, adds the base offset 0x3e000,
 *   and dereferences the resulting address as an undefined2 (16-bit) value. It performs no
 *   other operations, has no callees, and does not modify any state. The base address
 *   0x3e000 is not identified in the provided brief, so the specific data table or
 *   structure being accessed is unknown.
 * @end */
uint16_t __attribute__((noinline, noipa)) set_read_halfword_from_table(int param_1)

{
  return *(undefined2 *)(param_1 * 2 + 0x3e000);
}
