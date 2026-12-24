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
  if (((((IO8(0x3c447) == param_1) && (iVar2 = pa_set_3c030_b2(), iVar2 == 0)) &&
       ((BITS8(0x3c021).b1 == 0))) &&
      ((iVar2 = pa_set_3c066_b4_2(), iVar2 == 0 && ((BITS8(0x3c198).b4 == 0))))) &&
     ((BITS8(0x3c02f).b0 == 0))) {
    if (((BITS8(0x3f3e1).b7 == 0)) &&
       ((bVar1 = IO8(0x5), (bVar1 & 4) != 0 || (iVar2 = pa_check_flag_bits_3c395(), iVar2 != 0)))) {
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
