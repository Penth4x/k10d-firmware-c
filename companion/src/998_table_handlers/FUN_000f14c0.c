/* @k10d FUN_000f14c0 @ 0x000f14c0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f14c0(void)
{
  write_big_endian_short_pair(IO32(0x3c830),(int)&DAT_0003c2ca,0);
  write_big_endian_short_pair(IO32(0x3c834),(int)&DAT_0003c2ca,2);
  write_big_endian_short_pair(IO32(0x3c880),(int)&DAT_0003c2ca,4);
  write_big_endian_short_pair(IO32(0x3c854),(int)&DAT_0003c2ca,6);
  write_big_endian_short_pair(IO32(0x3c85c),(int)&DAT_0003c2ca,8);
  write_big_endian_short_pair(IO32(0x3c850),(int)&DAT_0003c2ca,10);
  write_big_endian_short_pair(IO32(0x3c858),(int)&DAT_0003c2ca,0xc);
  return;
}
