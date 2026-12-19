/* @k10d gui_factory_build_numeric @ 0x10495cf2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the original arguments, then passes its result to a second helper
 *   and returns that.
 * summary:
 *   The function forwards param_1 and several register/stack values to
 *   gui_factory_new_numeric_drawable, takes the returned integer, and passes it along with
 *   param_1 to gui_factory_wrap_numeric, returning the final result. It acts as a
 *   thin two-step wrapper around the two callees. No camera-specific behavior is evident
 *   from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_numeric(void *param_1,int r5_in,uint32_t r6_in,uint32_t r7_in,uint8_t param_5,char param_6)

{
  int iVar1;
  
  iVar1 = gui_factory_new_numeric_drawable(param_1,r5_in,r6_in,r7_in,param_5,param_6);
  iVar1 = gui_factory_wrap_numeric(param_1,iVar1);
  return iVar1;
}
