/* @k10d start_timer_000d5886 @ 0x000d5886
 * name: descriptive (shared tail of the timer-start functions)
 * purpose:
 *   Starts timer 0x50/0x56: reload value v - 1, stop, then control word ctl.
 * summary:
 *   Stock's callers compute v (r4) and ctl (r0) and branch into this shared tail; it is a function
 *   of its own, called by each caller's C (before, every caller carried a private static copy).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
void start_timer_000d5886(unsigned int v, unsigned short ctl)
{
  IO16(0x50) = (unsigned short)(v - 1);
  IO16(0x56) = 0;
  IO16(0x56) = ctl;
}
