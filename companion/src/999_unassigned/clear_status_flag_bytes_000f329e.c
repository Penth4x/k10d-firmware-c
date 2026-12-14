/* @k10d clear_status_flag_bytes_000f329e @ 0x000f329e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Zeroes a set of byte fields in two DAT blocks while preserving specific bits in two
 *   others.
 * summary:
 *   The function writes zero to a series of consecutive bytes at DAT_0003c4d0 through
 *   DAT_0003c4d7, DAT_0003c4db, DAT_0003c4de, DAT_0003c4df, DAT_0003c37d, and DAT_0003c37e.
 *   It masks DAT_0003c4d5 with 0x20 and DAT_0003c330 with 0xcf, clearing all other bits in
 *   those bytes. No MMIO writes or function calls are made; the role of the DAT globals is
 *   not determinable from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_status_flag_bytes_000f329e(void)

{
  IO8(0x3c4d0) = 0;
  IO8(0x3c4d1) = 0;
  IO8(0x3c4d2) = 0;
  IO8(0x3c4d3) = 0;
  IO8(0x3c4d4) = 0;
  IO8(0x3c4d5) = IO8(0x3c4d5) & 0x20;
  IO8(0x3c4d6) = 0;
  IO8(0x3c4d7) = 0;
  IO8(0x3c4db) = 0;
  IO8(0x3c4de) = 0;
  IO8(0x3c4df) = 0;
  IO8(0x3c37d) = 0;
  IO8(0x3c37e) = 0;
  IO8(0x3c330) = IO8(0x3c330) & 0xcf;
  return;
}
