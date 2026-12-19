/* @k10d gui_factory_build_text_centered @ 0x10495d8a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the original parameters, then passes its result to a second helper
 *   and returns that result.
 * summary:
 *   The function forwards param_1 and several register/stack arguments to
 *   gui_factory_new_text_centered_drawable, takes the returned integer, and passes it along with
 *   param_1 to gui_factory_wrap_text. It returns the final value from
 *   gui_factory_wrap_text. No camera-specific behavior is evident from the
 *   pseudocode or the unnamed callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_text_centered(void *param_1,int r5_in,uint32_t r6_in,uint32_t r7_in,ushort param_5)

{
  int iVar1;
  
  iVar1 = gui_factory_new_text_centered_drawable(param_1,r5_in,r6_in,r7_in,param_5);
  iVar1 = gui_factory_wrap_text(param_1,iVar1);
  return iVar1;
}
