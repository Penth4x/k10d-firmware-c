/* @k10d retry_operation_five_times_1036f156 @ 0x1036f156
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int retry_operation_five_times_1036f156(cls_10557f3c *obj, uint32_t event_id, void *stage_param,
                uint32_t sram_base, uint32_t payload_word_a, uint32_t payload_word_b)

{
  int dispatch_result;
  int attempt;
  uint32_t *stack_arg;
  uint8_t stack_arg_buf[20];

  stack_arg = (uint32_t *)stack_arg_buf;
  attempt = 0;
  do {
    invoke_virtual_slot_two_on_four_objects_1036b766();
    stack_arg[0] = payload_word_a;
    stack_arg[3] = 3;
    stack_arg[1] = payload_word_b;
    stack_arg[2] = 0xffffffff;
    /* byte at offset 0x13: live value from SDRAM, passed as 9th arg */
    *(uint8_t *)((int)stack_arg + 0x13) = DAT_800043a0/*SDRAM*/;
    dispatch_result = dispatch_event_with_payload_1036b92c((void *)obj, event_id, stage_param,
                         sram_base, stack_arg[0], stack_arg[1], stack_arg[2],
                         stack_arg[3], *(uint8_t *)((int)stack_arg + 0x13));
    if (dispatch_result != 3) break;
    attempt = attempt + 1;
  } while (attempt < 5);
  if (dispatch_result == 3) {
    dispatch_result = 0;
  }
  return dispatch_result;
}
