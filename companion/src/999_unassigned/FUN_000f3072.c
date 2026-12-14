/* @k10d FUN_000f3072 @ 0x000f3072
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f3072(void)

{
  byte bVar1;
  
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) | 0xc);
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 & 0xef;
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 | 0x10;
  write_masked_field_and_call_two_routines(0x17,0xf0);
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    busy_wait_on_mode_flag(0x41);
  }
  FUN_000e32ec(8);
  write_masked_field_and_call_two_routines(0x17,0xe0);
  busy_wait_on_mode_flag(0x14);
  write_masked_field_and_call_two_routines(0x17,0xf0);
  update_ram_byte_bits(0x1f);
  write_ram_config_bytes();
  return;
}
