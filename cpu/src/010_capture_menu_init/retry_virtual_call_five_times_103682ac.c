/* @k10d retry_virtual_call_five_times_103682ac @ 0x103682ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 010_capture_menu_init (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int retry_virtual_call_five_times_103682ac(cls_105579a8 *obj, int field_ptr, uint32_t data_buf, int vtbl_obj, uint32_t mode_val)

{
  int handler_result;
  int retry_count;

  retry_count = 0;
  do {
    /* virtual dispatch: vtable at vtbl_obj+0x14, entry[2], 16-bit signed this-adjust */
    ((vtbl_entry *)(*(int *)(vtbl_obj + 0x14)))[2].fn(
        ((vtbl_entry *)(*(int *)(vtbl_obj + 0x14)))[2].adj + vtbl_obj);
    handler_result = call_handler_with_two_args((void *)obj, field_ptr, data_buf, vtbl_obj, mode_val);
    if (handler_result != 3) break;
    retry_count = retry_count + 1;
  } while (retry_count < 5);
  if (handler_result == 3) {
    handler_result = 0;
  }
  return handler_result;
}
