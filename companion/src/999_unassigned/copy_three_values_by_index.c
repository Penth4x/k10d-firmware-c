/* @k10d copy_three_values_by_index @ 0x000df134
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies three source values into a destination triple selected by the input index.
 * summary:
 *   The function checks param_1 against eight specific values (0x1e, 0x32, 0x46, 0x5a,
 *   0x6e, 0x82, 0x96, 0xaa). For each match, it copies three consecutive bytes from
 *   DAT_0003c814/16/18 into a corresponding triple of destination bytes
 *   (DAT_0003c8d0/14/18, etc.). The destination offsets increase by 2 for each successive
 *   index value. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void copy_three_values_by_index(int param_1)

{
  if (param_1 == 0x1e) {
    IO16(0x3c8d0) = IO16(0x3c814);
    IO16(0x3c8e0) = IO16(0x3c816);
    IO16(0x3c8f0) = IO16(0x3c818);
  }
  if (param_1 == 0x32) {
    IO16(0x3c8d2) = IO16(0x3c814);
    IO16(0x3c8e2) = IO16(0x3c816);
    IO16(0x3c8f2) = IO16(0x3c818);
  }
  if (param_1 == 0x46) {
    IO16(0x3c8d4) = IO16(0x3c814);
    IO16(0x3c8e4) = IO16(0x3c816);
    IO16(0x3c8f4) = IO16(0x3c818);
  }
  if (param_1 == 0x5a) {
    IO16(0x3c8d6) = IO16(0x3c814);
    IO16(0x3c8e6) = IO16(0x3c816);
    IO16(0x3c8f6) = IO16(0x3c818);
  }
  if (param_1 == 0x6e) {
    IO16(0x3c8d8) = IO16(0x3c814);
    IO16(0x3c8e8) = IO16(0x3c816);
    IO16(0x3c8f8) = IO16(0x3c818);
  }
  if (param_1 == 0x82) {
    IO16(0x3c8da) = IO16(0x3c814);
    IO16(0x3c8ea) = IO16(0x3c816);
    IO16(0x3c8fa) = IO16(0x3c818);
  }
  if (param_1 == 0x96) {
    IO16(0x3c8dc) = IO16(0x3c814);
    IO16(0x3c8ec) = IO16(0x3c816);
    IO16(0x3c8fc) = IO16(0x3c818);
  }
  if (param_1 == 0xaa) {
    IO16(0x3c8de) = IO16(0x3c814);
    IO16(0x3c8ee) = IO16(0x3c816);
    IO16(0x3c8fe) = IO16(0x3c818);
  }
  return;
}
