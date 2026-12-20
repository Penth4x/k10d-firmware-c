/* @k10d ura3_menu_on_enter @ 0x10489112
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls four helper functions on the object pointer and returns the pointer.
 * summary:
 *   The function takes an object pointer (param_1) and sequentially calls four other
 *   functions (svc_screen_reset_repeat, svc_screen_enable_display,
 *   ura3_menu_clear_ok_flag, ura3_menu_render) passing the same pointer to
 *   each. It then returns the original pointer. This pattern is typical of an
 *   initialization or setup routine for an object, where each helper configures a different
 *   aspect of the object's state. The function is virtual slot 3 of class cls_105b3658.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

int ura3_menu_on_enter(cls_105b3658 *param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)
{
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(param_1));
  ura3_menu_clear_ok_flag(param_1);
  ura3_menu_render((void *)param_1,(uint32_t)param_2,(uint32_t)param_3,(void *)(uint32_t)param_4);
  return (int)param_1;
}
