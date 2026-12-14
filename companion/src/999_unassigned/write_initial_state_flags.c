/* @k10d write_initial_state_flags @ 0x000e9ca4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets a fixed set of global variables to specific initial values and toggles two bits.
 * summary:
 *   The function writes the constant 0xf to DAT_00000064, 2 to DAT_00000067, 0xb2 to
 *   DAT_00000063, 0x13 to DAT_00000062, 0 to DAT_00000060, and 6 to DAT_00000420. It also
 *   clears bit 0 of DAT_00000400 and sets bit 0 of DAT_0000000a and DAT_0000040a. No
 *   callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void write_initial_state_flags(void)

{
  byte bVar1;
  
  IO8(0x67) = 0;
  IO16(0x64) = 0xf;
  bVar1 = IO8(0x67);
  IO8(0x67) = bVar1 | 2;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 & 0xfe;
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 1;
  bVar1 = IO8(0x40a);
  IO8(0x40a) = bVar1 | 1;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x13;
  IO8(0x60) = 0;
  IO8(0x420) = 6;
  return;
}
