/* @k10d FUN_000e8966 @ 0x000e8966
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint FUN_000e8966(void)

{
  byte bVar1;
  int iVar2;
  
  if (((((IO8(0x3c4d6) & 4) == 0) || ((IO8(0x3c021) & 2) != 0)) || ((IO8(0x3c02f) & 1) != 0)) ||
     (((bVar1 = IO8(0x5), (bVar1 & 4) != 0 || (iVar2 = check_two_flag_conditions_000e6c7e(), iVar2 != 0)) ||
      ((IO8(0x3c05d) & 0x20) != 0)))) {
    clear_flag_4_and_call_helper();
  }
  else {
    set_flag_0x10_if_bit0_clear();
  }
  return (IO8(0x3c021) & 0x1f) >> 4;
}
