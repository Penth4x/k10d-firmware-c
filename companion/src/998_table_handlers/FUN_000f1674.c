/* @k10d FUN_000f1674 @ 0x000f1674
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1674(void)
{
  IO16(0x3c80a) = IO16(0x3c284);
  IO16(0x3f394) = IO16(0x3c288);
  IO16(0x3f392) = IO16(0x3c28a);
  IO16(0x3f390) = IO16(0x3c28c);
  IO16(0x3f39c) = IO16(0x3c28e);
  IO16(0x3f39a) = IO16(0x3c290);
  IO16(0x3f398) = IO16(0x3c292);
  IO16(0x3f396) = IO16(0x3c294);
  IO32(0x3c838) = (uint)IO16(0x3c296);
  IO32(0x3c83c) = (uint)IO16(0x3c298);
  IO16(0x3c810) = IO16(0x3c29a);
  IO16(0x3c812) = IO16(0x3c29c);
  IO32(0x3c844) = read_32bit_from_16bit_array((int)&DAT_0003c284,0xf);
  IO32(0x3c84c) = read_32bit_from_16bit_array((int)&DAT_0003c284,0x11);
  IO32(0x3c840) = read_32bit_from_16bit_array((int)&DAT_0003c284,0x13);
  IO32(0x3c848) = read_32bit_from_16bit_array((int)&DAT_0003c284,0x15);
  return;
}
