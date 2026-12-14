/* @k10d FUN_000f172a @ 0x000f172a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f172a(void)
{
  IO32(0x3c820) = read_32bit_from_16bit_array((int)&DAT_0003c284,0);
  IO32(0x3c824) = read_32bit_from_16bit_array((int)&DAT_0003c284,2);
  IO32(0x3c860) = read_32bit_from_16bit_array((int)&DAT_0003c284,4);
  IO32(0x3c864) = read_32bit_from_16bit_array((int)&DAT_0003c284,6);
  IO32(0x3c828) = read_32bit_from_16bit_array((int)&DAT_0003c284,8);
  IO32(0x3c82c) = read_32bit_from_16bit_array((int)&DAT_0003c284,10);
  IO16(0x3f382) = IO16(0x3c29c);
  IO16(0x3f380) = IO16(0x3c29e);
  IO16(0x3f386) = IO16(0x3c2a0);
  IO16(0x3f384) = IO16(0x3c2a2);
  return;
}
