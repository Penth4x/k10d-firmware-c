/* @k10d gui_factory_build_bitmap_item @ 0x10495b9c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the original arguments, then passes the result to a second helper
 *   and returns its value.
 * summary:
 *   The function forwards param_1 and the incoming r5/r6/r7 registers to
 *   gui_factory_new_bitmap_drawable, then feeds the returned integer into
 *   gui_factory_wrap_item along with param_1, returning the final result.
 *   It acts as a thin two-step wrapper around the two callees. No camera-specific behavior
 *   is evident from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_bitmap_item(void *param_1,int r5_in,uint32_t r6_in,uint32_t r7_in)

{
  int iVar1;
  
  iVar1 = gui_factory_new_bitmap_drawable(param_1,r5_in,r6_in,r7_in);
  iVar1 = gui_factory_wrap_item(param_1,iVar1);
  return iVar1;
}
