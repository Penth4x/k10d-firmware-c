/* @k10d binary_search_lookup_table @ 0x104ff07a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Performs a binary search on a 100-entry table to find the index where a value matches
 *   or exceeds a threshold.
 * summary:
 *   The function initializes state via four helper calls, then executes a binary search
 *   loop between indices 1 and 100. It compares table entries (located at a fixed offset)
 *   against a value derived from normalize_fixed_point_value_105448ac. The result is stored
 *   in param_4 multiplied by 100, suggesting a percentage or scaled value output.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* Next JPEG quality (x100) for the fit-to-size loop when the encode came out far under target: binary
 * search of the 101-entry table at 0x80011188 for the size ratio (param_2 / param_3, x1000).
 * Stock's double operations in stock's order. */
void binary_search_lookup_table(uint32_t param_1,uint param_2,uint param_3,uint *param_4)

{
  uint y;
  uint lo;
  uint hi;
  uint mid;
  uint v;

  y = (uint)(int)(((double)param_2 / (double)param_3) * 1000.0);
  lo = 0;
  hi = 100;
  *param_4 = *param_4 / 100;
  do {
    mid = (uint)((int)(lo + hi) / 2);
    *param_4 = mid;
    if (mid == 0) {
      *param_4 = 1;
      break;
    }
    if (mid == 100) break;
    v = ((uint *)0x80011188)[mid];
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
