/* @k10d initialize_object_with_four_helpers_10489112 @ 0x10489112
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls four helper functions on the object pointer and returns the pointer.
 * summary:
 *   The function takes an object pointer (param_1) and sequentially calls four other
 *   functions (svc_screen_reset_repeat, svc_screen_enable_display,
 *   clear_flag_at_offset_0x50_104894f6, sibling_item_register) passing the same pointer to
 *   each. It then returns the original pointer. This pattern is typical of an
 *   initialization or setup routine for an object, where each helper configures a different
 *   aspect of the object's state. The function is virtual slot 3 of class cls_105b3658.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

int initialize_object_with_four_helpers_10489112(cls_105b3658 *param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)
{
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(param_1));
  clear_flag_at_offset_0x50_104894f6(param_1);
  sibling_item_register((void *)param_1,(uint32_t)param_2,(uint32_t)param_3,(void *)(uint32_t)param_4);
  return (int)param_1;
}
