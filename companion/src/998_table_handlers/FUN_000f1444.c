/* @k10d FUN_000f1444 @ 0x000f1444
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1444(void)
{
  write_big_endian_short_pair(IO32(0x3c820),(int)&DAT_0003c2ca,0);
  write_big_endian_short_pair(IO32(0x3c824),(int)&DAT_0003c2ca,2);
  write_big_endian_short_pair(IO32(0x3c844),(int)&DAT_0003c2ca,4);
  write_big_endian_short_pair(IO32(0x3c84c),(int)&DAT_0003c2ca,6);
  write_big_endian_short_pair(IO32(0x3c840),(int)&DAT_0003c2ca,8);
  write_big_endian_short_pair(IO32(0x3c848),(int)&DAT_0003c2ca,10);
  return;
}
