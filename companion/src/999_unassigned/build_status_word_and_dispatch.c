/* @k10d build_status_word_and_dispatch @ 0x000db11a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Constructs a status word from global flags and calls a sequence of handler functions.
 * summary:
 *   The function reads DAT_0003c493 to determine if it is 8 or 10, setting bits in a local
 *   status word. It also checks DAT_0003c396 and DAT_0003f3e1 to set additional bits and
 *   potentially call set_two_byte_state_flags and
 *   update_status_flags_and_counters_000de274. It stores the constructed status word to the
 *   stack and calls FUN_000db218, busy_wait_on_mode_flag, and set_ram_flag_bits, with
 *   conditional second calls to busy_wait_on_mode_flag and set_ram_flag_bits if the initial
 *   condition was met.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void build_status_word_and_dispatch(void)

{
  uint32_t frm_ffec[16];   /* stock frame slot (Ghidra: stack0xffffffec), reached only through the pointer below */
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  
  puVar3 = ((uint8_t *)frm_ffec + 32);
  uVar2 = 0;
  uVar1 = clamp_and_scale_value_000c4a26(1);
  if ((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\n')) {
    uVar2 = clamp_and_scale_value_000c4a26(2);
  }
  if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
    IO8(0xdb) = 0x11;
    IO16(0x3c262) = IO16(0xd8);
    set_two_byte_state_flags();
    update_status_flags_and_counters_000de274(IO16(0x3c262));
  }
  puVar4 = (undefined4 *)(puVar3 + -4);
  uVar5 = companion_read_ps();
  *(undefined4 *)(puVar3 + -4) = uVar5;
  __DI();
  FUN_000db218();
  busy_wait_on_mode_flag(uVar1);
  set_ram_flag_bits();
  if ((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\n')) {
    busy_wait_on_mode_flag(uVar2);
    set_ram_flag_bits();
  }
  companion_write_ps(*puVar4);
  return;
}
