/* @k10d FUN_000ef5dc @ 0x000ef5dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ef5dc(void)

{
  IO8(0x3c00c) = 7;
  write_masked_field_and_call_two_routines(0xb,7);
  IO8(0x3c006) = IO8(0x3c006) & 0x8f | 0x50;
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006));
  busy_wait_on_mode_flag(0x1db);
  IO8(0x3c00c) = 0xd;
  write_masked_field_and_call_two_routines(0xb,0xd);
  IO8(0x3c006) = IO8(0x3c006) & 0x8f | 0xa0;
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006));
  busy_wait_on_mode_flag(0x1db);
  return;
}
