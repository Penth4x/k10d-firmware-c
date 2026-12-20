/* @k10d af_pint_disp_screen_on_exit @ 0x10486c68
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions sequentially with the same object pointer argument.
 * summary:
 *   This function is a thin wrapper that passes its single parameter to
 *   svc_screen_clear_osd and then svc_screen_disable_display. It is
 *   virtual method slot 4 of class cls_105b2ed8. No side effects are visible beyond the
 *   calls to the two unnamed callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void af_pint_disp_screen_on_exit(cls_105b2ed8 *param_1)

{
  svc_screen_clear_osd((int)param_1);
  svc_screen_disable_display((int)param_1);
  return;
}
