/* @k10d FUN_000ed88e @ 0x000ed88e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ed88e(void)

{
  IO8(0x3c00d) = IO8(0x3c00d) & 0xf4;
  write_masked_field_and_call_two_routines(0xc,IO8(0x3c00d) | 8);
  return;
}
