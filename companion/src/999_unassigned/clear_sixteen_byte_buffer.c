/* @k10d clear_sixteen_byte_buffer @ 0x000e9098
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets sixteen consecutive bytes at 0x9c-0xab to 0xff.
 * summary:
 *   The function writes the value 0xff to sixteen consecutive memory locations starting at
 *   0x9c. It has no arguments and no return value. The specific role of this memory region
 *   is not determinable from the provided pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_sixteen_byte_buffer(void)

{
  IO8(0x9c) = 0xff;
  IO8(0x9d) = 0xff;
  IO8(0x9e) = 0xff;
  IO8(0x9f) = 0xff;
  IO8(0xa0) = 0xff;
  IO8(0xa1) = 0xff;
  IO8(0xa2) = 0xff;
  IO8(0xa3) = 0xff;
  IO8(0xa4) = 0xff;
  IO8(0xa5) = 0xff;
  IO8(0xa6) = 0xff;
  IO8(0xa7) = 0xff;
  IO8(0xa8) = 0xff;
  IO8(0xa9) = 0xff;
  IO8(0xaa) = 0xff;
  IO8(0xab) = 0xff;
  return;
}
