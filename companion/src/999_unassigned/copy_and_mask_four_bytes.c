/* @k10d copy_and_mask_four_bytes @ 0x000ed732
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies four byte values to a destination block and then masks/sets bits in the source
 *   bytes.
 * summary:
 *   The function reads four bytes from DAT_00000401, DAT_00000501, DAT_00000403, and
 *   DAT_00000503, storing them into DAT_0003c208, DAT_0003c20a, DAT_0003c209, and
 *   DAT_0003c20b respectively. It then modifies the original source bytes by applying
 *   bitwise AND and OR operations with constants 0x50, 0xaf, 0x9f, and 0x60. No callees are
 *   invoked, and the role of the specific data registers is not determinable from the
 *   pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void copy_and_mask_four_bytes(void)

{
  byte bVar1;
  
  IO8(0x3c208) = IO8(0x401);
  IO8(0x3c20a) = IO8(0x501);
  IO8(0x3c209) = IO8(0x403);
  IO8(0x3c20b) = IO8(0x503);
  bVar1 = IO8(0x401);
  IO8(0x401) = bVar1 & 0x50;
  bVar1 = IO8(0x501);
  IO8(0x501) = bVar1 | 0xaf;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 & 0x9f;
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 | 0x60;
  return;
}
