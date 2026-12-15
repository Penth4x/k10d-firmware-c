/* @k10d FUN_000ed620 @ 0x000ed620
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ed620(void)

{
  byte bVar1;
  
  write_masked_field_and_call_two_routines(0x1b,0x80);
  BITS8(0x0).b6 = 0;
  busy_wait_on_mode_flag(0x14);
  BITS8(0x0).b2 = 1;
  busy_wait_on_mode_flag(1);
  BITS8(0x0).b6 = 1;
  FUN_000d5642(2);
  BITS8(0x0).b6 = 0;
  BITS8(0x0).b2 = 0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}
