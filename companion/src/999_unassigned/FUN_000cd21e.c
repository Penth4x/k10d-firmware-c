/* @k10d FUN_000cd21e @ 0x000cd21e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_000cd21e(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0x10;
  if ((((BITS8(0x3cb80).b3 == 0)) || (((BITS8(0x3cb80).b3 != 0) && (31999 < IO16(0x3cf2e))))) &&
     (iVar1 = compute_clamped_offset_value_000cd256(), iVar1 != 0)) {
    IO8(0x3ce10) = 0;
    uVar2 = 0x12;
  }
  return uVar2;
}
