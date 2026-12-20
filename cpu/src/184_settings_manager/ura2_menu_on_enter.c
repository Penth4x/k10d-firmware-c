/* @k10d ura2_menu_on_enter @ 0x10488ac6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls six helper functions sequentially on the object pointer and returns it.
 * summary:
 *   The function takes a single object pointer (param_1) and passes it to five distinct
 *   callee functions in a fixed order: ura2_menu_set_dirty (with a second argument of
 *   0), svc_screen_reset_repeat, svc_screen_enable_display, ura2_menu_clear_ok_flag,
 *   ura2_menu_clear_lr_flag, and ura2_menu_render. It then returns the
 *   original pointer. This pattern is typical of an initialization or setup routine for a
 *   class instance, where each helper configures a specific subsystem or field of the
 *   object. The function is identified as virtual method slot 3 of class cls_105b34ec.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

cls_105b34ec * ura2_menu_on_enter(cls_105b34ec *param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)
{
  ura2_menu_set_dirty(param_1,0);
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(param_1));
  ura2_menu_clear_ok_flag(param_1);
  ura2_menu_clear_lr_flag(param_1);
  ura2_menu_render((uint32_t *)param_1, (uint32_t)param_2, (uint32_t)param_3, (void *)(uint32_t)param_4);
  return param_1;
}
