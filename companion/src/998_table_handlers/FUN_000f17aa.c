/* @k10d FUN_000f17aa @ 0x000f17aa
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f17aa(void)
{
  IO32(0x3c854) = read_32bit_from_16bit_array((int)&DAT_0003c284,0);
  IO32(0x3c85c) = read_32bit_from_16bit_array((int)&DAT_0003c284,2);
  IO32(0x3c828) = read_32bit_from_16bit_array((int)&DAT_0003c284,4);
  IO32(0x3c82c) = read_32bit_from_16bit_array((int)&DAT_0003c284,6);
  IO32(0x3c850) = read_32bit_from_16bit_array((int)&DAT_0003c284,8);
  IO32(0x3c858) = read_32bit_from_16bit_array((int)&DAT_0003c284,10);
  IO16(0x3f39e) = IO16(0x3c29c);
  return;
}
