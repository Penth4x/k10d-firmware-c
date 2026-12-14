/* @k10d FUN_000d5642 @ 0x000d5642
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d5642(int param_1)

{
  byte bVar1;
  undefined4 uVar2;
  
  for (; param_1 != 0; param_1 = param_1 + -1) {
    bVar1 = IO8(0x484);
    if ((bVar1 & 3) == 2) {
      uVar2 = 0x3e6;
    }
    else {
      uVar2 = 0x3dc;
    }
    busy_wait_on_mode_flag(uVar2);
  }
  return;
}
