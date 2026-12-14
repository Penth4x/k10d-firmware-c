/* @k10d busy_wait_on_mode_flag @ 0x000d5678
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Performs a busy-wait loop whose iteration count depends on param_1 and the value of
 *   DAT_00000484.
 * summary:
 *   Checks the low two bits of DAT_00000484. If they equal 2, it decrements a counter
 *   derived from param_1-2 down to zero. Otherwise, if param_1 exceeds 0x1f, it decrements
 *   a counter derived from (param_1-0x18)>>3 down to zero. No memory writes or function
 *   calls occur; the function only consumes CPU cycles in a tight loop.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void busy_wait_on_mode_flag(uint param_1)
{
  /* Written from stock (0xd5678): a delay calibrated in instructions. Ghidra kept the loop counts but not the
     NOP bodies, so the recompiled delay was ~10x short and every timing loop above it raced ahead.
     Fast clock (0x484 & 3 == 2): n-2 passes, the first 32 NOPs, the rest 25; otherwise (n-0x18)>>3 passes of
     9 NOPs (none below n = 0x20). */
  uint i;

  if ((IO8(0x484) & 3) == 2) {
    if (param_1 > 2) {
      i = param_1 - 2;
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      do {
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
      } while (--i != 0);
    }
  }
  else if (param_1 >= 0x20) {
    i = (param_1 - 0x18) >> 3;
    do {
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
    } while (--i != 0);
  }
}
