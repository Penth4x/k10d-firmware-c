/* @k10d update_short_at_offset_0x3cbf2 @ 0x000d45a4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally reads and updates a 16-bit value at offset 0x3cbf2 of the object pointed
 *   to by param_1.
 * summary:
 *   The function checks several global flag bytes (DAT_0003cc90, DAT_0003cb80,
 *   DAT_0003ce07, DAT_0003ce08, DAT_0003f259) to determine if an update should occur. If
 *   conditions are met, it reads a short from param_1 + 0x3cbf2 into _DAT_0003cc82 and
 *   either copies it to _DAT_0003cc80 or computes an average with _DAT_0003cc80. Under
 *   specific sign-mismatch conditions, it writes the computed average back to param_1 +
 *   0x3cbf2. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_short_at_offset_0x3cbf2(int param_1)

{
  if ((IO8(0x3cc90) == '\0') && (((BITS8(0x3cb80).b3 == 0) || ((BITS8(0x3ce07).b3 != 0))))) {
    param_1 = param_1 * 2;
    IO16(0x3cc82) = *(ushort *)(param_1 + 0x3cbf2);
    if (((BITS8(0x3ce07).b3 == 0)) || ((BITS8(0x3ce08).b6 != 0))) {
      IO16(0x3cc80) = *(ushort *)(param_1 + 0x3cbf2);
    }
    else {
      IO16(0x3cc84) = (short)((int)(short)IO16(0x3cc80) + (int)(short)IO16(0x3cc82) >> 1);
      if ((((BITS8(0x3f259).b3 != 0)) && (IO16(0x3cc84) < 1)) &&
         ((short)(IO16(0x3cc80) ^ IO16(0x3cc82)) < 0)) {
        *(short *)(param_1 + 0x3cbf2) = IO16(0x3cc84);
      }
    }
  }
  return;
}
