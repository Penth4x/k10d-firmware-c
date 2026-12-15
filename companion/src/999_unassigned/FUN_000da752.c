/* @k10d FUN_000da752 @ 0x000da752
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000da752(void)

{
  byte bVar1;
  undefined4 uStack_c;
  uStack_c = companion_read_ps();
  __DI();
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0x77;
  write_masked_field_and_call_two_routines(0xb,2);
  busy_wait_on_mode_flag(0x55);
  write_nibble_to_ram_region(4);
  IO8(0x3c193) = IO8(0x3c193) & 0xfe;
  if ((BITS8(0x3c004).b2 == 0)) {
    IO8(0x3c193) = IO8(0x3c193) | 1;
    call_e31d6_with_masked_dat();
  }
  companion_write_ps(uStack_c);
  return;
}
