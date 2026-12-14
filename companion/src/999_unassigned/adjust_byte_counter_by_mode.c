/* @k10d adjust_byte_counter_by_mode @ 0x000d3bfa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Adjusts a signed byte counter based on the low nibble of a mode byte and a signed half-
 *   value.
 * summary:
 *   Reads the low nibble of DAT_0003cb9b; if it is 9 or 6, subtracts 5 from DAT_0003cc93
 *   and sets DAT_0003cc94 to 5 or 0xfb respectively. If bit 2 of DAT_0003ce06 is set and
 *   bit 6 of DAT_0003cbef is clear, it halves the signed value in DAT_0003cc95 (rounding
 *   toward zero) and subtracts the absolute result from the original DAT_0003cc93. No
 *   callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void adjust_byte_counter_by_mode(void)

{
  signed char cVar1;
  int iVar2;
  
  cVar1 = IO8(0x3cc93);
  if ((IO8(0x3cb9b) & 0xf) == 9) {
    IO8(0x3cc94) = 5;
    IO8(0x3cc93) = IO8(0x3cc93) + -5;
  }
  else {
    IO8(0x3cc94) = 0;
  }
  if ((IO8(0x3cb9b) & 0xf) == 6) {
    IO8(0x3cc94) = 0xfb;
    IO8(0x3cc93) = IO8(0x3cc93) + -5;
  }
  if (((IO8(0x3ce06) & 4) != 0) && ((IO8(0x3cbef) & 0x40) == 0)) {
    iVar2 = (int)IO8(0x3cc95);
    if (IO8(0x3cc95) < '\0') {
      iVar2 = iVar2 + -1;
    }
    iVar2 = iVar2 >> 1;
    IO8(0x3cc94) = (undefined1)iVar2;
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    IO8(0x3cc93) = cVar1 - (signed char)iVar2;
  }
  return;
}
