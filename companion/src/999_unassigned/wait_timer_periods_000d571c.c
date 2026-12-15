/* @k10d wait_timer_periods_000d571c @ 0x000d571c
 * name: descriptive (shared body of the wait_* entry stubs)
 * purpose:
 *   Waits n timer periods (n * 0x7d ticks) on timer 0x50/0x56, polling bit 2 of 0x57; in mode
 *   (0x484 & 3) == 2 the timer runs at the slower setting and three extra periods elapse first.
 * summary:
 *   Stock's entry stubs (0xd570a, 0xd570e, 0xd5712, 0xd5716, 0xd571a) load n into r4 and branch
 *   here; it is a function of its own, called by each stub's C (before, every stub carried a
 *   private static copy of this body).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
void wait_timer_periods_000d571c(int n)
{
  if (n != 0) {
    IO16(0x50) = (unsigned short)(n * 0x7d - 1);
    IO16(0x56) = 0;
    if ((IO8(0x484) & 3) == 2) {
      IO16(0x56) = 0x813;
      while (!BITS8(0x57).b2) {
      }
      BITS8(0x57).b2 = 0;
      while (!BITS8(0x57).b2) {
      }
      BITS8(0x57).b2 = 0;
      while (!BITS8(0x57).b2) {
      }
      BITS8(0x57).b2 = 0;
    }
    else {
      IO16(0x56) = 0x413;
    }
    while (!BITS8(0x57).b2) {
    }
  }
}
