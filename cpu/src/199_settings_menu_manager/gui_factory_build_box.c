/* @k10d gui_factory_build_box @ 0x10495bec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with four arguments, then passes the result to a second helper,
 *   returning the final value.
 * summary:
 *   The function forwards its first argument plus three additional register values (r5, r6,
 *   r7) to gui_factory_new_box_drawable. It then passes the original first argument
 *   and the return value of that call to gui_factory_wrap_box, returning
 *   the second helper's result. No other side effects or globals are touched in this
 *   function.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_box(void *param_1,int r5_in,uint32_t r6_in,uint32_t r7_in)

{
  int iVar1;
  
  iVar1 = gui_factory_new_box_drawable(param_1,r5_in,r6_in,r7_in);
  iVar1 = gui_factory_wrap_box(param_1,iVar1);
  return iVar1;
}
