/* @k10d clear_flag_and_run_cleanup @ 0x000e6836
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 7 of DAT_0003c330 and conditionally invokes a sequence of cleanup routines.
 * summary:
 *   The function checks if bit 7 of DAT_0003c330 is set. If so, it clears that bit and bit
 *   1 of DAT_0003c07f. It then branches based on bit 2 of DAT_0003c030. In the primary
 *   path, it calls call_subroutine_with_arg_9, set_flag_and_call_helper_000db7a8,
 *   call_d5642_with_100, FUN_000ddea0, run_four_timed_actuation_loops, and FUN_000d611c,
 *   while modifying bits in DAT_0003c05d, DAT_00000008, and DAT_0000000a. It returns 1 if
 *   the primary path was taken, otherwise 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t clear_flag_and_run_cleanup(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if ((IO8(0x3c330) & 0x80) != 0) {
    IO8(0x3c330) = IO8(0x3c330) & 0x7f;
    IO8(0x3c07f) = IO8(0x3c07f) & 0xfd;
    if ((IO8(0x3c030) & 4) == 0) {
      if ((IO8(0x3c00f) & 0x40) == 0) {
        call_subroutine_with_arg_9();
      }
      if (((IO8(0x3c036) & 1) == 0) && (iVar2 = set_flag_and_call_helper_000db7a8(), iVar2 != 0)) {
        call_d5642_with_100();
      }
      if ((IO8(0x3c05d) & 0x40) == 0) {
        IO8(0x3c05d) = IO8(0x3c05d) | 0x40;
        bVar1 = IO8(0x8);
        IO8(0x8) = bVar1 & 0xfe;
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 | 0x10;
        FUN_000ddea0();
      }
      run_four_timed_actuation_loops();
      IO8(0x3c2ca) = 0;
      FUN_000d611c();
      uVar3 = 1;
    }
    else {
      IO8(0x3c2ca) = 0;
      FUN_000d611c();
    }
  }
  return uVar3;
}
