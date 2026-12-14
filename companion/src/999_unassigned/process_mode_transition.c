/* @k10d process_mode_transition @ 0x000e7714
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Handles state changes based on a mode parameter, updating flags and calling
 *   initialization routines.
 * summary:
 *   The function checks a status flag in DAT_0003c00e. If bit 6 is clear, it performs a
 *   full initialization sequence involving multiple flag updates and calls to
 *   write_byte_to_ram_and_call_two_routines and write_masked_field_and_call_two_routines.
 *   If bit 6 is set, it compares the lower nibble of DAT_0003c00e with param_1 and updates
 *   state if they differ. It returns 0, 1, or 2 indicating the action taken.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t process_mode_transition(uint param_1)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((IO16(0x3c00e) & 0x40) == 0) {
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x40;
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x30;
    write_byte_to_ram_and_call_two_routines(9,0);
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x80;
    bVar1 = IO8(0x40c);
    IO8(0x40c) = bVar1 & 0xe1;
    IO8(0x42c) = 0x1e;
    bVar1 = IO8(0x484);
    if ((bVar1 & 3) == 2) {
      IO8(0xac) = 0xb;
    }
    else {
      IO8(0xac) = 8;
    }
    bVar1 = IO8(0x405);
    IO8(0x405) = bVar1 & 0x7f;
    bVar1 = IO8(0x402);
    IO8(0x402) = bVar1 & 0xef;
    write_masked_field_and_call_two_routines(0xc,IO8(0x3c00d) | 4);
    bVar1 = IO8(0xa);
    if ((bVar1 & 8) == 0) {
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 | 8;
    }
    write_byte_to_ram_and_call_two_routines(0xd,0x289);
    write_masked_field_and_call_two_routines(0x1d,0x2c0);
    bVar1 = IO8(0xb);
    IO8(0xb) = bVar1 | 8;
    IO8(0xac) = 0xb;
    if ((IO8(0x3c021) & 0x80) != 0) {
      bVar1 = IO8(0xd);
      IO8(0xd) = bVar1 | 1;
    }
    busy_wait_on_mode_flag(0x14);
    infinite_loop_000e79ec();
    write_masked_field_and_call_two_routines(0xd,param_1);
    call_subroutine_with_arg_5();
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0x8f;
    set_flags_and_call_helpers();
    initialize_subsystem_once();
    uVar2 = 2;
  }
  else if ((IO16(0x3c00e) & 0xf) != param_1) {
    write_masked_field_and_call_two_routines(0xd,(uint)(IO16(0x3c00e) & 0x10) | param_1 & 0xffff);
    uVar2 = 1;
  }
  return uVar2;
}
