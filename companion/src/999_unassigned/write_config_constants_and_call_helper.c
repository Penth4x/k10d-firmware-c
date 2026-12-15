/* @k10d write_config_constants_and_call_helper @ 0x000dd1b4
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * purpose:
 *   Writes a set of constant values to global data structures and conditionally calls a
 *   helper function.
 * summary:
 *   The function sets multiple global variables (DAT_0003f540 through DAT_0003f54f) to
 *   specific constant values. It modifies a flag in DAT_0003c80f. If a specific condition
 *   on DAT_0003f360 is met, it initializes a larger block of parameters in the
 *   0x0003f360-0x0003f3bb range and calls initialize_dat_0003f368_block. It calls
 *   initialize_dat_0003f368_block again if a specific bit in DAT_0003f362 is clear.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_config_constants_and_call_helper(void)

{
  IO8(0x3f540) = 7;
  IO8(0x3f541) = 3;
  IO8(0x3f542) = 0x28;
  IO8(0x3f543) = 1;
  IO16(0x3f544) = 0x1498;
  IO16(0x3f546) = 0x1498;
  IO8(0x3c80f) = IO8(0x3c80f) & 0xfc | 1;
  IO8(0x3f54f) = 0xf;
  if (IO16(0x3f360) != 0x618) {
    IO8(0x3f369) = 1;
    IO8(0x3f362) = 0x14;
    IO8(0x3f363) = 0xe0;
    IO16(0x3f370) = 0x194;
    IO16(0x3f372) = 0x1a6;
    IO16(0x3f378) = 0x200;
    IO16(0x3f37a) = 0x200;
    IO16(0x3f37c) = 0x200;
    IO16(0x3f380) = 0xff80;
    IO16(0x3f382) = 0x80;
    IO16(0x3f384) = 0xff80;
    IO16(0x3f386) = 0x80;
    IO8(0x3f388) = 0x10;
    IO8(0x3f389) = 0x80;
    IO8(0x3f38a) = 0x10;
    IO8(0x3f38b) = 0x80;
    IO8(0x3f38c) = 0x10;
    IO8(0x3f38d) = 0x80;
    IO16(0x3f3a0) = 0x900;
    IO16(0x3f3a2) = 0x1e00;
    IO16(0x3f3a4) = 0x133;
    IO16(0x3f3a6) = 0x900;
    IO16(0x3f3a8) = 0x1e00;
    IO16(0x3f3aa) = 0x166;
    IO16(0x3f3ac) = 0xa00;
    IO16(0x3f3ae) = 0x1e00;
    IO16(0x3f38e) = 0x166;
    IO16(0x3f364) = 0x100;
    IO16(0x3f366) = 0x100;
    IO16(0x3f374) = 0;
    IO16(0x3f376) = 0;
    IO8(0x3f3b0) = 1;
    IO8(0x3f3b1) = 0;
    IO8(0x3f3ba) = 1;
    IO8(0x3f3bb) = 0;
    IO8(0x3f36d) = 0;
    initialize_dat_0003f368_block();
  }
  if ((BITS8(0x3f362).b3 == 0)) {
    initialize_dat_0003f368_block();
  }
  return;
}
