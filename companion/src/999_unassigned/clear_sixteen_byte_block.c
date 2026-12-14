/* @k10d clear_sixteen_byte_block @ 0x000e9036
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets sixteen consecutive bytes at 0x9c-0xab to zero.
 * summary:
 *   The function performs a simple memset-like operation on a 16-byte region in low memory
 *   (0x9c-0xab). It has no arguments and no return value. No callees are invoked, and the
 *   specific role of this memory block is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_sixteen_byte_block(void)

{
  IO8(0x9c) = 0;
  IO8(0x9d) = 0;
  IO8(0x9e) = 0;
  IO8(0x9f) = 0;
  IO8(0xa0) = 0;
  IO8(0xa1) = 0;
  IO8(0xa2) = 0;
  IO8(0xa3) = 0;
  IO8(0xa4) = 0;
  IO8(0xa5) = 0;
  IO8(0xa6) = 0;
  IO8(0xa7) = 0;
  IO8(0xa8) = 0;
  IO8(0xa9) = 0;
  IO8(0xaa) = 0;
  IO8(0xab) = 0;
  return;
}
