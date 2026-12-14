/* @k10d FUN_000cd58c @ 0x000cd58c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cd58c(void)

{
  IO8(0x3ce13) = 0;
  update_status_flags_000cd358(1);
  return;
}
