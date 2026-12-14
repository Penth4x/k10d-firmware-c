/* @k10d clear_and_set_flag_bits_000e00cc @ 0x000e00cc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears specific bits in two memory locations and sets bits in a third.
 * summary:
 *   The function performs bitwise operations on three global variables. It clears bits 0x90
 *   from DAT_00000003 and DAT_00000503, and sets bits 0x90 in DAT_00000403. No other side
 *   effects or callees are present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_and_set_flag_bits_000e00cc(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xef;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0x7f;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 0x10;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 0x80;
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 & 0xef;
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 & 0x7f;
  return;
}
