/* @k10d gui_factory_build_rect @ 0x10495c06
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the original arguments, then passes its result to a second helper
 *   and returns that.
 * summary:
 *   The function forwards param_1 plus several register/stack arguments to
 *   gui_factory_new_rect_drawable, takes the returned int, and passes it as the second
 *   argument to gui_factory_wrap_rect along with param_1. The final return
 *   value is the result of gui_factory_wrap_rect. No camera-specific
 *   behavior is evident from the pseudocode or the unnamed callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_rect(void *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                                    ushort param_5,ushort param_6)

{
  int iVar1;
  
  iVar1 = gui_factory_new_rect_drawable(param_1,param_2,param_3,param_4,param_5,param_6);
  iVar1 = gui_factory_wrap_rect(param_1,iVar1);
  return iVar1;
}
