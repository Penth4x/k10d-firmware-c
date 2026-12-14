/* @k10d clear_bits_in_ram_byte @ 0x000ea15a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears specific bits in a RAM byte and counts iterations until bit 0 is clear.
 * summary:
 *   Calls clear_interrupt_flags_and_update_counters, then performs a fixed 8-iteration loop
 *   that clears bit 1 and conditionally bit 2 of bRam00000000. It then loops up to 14
 *   times, clearing bit 2 each iteration, until bit 0 of bRam00000000 is 0. Finally calls
 *   clear_bit_and_set_flags and returns the iteration count from the second loop.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xea15a: bit-bang a 4-bit command out on port 0 (bit 1 = data, bit 2 = clock, MSB first), then clock until
   the device pulls bit 0 low (at most 14 clocks); returns the number of clocks. Ghidra's dead-store elimination
   removed every bit SET (data and clock high), keeping only the clears -- the I/O region is not volatile there. */
ushort clear_bits_in_ram_byte(void)
{
  unsigned short bit;
  unsigned short n;

  clear_interrupt_flags_and_update_counters();
  for (bit = 8; ; ) {
    if ((bit & 6) == 0) {
      BITS8(0x0).b1 = 0;
    }
    else {
      BITS8(0x0).b1 = 1;
    }
    BITS8(0x0).b2 = 1;
    __asm("\tNOP");
    __asm("\tNOP");
    bit = (unsigned short)(bit >> 1);
    BITS8(0x0).b2 = 0;
    if (bit == 0) break;
  }
  n = 0;
  do {
    BITS8(0x0).b1 = 0;
    BITS8(0x0).b2 = 1;
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    n = (unsigned short)(n + 1);
    BITS8(0x0).b2 = 0;
    if (!BITS8(0x0).b0) break;
  } while (n < 14);
  clear_bit_and_set_flags();
  return n;
}
