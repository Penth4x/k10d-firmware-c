/* @k10d check_status_flag_condition @ 0x000e6ad2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 1 if any of three global status bits are set or a helper function returns 1,
 *   else 0.
 * summary:
 *   The function checks bit 2 of DAT_0003c000, bit 2 of DAT_00000001, and bit 1 of
 *   DAT_0003c021. If any are set, it returns 1. Otherwise, it calls
 *   check_and_clear_state_flags_000e6ca2 and returns 1 if that function returns 1, else 0.
 *   The specific meaning of the global variables and the helper function is not
 *   determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t check_status_flag_condition(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if (((((BITS8(0x3c000).b2 != 0)) || (bVar1 = IO8(0x1), (bVar1 & 4) != 0)) ||
      ((BITS8(0x3c021).b1 != 0))) || (iVar2 = check_and_clear_state_flags_000e6ca2(), iVar2 == 1)) {
    uVar3 = 1;
  }
  return uVar3;
}
