/* @k10d FUN_000cd7fe @ 0x000cd7fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cd7fe(void)

{
  undefined4 uVar1;
  
  BITS8(0x3ce00).b6 = 1;
  if ((BITS8(0x3ce01).b0 != 0)) {
    BITS8(0x3ce01).b3 = 1;
  }
  decrement_if_positive();
  uVar1 = 0;
  if (((IO8(0x3ce08) & 8) == 0) && ((IO8(0x3ce08) & 0x10) == 0)) {
    uVar1 = 1;
  }
  update_ce06_status_flags(uVar1);
  return;
}
