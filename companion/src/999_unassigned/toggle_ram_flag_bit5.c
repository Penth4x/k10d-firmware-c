/* @k10d toggle_ram_flag_bit5 @ 0x000e339c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears bit 5 of bRam00000000, calls empty_stub_000e33c4, then sets bit 5 again.
 * summary:
 *   The function masks out bit 5 (0x20) of the global bRam00000000, invokes the single
 *   callee empty_stub_000e33c4, and then restores bit 5 by OR-ing 0x20 back in. No other
 *   memory locations or registers are modified. The role of bRam00000000 and
 *   empty_stub_000e33c4 is not established from the given data.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe339c: strobe port 0x0 bit 5 low, wait (the NOP run at 0xe33c4), high again -- atomic bit
   instructions in stock (bandh/borh), so BITS8 here */
void toggle_ram_flag_bit5(void)
{
  BITS8(0x0).b5 = 0;
  empty_stub_000e33c4();
  BITS8(0x0).b5 = 1;
}
