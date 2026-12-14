/* @k10d update_state_flag_bits @ 0x000cde04
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates specific bit flags in DAT_0003ce08 and DAT_0003ce07 based on conditions from
 *   other DAT globals.
 * summary:
 *   The function checks a series of bit conditions across multiple DAT globals (0x0003f283,
 *   0x0003ce08, 0x0003cb80, 0x0003cbbc, 0x0003ce07, 0x0003ce01, 0x0003ce62). Depending on
 *   these conditions, it sets or clears bit 7 of DAT_0003ce08, sets bit 2 of DAT_0003ce07,
 *   or sets DAT_0003ce10 to 1. No external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_state_flag_bits(void)

{
  bool bVar1;
  
  if ((IO8(0x3f283) & 0x80) != 0) {
    if ((IO8(0x3ce08) & 0x80) == 0) {
      if (((((IO8(0x3cb80) & 1) == 0) && ((IO8(0x3cbbc) & 0x30) == 0x30)) &&
          ((IO8(0x3cbbc) & 0x80) == 0)) && (((IO8(0x3ce07) & 4) == 0 && ((IO8(0x3ce01) & 1) == 0))))
      {
        bVar1 = false;
        if (((IO8(0x3ce01) & 0x20) != 0) || ((IO8(0x3ce62) & 8) != 0)) {
          bVar1 = true;
        }
        if (!bVar1) {
          IO8(0x3ce08) = IO8(0x3ce08) | 0x80;
          IO8(0x3ce10) = 1;
        }
      }
    }
    else {
      if (((IO8(0x3cb80) & 1) != 0) && ((IO8(0x3cb80) & 8) == 0)) {
        IO8(0x3ce07) = IO8(0x3ce07) | 4;
      }
      IO8(0x3ce08) = IO8(0x3ce08) & 0x7f;
    }
  }
  return;
}
