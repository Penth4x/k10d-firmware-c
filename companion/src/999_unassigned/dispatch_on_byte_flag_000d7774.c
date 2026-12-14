/* @k10d dispatch_on_byte_flag_000d7774 @ 0x000d7774
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads a one-byte flag and branches to clear or set low bits of a global, or calls one
 *   of two helpers.
 * summary:
 *   The function inspects DAT_0003c3f7. If it is 0, it clears the low two bits of
 *   DAT_00000002 and calls clear_bit_3_of_global_a. If 1 or 2, it sets bit 0 or bit 1 of
 *   DAT_00000002 respectively. If 3, it calls set_bit5_in_global_flag. No other values are
 *   handled.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_on_byte_flag_000d7774(void)

{
  byte bVar1;
  
  if (IO8(0x3c3f7) == '\0') {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfe;
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfd;
    clear_bit_3_of_global_a();
  }
  else if (IO8(0x3c3f7) == '\x01') {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 1;
  }
  else if (IO8(0x3c3f7) == '\x02') {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 2;
  }
  else if (IO8(0x3c3f7) == '\x03') {
    set_bit5_in_global_flag();
  }
  return;
}
