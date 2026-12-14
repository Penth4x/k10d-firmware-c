/* @k10d FUN_000d665a @ 0x000d665a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d665a(void)
{
  byte bVar1;
  
  IO8(0x3c331) = IO8(0x3c331) | 2;
  clear_two_flag_bits_and_call_helpers();
  dispatch_on_flag_bits_000e7846();
  bVar1 = IO8(0x481);
  IO8(0x481) = bVar1 & 0xef;
  return;
}
