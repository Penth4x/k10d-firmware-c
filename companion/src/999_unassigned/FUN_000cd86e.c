/* @k10d FUN_000cd86e @ 0x000cd86e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000cd86e(uint32_t param_1)

{
  int iVar1;
  
  if ((BITS8(0x3ce00).b6 == 0)) {
    iVar1 = sm_compute_and_dispatch_flag();
    if (iVar1 == 0) {
      IO8(0x3ce00) = IO8(0x3ce00) | 0x80;
      update_ce06_status_flags(1);
      param_1 = 0;
    }
    else if ((BITS8(0x3c4d6).b2 == 0)) {
      param_1 = 0;
    }
  }
  return param_1;
}
