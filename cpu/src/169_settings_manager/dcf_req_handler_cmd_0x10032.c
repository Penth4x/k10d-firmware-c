/* @k10d dcf_req_handler_cmd_0x10032 @ 0x1047d7b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument of 0x10032.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 through unchanged and supplying the fixed value 0x10032 as the third parameter.
 *   No other operations, side effects, or state changes are visible in this function. The
 *   role of dcf_req_handler_reply_unsupported and the meaning of 0x10032 are not
 *   determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_req_handler_cmd_0x10032(uint32_t param_1,int *param_2)

{
  dcf_req_handler_reply_unsupported(param_1,param_2,0x10032);
  return;
}
