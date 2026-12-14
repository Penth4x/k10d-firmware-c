/* @k10d copy_bytes_and_update_flag @ 0x000ca712
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies four bytes from DAT_0003c284 to DAT_0003c3e4 and sets bit 0 of DAT_0003c410
 *   based on bit 4 of DAT_0003c287.
 * summary:
 *   The function performs a 4-byte copy from the source location at 0x0003c284 to the
 *   destination at 0x0003c3e4. It then checks bit 4 (0x10) of the last copied byte
 *   (DAT_0003c287); if clear, it clears bit 0 of DAT_0003c410, otherwise it sets it.
 *   Finally, it copies two more bytes from 0x0003c28a to 0x0003c398 and clears bit 7 of
 *   DAT_0003c410. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void copy_bytes_and_update_flag(void)

{
  IO8(0x3c3e4) = IO8(0x3c284);
  IO8(0x3c3e5) = IO8(0x3c285);
  IO8(0x3c3e6) = IO8(0x3c286);
  IO8(0x3c3e7) = IO8(0x3c287);
  if ((IO8(0x3c287) & 0x10) == 0) {
    IO8(0x3c410) = IO8(0x3c410) & 0xfe;
  }
  else {
    IO8(0x3c410) = IO8(0x3c410) | 1;
  }
  IO8(0x3c398) = IO8(0x3c28a);
  IO8(0x3c399) = IO8(0x3c28b);
  IO8(0x3c410) = IO8(0x3c410) & 0x7f;
  return;
}
