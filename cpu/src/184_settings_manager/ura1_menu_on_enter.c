/* @k10d ura1_menu_on_enter @ 0x104883fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling seven helper functions and clearing a byte at offset
 *   0x53.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls a sequence of seven
 *   functions: svc_screen_reset_repeat, ura1_menu_set_dirty (with second arg 0),
 *   ura1_menu_load_flags, svc_screen_enable_display, ura1_menu_clear_ok_flag,
 *   ura1_menu_clear_lr_flag, and ura1_menu_render. It also
 *   writes 0 to the byte at offset 0x53 of the object. The function returns the input
 *   pointer. The specific roles of the callees are unknown, so the operation is described
 *   mechanically as a multi-step initialization or setup routine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

int ura1_menu_on_enter(cls_105b3370 *param_1)

{
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)param_1));
  ura1_menu_set_dirty(param_1,0);
  ura1_menu_load_flags((int *)param_1);
  param_1->field_0x53 = 0;
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(param_1));
  ura1_menu_clear_ok_flag(param_1);
  ura1_menu_clear_lr_flag(param_1);
  ura1_menu_render((uint32_t *)param_1);
  return (int)param_1;
}
