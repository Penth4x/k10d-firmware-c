/* @k10d gui_factory_build_icon_item @ 0x10495bc4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with four arguments, then passes the result to a second helper,
 *   returning the final value.
 * summary:
 *   The function forwards its first argument and the in-register values r5, r6, r7 to
 *   gui_factory_new_icon_drawable. It then passes the original first argument and the
 *   return value of that call to gui_factory_wrap_item, returning the
 *   result of the second call. No camera-specific behavior is evident from the pseudocode
 *   or the unnamed callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_icon_item(void *param_1,int param_2,void *param_3,void *param_4)

{
  int iVar1;
  
  iVar1 = gui_factory_new_icon_drawable(param_1,param_2,param_3,param_4);
  iVar1 = gui_factory_wrap_item(param_1,iVar1);
  return iVar1;
}
