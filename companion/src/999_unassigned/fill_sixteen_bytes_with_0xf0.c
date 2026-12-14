/* @k10d fill_sixteen_bytes_with_0xf0 @ 0x000e90fa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes the constant 0xf0 to sixteen consecutive bytes starting at DAT_0000009c.
 * summary:
 *   The function performs a simple store loop, setting DAT_0000009c through DAT_000000ab to
 *   0xf0. It has no parameters, no return value, and no callees. The role of the
 *   DAT_0000009c block is not determinable from this code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void fill_sixteen_bytes_with_0xf0(void)

{
  IO8(0x9c) = 0xf0;
  IO8(0x9d) = 0xf0;
  IO8(0x9e) = 0xf0;
  IO8(0x9f) = 0xf0;
  IO8(0xa0) = 0xf0;
  IO8(0xa1) = 0xf0;
  IO8(0xa2) = 0xf0;
  IO8(0xa3) = 0xf0;
  IO8(0xa4) = 0xf0;
  IO8(0xa5) = 0xf0;
  IO8(0xa6) = 0xf0;
  IO8(0xa7) = 0xf0;
  IO8(0xa8) = 0xf0;
  IO8(0xa9) = 0xf0;
  IO8(0xaa) = 0xf0;
  IO8(0xab) = 0xf0;
  return;
}
