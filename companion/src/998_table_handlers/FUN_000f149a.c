/* @k10d FUN_000f149a @ 0x000f149a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f149a(void)
{
  write_big_endian_short_pair(IO32(0x3c828),(int)&DAT_0003c2ca,0);
  write_big_endian_short_pair(IO32(0x3c82c),(int)&DAT_0003c2ca,2);
  return;
}
