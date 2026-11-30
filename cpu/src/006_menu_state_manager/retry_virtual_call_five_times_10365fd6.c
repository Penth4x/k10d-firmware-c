/* @k10d retry_virtual_call_five_times_10365fd6 @ 0x10365fd6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 006_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Retries a virtual method call up to five times, returning success if the callee stops
 *   returning 3.
 * summary:
 *   The function loops up to 5 times, calling a virtual method on the object at param_4
 *   (slot 3, offset 0x14) and then calling call_handler_with_two_args with the original
 *   parameters plus param_5. If call_handler_with_two_args returns 3, the loop continues;
 *   otherwise it breaks. If the loop exhausts all 5 attempts with a return value of 3, the
 *   function returns 0; otherwise it returns the last non-3 value from
 *   call_handler_with_two_args.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int retry_virtual_call_five_times_10365fd6(int handler_ctx, int handler_arg2, uint32_t handler_arg3,
                                           cls_105576e0 *obj, uint32_t handler_arg5)

{
  int handler_ret;
  int attempt;

  attempt = 0;
  do {
    /* Virtual call: vtable at obj->field_0x14, entry [2] (offset 0x10),
       16-bit signed this-adjustment */
    ((vtbl_entry *)obj->field_0x14)[2].fn(
        (int)((vtbl_entry *)obj->field_0x14)[2].adj + (int)obj);
    handler_ret = call_handler_with_two_args((void *)handler_ctx, handler_arg2,
                                             handler_arg3, (int)obj, handler_arg5);
    if (handler_ret != 3) break;
    attempt++;
  } while (attempt < 5);
  if (handler_ret == 3) {
    handler_ret = 0;
  }
  return handler_ret;
}
