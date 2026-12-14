/* @k10d FUN_000efee0 @ 0x000efee0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000efee0(uint param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if (((((IO8(0x3c447) == param_1) && (iVar2 = check_and_clear_flag_bit_000e640a(), iVar2 == 0)) &&
       ((IO8(0x3c021) & 2) == 0)) &&
      ((iVar2 = check_and_set_state_flag_000e6376(), iVar2 == 0 && ((IO8(0x3c198) & 0x10) == 0)))) &&
     ((IO8(0x3c02f) & 1) == 0)) {
    if (((IO8(0x3f3e1) & 0x80) == 0) &&
       ((bVar1 = IO8(0x5), (bVar1 & 4) != 0 || (iVar2 = check_two_flag_conditions_000e6c7e(), iVar2 != 0)))) {
      IO8(0x3c022) = IO8(0x3c022) & 0xbf;
      uVar3 = 1;
    }
  }
  else {
    IO8(0x3c022) = IO8(0x3c022) & 0xbf;
    uVar3 = 1;
  }
  return uVar3;
}
