/* @k10d gui_factory_build_icon_leaf @ 0x10495bd8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with four arguments, then passes the result to a second helper,
 *   returning the final value.
 * summary:
 *   The function forwards its first argument and three additional register values (r5, r6,
 *   r7) to gui_factory_new_icon_drawable. It then takes the return value of that call
 *   and passes it, along with the original first argument, to
 *   gui_factory_wrap_leaf. The return value of
 *   gui_factory_wrap_leaf is returned to the caller. The specific roles of
 *   the callees are unknown, so the operation is described mechanically as a two-step
 *   chained call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_icon_leaf(void *param_1,int param_2,void *param_3,void *param_4)

{
  int iVar1;
  
  iVar1 = gui_factory_new_icon_drawable(param_1,param_2,param_3,param_4);
  iVar1 = gui_factory_wrap_leaf(param_1,iVar1);
  return iVar1;
}
