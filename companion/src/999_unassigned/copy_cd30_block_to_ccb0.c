/* @k10d copy_cd30_block_to_ccb0 @ 0x000d3858
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies a 10-byte block from DAT_0003cd30 to either DAT_0003ccb0 or DAT_0003ccb6 based
 *   on bit 6 of DAT_0003cbd3.
 * summary:
 *   The function reads a 10-byte source block starting at DAT_0003cd30. It checks bit 6
 *   (0x40) of the flag word DAT_0003cbd3 to select one of two destination offsets
 *   (DAT_0003ccb0 or DAT_0003ccb6) for the first three bytes. The remaining seven bytes are
 *   always copied to fixed locations starting at DAT_0003cc95. No external calls are made.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void copy_cd30_block_to_ccb0(void)

{
  if ((IO8(0x3cbd3) & 0x40) == 0) {
    IO16(0x3ccb0) = IO16(0x3cd34);
    IO16(0x3ccb2) = IO16(0x3cd36);
    IO16(0x3ccb4) = IO16(0x3cd38);
  }
  else {
    IO16(0x3ccb6) = IO16(0x3cd34);
    IO16(0x3ccb8) = IO16(0x3cd36);
    IO16(0x3ccba) = IO16(0x3cd38);
  }
  IO8(0x3cc95) = IO8(0x3cd30);
  IO8(0x3cb80) = IO8(0x3cd31);
  IO8(0x3cbd4) = IO8(0x3cd32);
  IO16(0x3ccd0) = IO16(0x3cd3a);
  IO16(0x3ccd2) = IO16(0x3cd3c);
  IO16(0x3ccd4) = IO16(0x3cd3e);
  return;
}
