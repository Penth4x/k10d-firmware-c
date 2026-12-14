/* @k10d FUN_000f1522 @ 0x000f1522
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1522(void)
{
  write_big_endian_short_pair(IO32(0x3c860),(int)&DAT_0003c2ca,0);
  write_big_endian_short_pair(IO32(0x3c864),(int)&DAT_0003c2ca,2);
  return;
}
