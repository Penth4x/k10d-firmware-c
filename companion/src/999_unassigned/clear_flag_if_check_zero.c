/* @k10d clear_flag_if_check_zero @ 0x000cc696
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in four global byte variables and sets a bit in a fifth if a
 *   callee returns zero.
 * summary:
 *   Calls read_and_clear_flag_pair and, if the result is 0, performs bitwise AND/OR
 *   operations on DAT_000000ef, DAT_0000000f, DAT_00000005, and DAT_0003ce01, while setting
 *   DAT_0003ce21 to 100. The specific roles of these global variables are not determinable
 *   from the provided pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_flag_if_check_zero(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = read_and_clear_flag_pair();
  if (iVar2 == 0) {
    bVar1 = IO8(0x5);
    IO8(0x5) = bVar1 | 0x18;
    bVar1 = IO8(0xef);
    IO8(0xef) = bVar1 & 0xfd;
    IO8(0x3ce21) = 100;
    bVar1 = IO8(0xf);
    IO8(0xf) = bVar1 & 0xf7;
    bVar1 = IO8(0xf);
    IO8(0xf) = bVar1 & 0xef;
    bVar1 = IO8(0x5);
    IO8(0x5) = bVar1 & 0xe7;
    IO8(0x3ce01) = IO8(0x3ce01) & 0xfb | 2;
  }
  return;
}
