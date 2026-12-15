/* @k10d clear_multiple_status_flags @ 0x000e7434
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in several global byte variables and sets bits in two others.
 * summary:
 *   The function performs a series of bitwise AND and OR operations on global variables at
 *   addresses 0x0003c020 through 0x0003f55e. It clears specific bits (e.g., bit 6 in
 *   0x0003c020, bit 0 in 0x0003c1eb) and sets bits (e.g., bits 2 and 3 in 0x0003c066). No
 *   callees are invoked, and the specific meaning of these flags is not determinable from
 *   the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clear_multiple_status_flags(void)

{
  BITS8(0x3c020).b6 = 0;
  IO16(0x3c022) = 0;
  BITS8(0x3c067).b7 = 0;
  BITS8(0x3c02b).b6 = 0;
  BITS8(0x3c1eb).b0 = 0;
  IO8(0x3c066) = IO8(0x3c066) | 0xc;
  IO8(0x3c410) = IO8(0x3c410) | 0xc;
  IO8(0x3c038) = IO8(0x3c038) & 0xdc;
  IO8(0x3c05d) = IO8(0x3c05d) & 0xde;
  BITS8(0x3c07e).b6 = 0;
  BITS8(0x3f55e).b3 = 0;
  return;
}
