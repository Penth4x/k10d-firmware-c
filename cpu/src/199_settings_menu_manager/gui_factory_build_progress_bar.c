/* @k10d gui_factory_build_progress_bar @ 0x10495d1a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with six arguments, then passes the result to a second helper, returning
 *   the final value.
 * summary:
 *   The function forwards its first argument and several register/stack values to
 *   gui_factory_new_progress_drawable, takes the returned integer, and passes it along with
 *   the original first argument to gui_factory_wrap_progress_bar. It returns the result
 *   of the second call. No camera-specific behavior is evident from the pseudocode or the
 *   unnamed callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_progress_bar(void *param_1,uint16_t r5_in,int r6_in,int r7_in,uint16_t param_5,uint16_t param_6)

{
  int iVar1;
  
  iVar1 = gui_factory_new_progress_drawable(param_1,r5_in,r6_in,r7_in,param_5,param_6);
  iVar1 = gui_factory_wrap_progress_bar(param_1,iVar1);
  return iVar1;
}
