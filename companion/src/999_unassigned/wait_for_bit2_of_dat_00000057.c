/* @k10d wait_for_bit2_of_dat_00000057 @ 0x000d571a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes constants to DAT_00000050 and DAT_00000056, then busy-waits until bit 2 of
 *   DAT_00000057 is set.
 * summary:
 *   The function sets DAT_00000050 to 0x7c. If DAT_00000484 & 3 equals 2, it enters an
 *   infinite loop after waiting for bit 2 of DAT_00000057. Otherwise, it sets DAT_00000056
 *   to 0x13 and waits for bit 2 of DAT_00000057 to be set before returning. No callees are
 *   present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xd5716 (n = 2) and 0xd571a (n = 1) share one body: time n*125 ticks on the timer at 0x50/0x56,
   waiting on its flag (0x57 bit 2); in clock mode 2 it runs three extra cleared periods first. Ghidra took the
   waits for a halt. */
static void wait_timer_periods_000d571c(int n)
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

void wait_for_bit2_of_dat_00000057(void)
{
  wait_timer_periods_000d571c(1);
}
