/* @k10d step_toward_target_values @ 0x000dc9bc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Increments or decrements three state variables by one to approach target values, then
 *   shifts them left by 8 bits into output globals.
 * summary:
 *   If param_1 is zero, the function initializes three state variables (_DAT_0003f596,
 *   _DAT_0003f598, _DAT_0003f59a) from source globals (_DAT_0003c814, _DAT_0003c816,
 *   _DAT_0003c818). Otherwise, it adjusts each state variable by +1 or -1 to move it toward
 *   the corresponding target parameter (param_2, param_3, param_4). Finally, it writes the
 *   shifted values (<< 8) to output globals _DAT_0003c830, _DAT_0003c834, and
 *   _DAT_0003c880. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void step_toward_target_values(int param_1,int param_2,int param_3,int param_4)

{
  if (param_1 == 0) {
    IO16(0x3f596) = IO16(0x3c814);
    IO16(0x3f598) = IO16(0x3c816);
    IO16(0x3f59a) = IO16(0x3c818);
  }
  else {
    if (IO16(0x3f596) != param_2) {
      if (IO16(0x3f596) < param_2) {
        IO16(0x3f596) = IO16(0x3f596) + 1;
      }
      else {
        IO16(0x3f596) = IO16(0x3f596) + -1;
      }
    }
    if (IO16(0x3f598) != param_3) {
      if (IO16(0x3f598) < param_3) {
        IO16(0x3f598) = IO16(0x3f598) + 1;
      }
      else {
        IO16(0x3f598) = IO16(0x3f598) + -1;
      }
    }
    if (IO16(0x3f59a) != param_4) {
      if (IO16(0x3f59a) < param_4) {
        IO16(0x3f59a) = IO16(0x3f59a) + 1;
      }
      else {
        IO16(0x3f59a) = IO16(0x3f59a) + -1;
      }
    }
  }
  IO32(0x3c830) = (int)IO16(0x3f596) << 8;
  IO32(0x3c834) = (int)IO16(0x3f598) << 8;
  IO32(0x3c880) = (int)IO16(0x3f59a) << 8;
  return;
}
