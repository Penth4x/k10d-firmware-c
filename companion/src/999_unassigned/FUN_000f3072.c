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
  BITS8(0x403).b4 = 0;
  BITS8(0x503).b4 = 1;
  write_masked_field_and_call_two_routines(0x17,0xf0);
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    busy_wait_on_mode_flag(0x41);
  }
  pa_read_3c012(8);
  write_masked_field_and_call_two_routines(0x17,0xe0);
  busy_wait_on_mode_flag(0x14);
  write_masked_field_and_call_two_routines(0x17,0xf0);
  update_ram_byte_bits(0x1f);
  write_ram_config_bytes();
  return;
}
