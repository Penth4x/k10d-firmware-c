/* @k10d FUN_000e074e @ 0x000e074e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_000e074e(void)

{
  byte bVar1;
  
  if ((((IO8(0x3c127) & 0x80) != 0) && ((IO8(0x3c114) & 0x40) != 0)) &&
     (bVar1 = IO8(0x8), (bVar1 & 4) != 0)) {
    call_four_unnamed_helpers();
  }
  bVar1 = IO8(0xb);
  return (bVar1 & 7) >> 2;
}
