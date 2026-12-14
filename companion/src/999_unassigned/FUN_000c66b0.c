/* @k10d FUN_000c66b0 @ 0x000c66b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000c66b0(uint32_t param_1)

{
  undefined4 uVar1;
  
  uVar1 = clamp_value_and_set_flags_000c66c8(param_1,IO8(0x3c576),IO8(0x3c577));
  return uVar1;
}
