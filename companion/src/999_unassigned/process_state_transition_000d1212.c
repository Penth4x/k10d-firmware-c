/* @k10d process_state_transition_000d1212 @ 0x000d1212
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a state machine based on flags in DAT_0003ce05 and DAT_0003ce01 to trigger
 *   specific subroutines.
 * summary:
 *   The function checks multiple bit flags in global variables to determine the current
 *   state. Depending on the flags, it calls various subroutines like
 *   update_state_flags_and_offset, FUN_000d184e, or FUN_000d19f0, and updates other global
 *   state variables. It returns a small integer (0, 1, 3, or 8) indicating the outcome or
 *   next state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint8_t process_state_transition_000d1212(void)

{
  byte bVar1;
  undefined1 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  uVar2 = 8;
  IO16(0x3ce38) = 0;
  iVar6 = compute_state_index_value();
  if ((-1 < iVar6) && ((IO8(0x3ce05) & 0x40) == 0)) {
    IO16(0x3ce1a) = IO16(0x3ce1c);
    if ((IO8(0x3ce05) & 2) == 0) {
      update_state_flags_and_offset(0xffff);
      FUN_000d184e();
    }
    if ((IO8(0x3ce01) & 1) != 0) {
      while ((IO8(0x3ce05) & 0x10) != 0) {
        process_state_transition_000f71a6();
        if ((IO8(0x3ce01) & 1) == 0) {
          return 8;
        }
      }
      iVar6 = check_two_flag_bits_000ce7a6();
      if (((iVar6 != 0) || (bVar1 = IO8(0x5), (bVar1 & 4) != 0)) ||
         (((IO8(0x3ce06) & 0x20) == 0 &&
          ((((IO8(0x3f282) & 8) != 0 || ((IO8(0x3ce08) & 8) == 0)) || (IO8(0x3ce2f) != '\0')))))) {
        IO16(0x3ce24) = IO16(0x3ce30);
        FUN_000f7094();
        IO8(0x3ce02) = IO8(0x3ce02) & 0x7f;
        IO8(0x3ce06) = IO8(0x3ce06) | 2;
        iVar6 = poll_event_and_dispatch_000cbe84(1,0);
        return iVar6 == 0;
      }
      FUN_000cc5c6();
      FUN_000cc938();
      do {
      } while ((IO8(0x3ce01) & 4) != 0);
      clear_bit1_of_dat_0003ce01();
      uVar3 = (uint)IO16(0x3ce18);
      do {
        uVar4 = (uint)IO16(0x3ce32);
        iVar6 = FUN_000d1c10(IO16(0x3ce30),-uVar3);
        uVar5 = (uint)IO16(0x3ce2c);
        iVar7 = FUN_000d1cb8(IO16(0x3ce30));
        if (-1 < (int)(iVar7 + ((uVar4 + iVar6) - uVar5))) break;
      } while ((uint)IO16(0x3ce18) + -uVar3 < 0x33);
      IO8(0x3ce06) = IO8(0x3ce06) | 0x40;
      if ((IO8(0x3c447) == '\x01') && ((IO8(0x3ce05) & 0x20) != 0)) {
        IO8(0x3ce02) = IO8(0x3ce02) | 0x80;
        IO16(0x3ce1a) = IO16(0x3ce1a) + IO16(0x3ce2c);
      }
      FUN_000d19f0();
      uVar2 = 3;
    }
  }
  return uVar2;
}
