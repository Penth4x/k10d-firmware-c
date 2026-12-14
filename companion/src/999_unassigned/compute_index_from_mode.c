/* @k10d compute_index_from_mode @ 0x000d5860
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a small index value based on a mode flag and stores it in two global
 *   variables.
 * summary:
 *   The function checks bits 0-1 of DAT_00000484. If the value is 2, it doubles param_1;
 *   otherwise, it performs a right-shift by 1 after adding 1 (ceiling division by 2). The
 *   result is decremented by 1 and stored in DAT_00000050. DAT_00000056 is unconditionally
 *   set to 0x13. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* the timer at 0x50/0x56: reload v-1, stop, start with ctl (stock's shared tail at 0xd5886) */
static void start_timer_000d5886(unsigned int v, unsigned short ctl)
{
  IO16(0x50) = (unsigned short)(v - 1);
  IO16(0x56) = 0;
  IO16(0x56) = ctl;
}

/* stock 0xd5860: start the timer for n units: n*2 counts (ctl 0x413) in clock mode 2, else (n+1)/2 (ctl 0x13) */
void compute_index_from_mode(int param_1)
{
  if ((IO8(0x484) & 3) == 2) {
    start_timer_000d5886((unsigned int)param_1 << 1, 0x413);
  }
  else {
    start_timer_000d5886((unsigned int)(param_1 + 1) >> 1, 0x13);
  }
}
