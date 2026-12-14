/* @k10d FUN_000ed7b6 @ 0x000ed7b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ed7b6(void)

{
  IO8(0x3c207) = IO8(0x3c007);
  write_masked_field_and_call_two_routines(6,0xf);
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0xdf | 0x50);
  return;
}
