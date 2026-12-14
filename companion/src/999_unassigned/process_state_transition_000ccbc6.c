/* @k10d process_state_transition_000ccbc6 @ 0x000ccbc6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates state flags and calls a sequence of handlers based on the value of DAT_0003c128
 *   and param_1.
 * summary:
 *   The function checks bit 6 of DAT_0003c128. If clear, it restores saved state from
 *   DAT_0003ce02/10, and if param_1 is non-zero, it modifies bits in DAT_0003ce02, stores
 *   param_1 to _DAT_0003ce32, and calls a series of functions (clear_bits_and_shift_global,
 *   update_state_flags_and_offset, FUN_000cc4cc, update_state_counters, FUN_000cc5a8,
 *   FUN_000cc938, clear_bit1_of_dat_0003ce01) while polling DAT_0003ce01 and DAT_0000005f.
 *   If bit 6 is set, it calls check_flag_and_call_subroutine_000f6eac and loops calling
 *   check_and_update_byte_flag and check_status_and_return_code until a condition is met,
 *   then clears bit 1 of DAT_0003ce01.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_state_transition_000ccbc6(int param_1)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  int iVar4;
  
  uVar3 = IO8(0x3ce10);
  bVar2 = IO8(0x3ce02);
  if ((IO8(0x3c128) & 0x40) == 0) {
    IO8(0x3ce02) = bVar2;
    IO8(0x3ce10) = uVar3;
    if (param_1 != 0) {
      IO8(0x3ce02) = (byte)((((IO8(0x3ce02) & 0x3f) >> 4 ^ 0xffffffff) & 3) << 2) |
                     IO8(0x3ce02) & 0xf3;
      clear_bits_and_shift_global();
      IO16(0x3ce32) = (undefined2)param_1;
      update_state_flags_and_offset(param_1);
      FUN_000cc4cc();
      iVar4 = update_state_counters();
      if (iVar4 == 0) {
        FUN_000cc5a8();
      }
      FUN_000cc938();
      if ((IO8(0x3ce01) & 1) != 0) {
        bVar1 = IO8(0x5f);
        while (((bVar1 & 4) == 0 && ((IO8(0x3ce01) & 1) != 0))) {
          bVar1 = IO8(0x5f);
        }
      }
      clear_bit1_of_dat_0003ce01();
      IO16(0x3cc6a) = 0;
      if (((IO8(0x3ce00) & 0x40) != 0) && (IO8(0x3ce10) = uVar3, (IO8(0x3ce04) & 8) != 0)) {
        IO8(0x3ce01) = IO8(0x3ce01) & 0xf7;
        IO8(0x3ce02) = bVar2;
      }
    }
  }
  else {
    check_flag_and_call_subroutine_000f6eac();
    do {
      if ((IO8(0x3c122) == '\b') || (IO8(0x3c122) == '\t')) break;
      check_and_update_byte_flag();
      iVar4 = check_status_and_return_code();
    } while (iVar4 != 7);
    IO8(0x3ce01) = IO8(0x3ce01) & 0xf7;
  }
  return;
}
