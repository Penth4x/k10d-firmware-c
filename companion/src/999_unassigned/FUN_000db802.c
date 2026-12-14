/* @k10d FUN_000db802 @ 0x000db802
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000db802(void)

{
  undefined4 uVar1;
  
  IO8(0x3c198) = 0;
  IO8(0x3c193) = IO8(0x3c193) & 0xcf;
  uVar1 = clear_flag_and_reset_state();
  return uVar1;
}
