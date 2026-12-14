/* @k10d clear_byte_range_at_0x3c390 @ 0x000f3332
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets a series of individual bytes in the 0x3c390-0x3c41e range to zero.
 * summary:
 *   The function performs a sequence of direct memory writes, setting specific byte offsets
 *   within the DAT_0003c390 to DAT_0003c41e region to 0. It does not call any other
 *   functions and has no other side effects. The specific purpose of this memory region is
 *   not determinable from the provided pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_byte_range_at_0x3c390(void)

{
  IO8(0x3c390) = 0;
  IO8(0x3c391) = 0;
  IO8(0x3c392) = 0;
  IO8(0x3c393) = 0;
  IO8(0x3c394) = 0;
  IO8(0x3c395) = 0;
  IO8(0x3c396) = 0;
  IO8(0x3c39b) = 0;
  IO8(0x3c39c) = 0;
  IO8(0x3c39d) = 0;
  IO8(0x3c39e) = 0;
  IO8(0x3c39f) = 0;
  IO8(0x3c3a0) = 0;
  IO8(0x3c3c9) = 0;
  IO8(0x3c3ca) = 0;
  IO8(0x3c412) = 0;
  IO8(0x3c413) = 0;
  IO8(0x3c414) = 0;
  IO8(0x3c415) = 0;
  IO8(0x3c416) = 0;
  IO8(0x3c417) = 0;
  IO8(0x3c418) = 0;
  IO8(0x3c419) = 0;
  IO8(0x3c41a) = 0;
  IO8(0x3c41b) = 0;
  IO8(0x3c41c) = 0;
  IO8(0x3c41d) = 0;
  IO8(0x3c41e) = 0;
  return;
}
