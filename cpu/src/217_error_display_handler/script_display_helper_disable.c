/* @k10d call_single_helper_with_arg @ 0x104b52f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function, passing the first element of the input pointer as its
 *   argument.
 * summary:
 *   This function is a thin wrapper that dereferences the input pointer and passes the
 *   resulting value to osd_display_driver_disable. It performs no other operations or state
 *   changes. The specific role of the callee is unknown, so the wrapper's behavior is
 *   described mechanically.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_display_driver.h"

void script_display_helper_disable(int *param_1)

{
  osd_display_driver_disable((OsdDisplayDriver *)(uintptr_t)(*param_1));
  return;
}
