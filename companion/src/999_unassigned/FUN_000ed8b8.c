/* @k10d FUN_000ed8b8 @ 0x000ed8b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ed8b8(void)

{
  write_masked_field_and_call_two_routines(0x1a,IO8(0x3c00b) | 0x10);
  return;
}
