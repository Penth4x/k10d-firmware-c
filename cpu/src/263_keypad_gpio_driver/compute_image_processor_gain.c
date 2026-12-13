/* @k10d compute_image_processor_gain @ 0x104fedc4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Calculates a gain or exposure value for the image processor based on input parameters
 *   and a lookup table.
 * summary:
 *   The function takes two parameters and a pointer for the result. It calls helper
 *   functions to retrieve values, then performs a binary search on a lookup table (indexed
 *   by values 1-100) to find a matching entry. The result is scaled by 100 and clamped
 *   between 100 and 10000. It also handles a specific case where a value exceeds 0xc1,
 *   returning 10000 directly. The logic suggests it is determining a sensor gain or
 *   exposure compensation value for the image pipeline.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* Next JPEG quality (x100: 100..10000) for the fit-to-size loop, from the size the last encode produced
 * (param_3) against the target (param_2). Within +-10% of the target: unchanged. Far over: a fixed
 * 6th-order fit of quality to the size ratio; far under: binary search of the 101-entry table at
 * 0x80010ff4 (size ratio x1000 per quality step). Stock's double operations in stock's order. */
void compute_image_processor_gain(uint32_t param_1,uint param_2,uint param_3,uint *param_4)

{
  double x;
  double x2;
  double t;
  double w;
  double a;
  uint pct;
  uint y;
  uint lo;
  uint hi;
  uint mid;
  uint v;

  x = (double)param_2 / (double)param_3;
  pct = (uint)(int)(x * 100.0);
  if ((pct <= 0x6e) && (0x5a <= pct)) {
    return;
  }
  if (x > 2.0) {
    *param_4 = 10000;
    return;
  }
  if ((0x2e < pct) && ((param_2 >> 1) < param_3)) {
    if (0xc1 < pct) {
      *param_4 = 10000;
      return;
    }
    x2 = x * x;
    t = 630.06 * x - 49.384;
    w = 1238.6 * x * x2 - 1198.0 * x * x;
    a = (-27.893 * x + 220.75) * x * x2;
    a = (a - 719.19 * x * x) * x2;
    v = (uint)(int)(((a + w) + t) * 100.0);
    *param_4 = v;
    if ((100 < v) && (v < 10000)) {
      return;
    }
    *param_4 = (v < 10000) ? 100 : 10000;
    return;
  }
  y = (uint)(int)(x * 1000.0);
  lo = 0;
  hi = 100;
  do {
    mid = (uint)((int)(lo + hi) / 2);
    *param_4 = mid;
    if (mid == 0) {
      *param_4 = 1;
      break;
    }
    if (mid == 100) break;
    v = ((uint *)0x80010ff4)[mid];
    if (v < y) {
      lo = (mid + 1) & 0xff;
    }
    else {
      if (v <= y) break;
      hi = (mid - 1) & 0xff;
    }
  } while ((int)lo < (int)hi);
  *param_4 = *param_4 * 100;
}
