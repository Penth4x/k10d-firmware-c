/* @k10d gui_factory_build_bitmap_leaf @ 0x10495bb0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with four args, then passes the result to a second helper, returning the
 *   final value.
 * summary:
 *   The function forwards its first argument plus three additional register values (in_r5,
 *   in_r6, in_r7) to gui_factory_new_bitmap_drawable. It then passes the original first
 *   argument and the return value of the first call to
 *   gui_factory_wrap_leaf, returning that second result. No other
 *   operations or side effects are visible in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_bitmap_leaf(void *param_1,int r5_in,uint32_t r6_in,uint32_t r7_in)

{
  int iVar1;
  
  iVar1 = gui_factory_new_bitmap_drawable(param_1,r5_in,r6_in,r7_in);
  iVar1 = gui_factory_wrap_leaf(param_1,iVar1);
  return iVar1;
}
