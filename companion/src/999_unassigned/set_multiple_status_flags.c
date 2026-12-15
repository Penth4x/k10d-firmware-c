/* @k10d set_multiple_status_flags @ 0x000e7b8c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets specific bits in several global status variables and calls helper functions with
 *   those values.
 * summary:
 *   The function performs a series of bitwise OR operations on global variables
 *   (DAT_0000000a, DAT_0003c006, DAT_0003c00b, etc.) to set specific flags. It interleaves
 *   these updates with calls to write_masked_field_and_call_two_routines, FUN_000d5642,
 *   write_byte_to_ram_and_call_two_routines, and configure_timer_channels, passing the
 *   modified values or constants as arguments. It also conditionally sets bits in
 *   DAT_00000403 and DAT_00000003 based on the state of DAT_0003c035.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void set_multiple_status_flags(void)

{
  byte bVar1;
  
  BITS8(0xa).b3 = 1;
  BITS8(0x3c006).b7 = 1;
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006));
  FUN_000d5642(3);
  BITS8(0x3c00b).b6 = 1;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  FUN_000d5642(2);
  BITS8(0xa).b2 = 1;
  configure_timer_channels();
  if ((BITS8(0x3c035).b7 == 0)) {
    BITS8(0x403).b0 = 1;
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 1;
  }
  FUN_000d5642(10);
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 2;
  BITS8(0x3c066).b0 = 1;
  BITS8(0x3c067).b0 = 1;
  return;
}
