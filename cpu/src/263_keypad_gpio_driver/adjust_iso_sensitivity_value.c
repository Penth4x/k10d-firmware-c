/* @k10d adjust_iso_sensitivity_value @ 0x104ff166
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x104ff24e) overlaps instruction at (ram,0x104ff24c)
    */

#define QMIN_(v) (((v) < 100) ? 100u : (v))
#define QMAX_(v) (((v) > 10000) ? 10000u : (v))

/* Next JPEG quality (x100, 100..10000) for the fit-to-size loop by steps: pct = param_2 / param_3 x100.
 * Above 110 or below 90 a coarse step, 90..95 and 105..110 a fine step, 95..105 unchanged; the step
 * size shrinks as the quality *param_4 rises. Unsigned arithmetic as stock (stock 0x104ff166). */
void adjust_iso_sensitivity_value(uint32_t param_1,uint param_2,uint param_3,uint *param_4)

{
  uint pct;
  uint q;

  pct = (uint)(int)(((double)param_2 / (double)param_3) * 100.0);
  q = *param_4;
  if ((pct > 0x6e) || (pct < 0x5a)) {
    if (pct > 0x6e) {
      if (q >= 0x251c) {
        *param_4 = QMAX_(q + 50);
      }
      else {
        *param_4 = QMAX_(q + ((pct > 0x8c) ? 200u : 100u));
      }
    }
    else if (q < 0x1f40) {
      *param_4 = QMIN_(q - 200);
    }
    else if (q < 0x2328) {
      *param_4 = QMIN_(q - 50);
    }
    else if (q < 0x251c) {
      *param_4 = QMIN_(q - 30);
    }
    else {
      *param_4 = QMIN_(q - 100);
    }
  }
  else if ((pct > 0x69) || (pct < 0x5f)) {
    if (q < 0x1f40) {
      *param_4 = (pct > 0x69) ? QMIN_(q + 70) : QMAX_(q - 70);
    }
    else if (q < 0x2328) {
      *param_4 = (pct > 0x69) ? QMIN_(q + 50) : QMAX_(q - 50);
    }
    else {
      *param_4 = (pct > 0x69) ? QMIN_(q + 5) : QMAX_(q - 5);
    }
  }
  q = *param_4;
  if ((100 < q) && (q < 10000)) {
    return;
  }
  *param_4 = (q < 10000) ? 100 : 10000;
}
