/* @k10d retry_virtual_call_until_not_three_1036e532 @ 0x1036e532
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object and retries a helper call up to 5 times if it
 *   returns 3.
 * summary:
 *   The function first calls virtual slot 3 of the object at *(param_4 + 0x14). It then
 *   enters a loop calling call_handler_with_two_args with the provided parameters. If
 *   call_handler_with_two_args returns 3, the loop repeats up to 5 times. If the return
 *   value is still 3 after 5 retries, it returns 0; otherwise, it returns the last non-3
 *   value from call_handler_with_two_args.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int retry_virtual_call_until_not_three_1036e532(int handler_arg1,int handler_arg2,uint32_t handler_arg3,int vtbl_obj,uint32_t handler_arg5)

{
  int handler_ret;
  int retry_count;
  int *stack_slot;
  uint8_t local_buf [4];

  stack_slot = (int *)local_buf;
  retry_count = 0;
  do {
    /* virtual dispatch: vtable at *(vtbl_obj + 0x14), entry[2] (16-bit adj + 32-bit fn) */
    ((vtbl_entry *)(*(int *)(vtbl_obj + 0x14)))[2].fn(
        ((vtbl_entry *)(*(int *)(vtbl_obj + 0x14)))[2].adj + vtbl_obj);
    *stack_slot = handler_arg5;
    handler_ret = call_handler_with_two_args((void *)handler_arg1,handler_arg2,handler_arg3,vtbl_obj,*stack_slot);
    if (handler_ret != 3) break;
    retry_count = retry_count + 1;
  } while (retry_count < 5);
  if (handler_ret == 3) {
    handler_ret = 0;
  }
  return handler_ret;
}
