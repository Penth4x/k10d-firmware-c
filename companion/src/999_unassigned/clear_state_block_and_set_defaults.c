/* @k10d clear_state_block_and_set_defaults @ 0x000ca672
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Zeroes a 16-byte block of globals, sets three bytes to 4, clears a bit in another
 *   global, and sets three bytes to 0x40.
 * summary:
 *   The function performs a series of direct writes to global variables in the 0x0003c4xx
 *   range. It initializes most of the block to 0, sets DAT_0003c452, DAT_0003c453, and
 *   DAT_0003c454 to 4, and sets DAT_0003c48a, DAT_0003c48b, and DAT_0003c48c to 0x40. It
 *   also clears bit 3 of DAT_0003c4d0 and zeroes DAT_0003c041. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_state_block_and_set_defaults(void)

{
  IO8(0x3c44a) = 0;
  IO8(0x3c44b) = 0;
  IO8(0x3c44c) = 0;
  IO8(0x3c44d) = 0;
  IO8(0x3c44e) = 0;
  IO8(0x3c44f) = 0;
  IO8(0x3c450) = 0;
  IO8(0x3c451) = 0;
  IO8(0x3c452) = 4;
  IO8(0x3c453) = 4;
  IO8(0x3c454) = 4;
  IO8(0x3c455) = 0;
  IO8(0x3c456) = 0;
  IO8(0x3c457) = 0;
  IO8(0x3c458) = 0;
  IO8(0x3c4d0) = IO8(0x3c4d0) & 0xdf;
  IO8(0x3c041) = 0;
  IO8(0x3c48a) = 0x40;
  IO8(0x3c48b) = 0x40;
  IO8(0x3c48c) = 0x40;
  return;
}
