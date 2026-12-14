/* @k10d copy_and_update_flag_bytes @ 0x000c72dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies several byte values between adjacent DAT globals and conditionally sets or
 *   clears specific bits in two flag bytes.
 * summary:
 *   The function performs a series of byte-wise assignments from one DAT address to another
 *   (e.g., DAT_0003c440 to DAT_0003c441). It then updates bits 2 and 3 of DAT_0003c4d7
 *   based on bits 0 and 3 of DAT_0003c4de and DAT_0003c4df, respectively. Finally, it sets
 *   or clears bit 6 of DAT_0003c4db based on bit 4 of DAT_0003c394. No MMIO or external
 *   device interactions are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void copy_and_update_flag_bytes(void)

{
  IO8(0x3c441) = IO8(0x3c440);
  IO8(0x3c445) = IO8(0x3c444);
  IO8(0x3c472) = IO8(0x3c471);
  IO8(0x3c448) = IO8(0x3c447);
  IO8(0x3c44b) = IO8(0x3c44a);
  IO8(0x3c462) = IO8(0x3c461);
  IO8(0x3c465) = IO8(0x3c464);
  IO16(0x3c49c) = IO16(0x3c126);
  IO8(0x3c3cf) = IO8(0x3c390);
  if ((IO8(0x3c4de) & 1) == 0) {
    IO8(0x3c4d7) = IO8(0x3c4d7) & 0xfb;
  }
  else {
    IO8(0x3c4d7) = IO8(0x3c4d7) | 4;
  }
  if ((IO8(0x3c4df) & 8) == 0) {
    IO8(0x3c4d7) = IO8(0x3c4d7) & 0xf7;
  }
  else {
    IO8(0x3c4d7) = IO8(0x3c4d7) | 8;
  }
  if ((IO8(0x3c394) & 0x10) == 0) {
    IO8(0x3c4db) = IO8(0x3c4db) & 0xbf;
  }
  else {
    IO8(0x3c4db) = IO8(0x3c4db) | 0x40;
  }
  return;
}
