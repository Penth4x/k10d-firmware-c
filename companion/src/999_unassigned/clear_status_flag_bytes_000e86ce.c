/* @k10d clear_status_flag_bytes_000e86ce @ 0x000e86ce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Zeroes a block of 7 bytes and clears specific bits in three adjacent flag bytes.
 * summary:
 *   The function writes zero to DAT_0003c390 through DAT_0003c396. It then clears bit 5 of
 *   DAT_0003c067, bit 7 of DAT_0003c07e, and bit 4 of DAT_0003c07f. If bit 0 of
 *   DAT_0003c02f is set, it additionally zeroes DAT_0003c3ab and DAT_0003c082. It finally
 *   zeroes DAT_0003c081. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_status_flag_bytes_000e86ce(void)

{
  IO8(0x3c390) = 0;
  IO8(0x3c391) = 0;
  IO8(0x3c392) = 0;
  IO8(0x3c393) = 0;
  IO8(0x3c394) = 0;
  IO8(0x3c395) = 0;
  IO8(0x3c396) = 0;
  IO8(0x3c067) = IO8(0x3c067) & 0xef;
  IO8(0x3c07e) = IO8(0x3c07e) & 0x7f;
  if ((IO8(0x3c02f) & 1) != 0) {
    IO8(0x3c3ab) = 0;
    IO8(0x3c082) = 0;
  }
  IO8(0x3c07f) = IO8(0x3c07f) & 0xdf;
  IO8(0x3c081) = 0;
  return;
}
