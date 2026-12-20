/* @k10d call_two_init_helpers_1051f242 @ 0x1051f242
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with the same object pointer as argument.
 * summary:
 *   This function takes a single pointer argument and passes it sequentially to
 *   svc_screen_clear_osd and svc_screen_disable_display. It is
 *   virtual method slot 4 of class cls_105d6e14. No other operations, memory accesses, or
 *   side effects are visible in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

void call_two_init_helpers_1051f242(cls_105d6e14 *param_1)

{
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_disable_display((SvcScreenBase *)(uintptr_t)((int)param_1));
  return;
}
