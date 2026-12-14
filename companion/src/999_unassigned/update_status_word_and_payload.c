/* @k10d update_status_word_and_payload @ 0x000d37ca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets bit 5 of a status byte and copies a 10-byte payload to a destination buffer based
 *   on bit 2 of the original status.
 * summary:
 *   The function reads DAT_0003cbd4, sets bit 5 (0x20), and writes the result back. It
 *   checks bit 2 (0x04) of the original value to select between two 3-byte sources
 *   (DAT_0003ccb0 or DAT_0003ccb6) for the destination at DAT_0003cd34. It also updates
 *   DAT_0003cbd3 (clearing or setting bit 6) and copies several other global variables to
 *   the DAT_0003cd30 block. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_status_word_and_payload(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x3cbd4);
  IO8(0x3cbd4) = IO8(0x3cbd4) | 0x20;
  if ((bVar1 & 4) == 0) {
    IO16(0x3cd34) = IO16(0x3ccb0);
    IO16(0x3cd36) = IO16(0x3ccb2);
    IO16(0x3cd38) = IO16(0x3ccb4);
    IO8(0x3cbd3) = IO8(0x3cbd3) & 0xbf;
  }
  else {
    IO16(0x3cd34) = IO16(0x3ccb6);
    IO16(0x3cd36) = IO16(0x3ccb8);
    IO16(0x3cd38) = IO16(0x3ccba);
    IO8(0x3cbd3) = IO8(0x3cbd3) | 0x40;
  }
  IO8(0x3cd30) = IO8(0x3cc95);
  IO8(0x3cd31) = IO8(0x3cb80);
  IO8(0x3cd32) = IO8(0x3cbd4);
  IO16(0x3cd3a) = IO16(0x3ccd0);
  IO16(0x3cd3c) = IO16(0x3ccd2);
  IO16(0x3cd3e) = IO16(0x3ccd4);
  return;
}
