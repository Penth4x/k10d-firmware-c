/* @k10d FUN_000cc5a8 @ 0x000cc5a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cc5a8(void)

{
  int iVar1;
  
  IO8(0x3ce03) = IO8(0x3ce03) & 0xfd | 1;
  if (((BITS8(0x3f280).b0 == 0)) || (iVar1 = compute_and_store_adjusted_value(), iVar1 == 0)) {
    clear_flag_if_check_zero();
  }
  return;
}
