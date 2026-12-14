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
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  busy_wait_on_mode_flag(0x14);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 4;
  busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  FUN_000d5642(2);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xfb;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}
