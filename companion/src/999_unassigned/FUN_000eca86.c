/* @k10d FUN_000eca86 @ 0x000eca86
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_000eca86(void)

{
  undefined4 uVar1;
  
  uVar1 = 4;
  if ((IO8(0x3c003) & 0x10) != 0) {
    IO8(0x3c1ea) = IO8(0x3c1ea) & 0xfe;
    IO8(0x3c02f) = IO8(0x3c02f) & 0xfe;
    IO8(0x3c00b) = IO8(0x3c00b) | 0x80;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    busy_wait_on_mode_flag(0x1e);
    accumulate_ten_sample_values_000ece5c();
    IO8(0x3c00b) = IO8(0x3c00b) & 0x7f;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    IO8(0x3c02d) = (byte)IO16(0x3c210);
    IO8(0x3c250) = IO8(0x3c02d);
    if (IO8(0x3c02d) < IO8(0x3c23f)) {
      uVar1 = 1;
      IO8(0x3c1ea) = IO8(0x3c1ea) | 1;
      IO8(0x3c02f) = IO8(0x3c02f) & 0xf1 | 1;
    }
  }
  return uVar1;
}
