/* @k10d write_initial_state_to_dat_block @ 0x000dad1a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a fixed set of constant and bit-manipulated values to a cluster of DAT_0000xxxx
 *   globals.
 * summary:
 *   The function performs a series of direct stores to low-address DAT globals. It sets
 *   specific constants (0x7f, 2, 0xb2, 0x13, 0, 6) and performs bitwise operations
 *   (clearing bit 0 of DAT_00000400, setting bit 0 of DAT_0000000a and DAT_0000040a). No
 *   memory-mapped I/O addresses from the brief are touched, and no callees are invoked. The
 *   role of these specific DAT globals is not determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void write_initial_state_to_dat_block(void)

{
  byte bVar1;
  
  IO8(0x67) = 0;
  IO16(0x64) = 0x7f;
  bVar1 = IO8(0x67);
  IO8(0x67) = bVar1 | 2;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 & 0xfe;
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 1;
  bVar1 = IO8(0x40a);
  IO8(0x40a) = bVar1 | 1;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x13;
  IO8(0x60) = 0;
  IO8(0x420) = 6;
  return;
}
