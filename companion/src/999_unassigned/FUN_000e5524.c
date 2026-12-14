/* @k10d FUN_000e5524 @ 0x000e5524
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e5524(void)

{
  byte bVar1;
  
  IO8(0x9a) = 0x10;
  IO8(0x9b) = 0;
  IO8(0x98) = 0;
  dispatch_mode_transition_000dfc72(0,0);
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0x40;
  return;
}
