/* @k10d dcf_req_handler_cmd_0x1000e @ 0x1047d828
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument 0x1000e.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 unchanged and appending the constant 0x1000e as a third parameter. No other
 *   operations, side effects, or state changes are visible in this function itself. The
 *   role of dcf_req_handler_reply_unsupported is unknown, so the camera subsystem cannot be
 *   determined from this code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_req_handler_cmd_0x1000e(uint32_t param_1,int *param_2)

{
  dcf_req_handler_reply_unsupported(param_1,param_2,0x1000e);
  return;
}
