/* @k10d retry_virtual_call_until_success_1036ad06 @ 0x1036ad06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 016_settings_menu_init (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int retry_virtual_call_until_success_1036ad06(cls_10557ba8 *obj,int handler_id,uint32_t handler_arg,int vtbl_obj,uint32_t stack_arg)

{
  int result;
  int retry_count;

  retry_count = 0;
  do {
    ((vtbl_entry *)(*(int *)(vtbl_obj + 0x14)))[2].fn(
        (int)((vtbl_entry *)(*(int *)(vtbl_obj + 0x14)))[2].adj + vtbl_obj);
    result = call_handler_with_two_args((void *)obj, handler_id, handler_arg, vtbl_obj, stack_arg);
    if (result != 3) break;
    retry_count = retry_count + 1;
  } while (retry_count < 5);
  if (result == 3) {
    result = 0;
  }
  return result;
}
