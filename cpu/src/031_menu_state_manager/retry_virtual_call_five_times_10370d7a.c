/* @k10d retry_virtual_call_five_times_10370d7a @ 0x10370d7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 031_menu_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int retry_virtual_call_five_times_10370d7a(cls_10557fec *obj,int field_ptr,uint32_t buffer_addr,int dispatch_obj,uint32_t handler_arg)

{
  int handler_result;
  int retry_count;
  int stack_arg_buf;

  retry_count = 0;
  do {
    vtbl_entry *vtbl = (vtbl_entry *)(*(int *)(dispatch_obj + 0x14));
    vtbl[2].fn(vtbl[2].adj + dispatch_obj);
    stack_arg_buf = handler_arg;
    handler_result = call_handler_with_two_args((void *)obj,field_ptr,buffer_addr,dispatch_obj,stack_arg_buf);
    if (handler_result != 3) break;
    retry_count = retry_count + 1;
  } while (retry_count < 5);
  if (handler_result == 3) {
    handler_result = 0;
  }
  return handler_result;
}
