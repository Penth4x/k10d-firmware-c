/* @k10d init_object_with_two_helpers_10489bd6 @ 0x10489bd6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions and zeroing two fields at offsets
 *   0x60 and 0x68.
 * summary:
 *   The function takes an object pointer (param_1), calls svc_screen_reset_repeat and
 *   svc_screen_enable_display with that pointer, then writes 0 to the byte at offset 0x68 and
 *   calls set_flg_obj on the 4-byte field at offset 0x60. It returns the original pointer.
 *   The callees' roles are unknown, so the specific subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

cls_105b3928 * init_object_with_two_helpers_10489bd6(cls_105b3928 *param_1)

{
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(param_1));
  param_1->field_0x68 = 0;
  set_flg_obj(&((uint32_t *)&(param_1->field_0x60))[0], 0x1);
  return param_1;
}
