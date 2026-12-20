/* @k10d initialize_object_with_four_helpers_1051f21a @ 0x1051f21a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls four helper functions on the object pointer and returns the pointer.
 * summary:
 *   The function takes a single object pointer (param_1) and sequentially calls four
 *   callees: svc_screen_reset_repeat, svc_screen_enable_display,
 *   clear_flag_at_offset_0x50_1051f602, and dispatch_mode_transition_sequence, passing the
 *   pointer to each. It then returns the original pointer. This pattern is typical of an
 *   initialization or setup routine for an object, possibly a virtual method (slot 3) that
 *   configures internal state via these helpers. No specific camera subsystem behavior is
 *   evident from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"
#include "ura4_menu.h"

int initialize_object_with_four_helpers_1051f21a(cls_105d6e14 *param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)
{
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(param_1));
  ura4_menu_clear_exec_armed((Ura4MenuScreen *)(void *)param_1);
  ura4_menu_render_and_exec((Ura4MenuScreen *)(void *)param_1, (uint32_t)param_2, (uint32_t)param_3, (void *)(uint32_t)param_4);
  return (int)param_1;
}
