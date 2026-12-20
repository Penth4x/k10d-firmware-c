/* @k10d initialize_object_three_steps @ 0x1048aa54
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions on the object pointer and returns the pointer unchanged.
 * summary:
 *   The function takes a single object pointer (param_1), passes it to three callees
 *   (svc_screen_reset_repeat, svc_screen_enable_display, call_0x1048c3f4) in sequence, and
 *   returns the same pointer. It is virtual slot 3 of class cls_105b3ae4. The specific
 *   roles of the callees are unknown, so the operation is described mechanically as a
 *   three-step initialization or setup sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

cls_105b3ae4 * initialize_object_three_steps(cls_105b3ae4 *param_1)

{
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(param_1));
  call_0x1048c3f4((int)param_1);
  return param_1;
}
