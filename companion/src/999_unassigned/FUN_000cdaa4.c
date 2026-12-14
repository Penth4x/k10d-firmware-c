/* @k10d FUN_000cdaa4 @ 0x000cdaa4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_000cdaa4(void)

{
  FUN_000d0eea();
  IO8(0x3ce63) = 0;
  IO8(0x3ce62) = IO8(0x3ce62) & 0xf7;
  IO16(0x3ce2c) = 0;
  FUN_000cd58c();
  IO8(0x3ce01) = IO8(0x3ce01) & 0x8a;
  IO8(0x3ce02) = IO8(0x3ce02) & 0xb3;
  dispatch_on_bit_flag();
  clear_byte_array_fields();
  FUN_000d19f0();
  extract_nibble_from_byte();
  IO8(0x3ce10) = 1;
  return 1;
}
