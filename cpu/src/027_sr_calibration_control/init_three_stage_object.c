/* @k10d init_three_stage_object @ 0x1036f05e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling a helper three times with incrementing indices and
 *   setting status flags on success.
 * summary:
 *   The function clears two byte fields in the object (offsets 0x2e and 0xb9). It then
 *   calls retry_operation_five_times_1036f156 three times with indices 0, 1, and 2, passing
 *   fixed SDRAM pointers (0x80015d04, 0x80015af0, 0x800158dc). If all calls succeed, it
 *   sets the flag at offset 0x2e to 1. Finally, it calls
 *   dispatch_event_with_state_check_1036f384, performs a virtual call via vtable slot at
 *   offset 0x44, and calls ui_screen_request_sync_code4 with a pointer from offset 0x2c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void init_three_stage_object(cls_10557f3c *obj)

{
  uint32_t stk_frame[10];   /* frame slots Ghidra left untyped (stack0xffffffd8..) */
  int retry_result;
  uint32_t *stage_param_ptr;
  uint32_t *stack_arg_buf;

  obj->field_0xb8 = 0;
  obj->field_0xb9 = 0;
  stage_param_ptr = (uint32_t *)((int)obj + 0xa8);
  stack_arg_buf = (uint32_t *)((uint8_t *)stk_frame + 0x0); /* stack arg area for 5th/6th call args */
  retry_result = retry_operation_five_times_1036f156((void *)obj, 0, stage_param_ptr,
                                                     0x80015d04/*SDRAM*/,
                                                     0x80015af0/*SDRAM*/,
                                                     0x800158dc/*SDRAM*/);
  if (retry_result == 0) {
    obj->field_0xb9 = 1;
    stack_arg_buf[0] = 0x80015af0/*SDRAM*/;
    stack_arg_buf[1] = 0x800158dc/*SDRAM*/;
    retry_result = retry_operation_five_times_1036f156((void *)obj, 1, stage_param_ptr,
                                                       0x80015d04/*SDRAM*/,
                                                       stack_arg_buf[0],
                                                       stack_arg_buf[1]);
    if (retry_result == 0) {
      stack_arg_buf[0] = 0x80015af0/*SDRAM*/;
      stack_arg_buf[1] = 0x800158dc/*SDRAM*/;
      retry_result = retry_operation_five_times_1036f156((void *)obj, 2, stage_param_ptr,
                                                         0x80015d04/*SDRAM*/,
                                                         stack_arg_buf[0],
                                                         stack_arg_buf[1]);
      if (retry_result == 0) {
        obj->field_0xb8 = 1;
      }
    }
  }
  dispatch_event_with_state_check_1036f384(obj, 0);
  (((vtbl_entry *)(obj->field_0x0))[8].fn)((int)((vtbl_entry *)(obj->field_0x0))[8].adj + (int)obj);
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)(void *)obj->field_0x2c);
  return;
}
