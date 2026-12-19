/* @k10d gui_factory_build_rounded_rect @ 0x10495c2e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with six arguments, then passes the result to a second helper and
 *   returns its value.
 * summary:
 *   The function forwards param_1 plus four additional register/stack arguments to
 *   gui_factory_new_rounded_rect_drawable. It then passes param_1 and the first helper's return
 *   value to gui_factory_wrap_rounded_rect, returning that second result. No camera-
 *   specific behavior is evident from the pseudocode or unnamed callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_rounded_rect(void *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,ushort param_5,ushort param_6)

{
  int iVar1;
  
  iVar1 = gui_factory_new_rounded_rect_drawable(param_1,param_2,param_3,param_4,param_5,param_6);
  iVar1 = gui_factory_wrap_rounded_rect(param_1,iVar1);
  return iVar1;
}
