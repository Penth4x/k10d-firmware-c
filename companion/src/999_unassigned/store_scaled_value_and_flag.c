/* @k10d store_scaled_value_and_flag @ 0x000d582a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Scales the input by a factor depending on a mode bit, stores the result minus one, and
 *   sets a fixed constant.
 * summary:
 *   Checks bits 0-1 of DAT_00000484. If the value is 2, multiplies param_1 by -12;
 *   otherwise multiplies by 0x7d (125). Stores the result minus 1 into DAT_00000050 and
 *   sets DAT_00000056 to 0x13. No callees are invoked.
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

/* stock 0xd582a: start the timer for n ms-ish ticks: n*500 counts (ctl 0x813) in clock mode 2, else n*125
   (ctl 0x413). Full-width multiply in stock (mulu); Ghidra made it 8-bit and dropped the 0x813 mode. */
void store_scaled_value_and_flag(uint param_1)
{
  if ((IO8(0x484) & 3) == 2) {
    start_timer_000d5886(param_1 * 500, 0x813);
  }
  else {
    start_timer_000d5886(param_1 * 125, 0x413);
  }
}
