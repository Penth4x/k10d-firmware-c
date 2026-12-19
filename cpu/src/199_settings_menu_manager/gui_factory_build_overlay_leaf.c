/* @k10d gui_factory_build_overlay_leaf @ 0x10495d48
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions in sequence, passing the first result as the second argument
 *   to the second.
 * summary:
 *   The function takes a single pointer argument and an implicit second argument in r5. It
 *   calls gui_factory_new_overlay_drawable with the pointer and r5/r6, then passes the
 *   result and the original pointer to gui_factory_wrap_overlay_leaf, returning the
 *   final result. The specific roles of the callees are unknown, so the operation is
 *   described mechanically as a two-step chained call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_overlay_leaf(void *param_1,uint32_t r5_in,uint32_t r6_in)

{
  int iVar1;
  
  iVar1 = gui_factory_new_overlay_drawable(param_1,r5_in,r6_in);
  iVar1 = gui_factory_wrap_overlay_leaf(param_1,iVar1);
  return iVar1;
}
