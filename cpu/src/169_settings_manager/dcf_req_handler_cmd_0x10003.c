/* @k10d dcf_req_handler_cmd_0x10003 @ 0x1047d744
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first two arguments and a constant third argument of
 *   0x10003.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x10003 as the third argument.
 *   No other operations or side effects are visible in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_req_handler_cmd_0x10003(uint32_t param_1,int *param_2)

{
  dcf_req_handler_reply_unsupported(param_1,param_2,0x10003);
  return;
}
