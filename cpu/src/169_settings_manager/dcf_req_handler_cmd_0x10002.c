/* @k10d dcf_req_handler_cmd_0x10002 @ 0x1047d738
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with the two input arguments and a fixed constant 0x10002.
 * summary:
 *   The function is a thin wrapper that forwards param_1 and param_2 to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x10002 as a third argument.
 *   No local state is modified and no other side effects are visible. The role of the
 *   callee is unknown, so the camera subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_req_handler_cmd_0x10002(uint32_t param_1,int *param_2)

{
  dcf_req_handler_reply_unsupported(param_1,param_2,0x10002);
  return;
}
