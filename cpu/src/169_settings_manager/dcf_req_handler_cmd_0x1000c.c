/* @k10d dcf_req_handler_cmd_0x1000c @ 0x1047d80c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a fixed third
 *   parameter of 0x1000c.
 * summary:
 *   This is a thin wrapper that passes param_1 and param_2 through to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x1000c as the third argument.
 *   No other operations, side effects, or state changes are visible in this function. The
 *   role of dcf_req_handler_reply_unsupported is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_req_handler_cmd_0x1000c(uint32_t param_1,int *param_2)

{
  dcf_req_handler_reply_unsupported(param_1,param_2,0x1000c);
  return;
}
