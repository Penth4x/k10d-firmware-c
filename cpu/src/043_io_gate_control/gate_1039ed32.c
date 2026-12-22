/* @k10d gate_1039ed32 @ 0x1039eb66
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_mode_command)
 * unit: 043_io_gate_control (unit names are model-proposed)
 * purpose:
 *   Handles a switch of command codes 0x130001-0x130009 to update state fields and trigger
 *   mode transitions.
 * summary:
 *   The function acts as a command dispatcher, using param_2 to select one of nine cases.
 *   It modifies various offsets in the object pointed to by param_1, such as flags at 0xd8
 *   and 0xc5, and pointers at 0x48 and 0xc8. It calls helper functions like
 *   cuart_clear_flag_and_invoke_virtual_slot and clear_flag_and_invoke_virtual_10407630 to
 *   perform specific state changes or transitions based on the current mode stored at
 *   offset 0x38.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
#include "console_uart_driver_ops.h"
#include "shooting_ctrl_ops_b.h"
/* WARNING: Instruction at (ram,0x1039eb7e) overlaps instruction at (ram,0x1039eb7c)
    */

uint32_t gate_1039ed32(cls_10564150 *obj, uint32_t cmd_code, uint32_t *arg_ptr)

{
  uint32_t *current_target;
  int current_mode;
  char status_byte;
  uint32_t bit;

  switch (cmd_code) {
  case 0x130001:
    rtos_event_flag_set((RtosEventFlag *)(void *)(&obj->field_0xcc), 0x8);
    return 1;
  case 0x130002:
    obj->field_0xd8 = 1;
    bit = 0x10;
    break;
  case 0x130003:
    current_target = (uint32_t *)obj->field_0xc8;
    if ((current_target != (uint32_t *)0x0) && (arg_ptr == (uint32_t *)0x0)) {
      current_mode = obj->field_0x38;
      if ((current_mode == (int)obj->field_0x74) && (current_target == (uint32_t *)0x1)) {
        cuart_clear_flag_and_invoke_virtual_slot(obj->field_0x74);
      }
      else if ((current_mode == (int)obj->field_0x90) && (current_target == (uint32_t *)0x1)) {
        clear_flag_and_invoke_virtual_10407630(obj->field_0x90);
      }
      else if (current_mode == (int)obj->field_0x8c) {
        obj->field_0xc8 = 0;
        rtos_event_flag_set((RtosEventFlag *)(void *)(&obj->field_0xcc), 0x10000);
      }
      obj->field_0xc8 = 0;
      return 1;
    }
    if (arg_ptr == current_target) {
      return 1;
    }
    obj->field_0xc8 = (uintptr_t)(arg_ptr);
    obj->field_0x48 = (uintptr_t)(arg_ptr);
    bit = 0x8000000;
    break;
  case 0x130004:
    obj->field_0xc5 = arg_ptr != (uint32_t *)0x0;
    bit = 0x20;
    break;
  case 0x130005:
    if (arg_ptr == (uint32_t *)0x0) {
      return 1;
    }
    *arg_ptr = obj->field_0x98;
    return 1;
  case 0x130006:
    obj->field_0xc5 = arg_ptr != (uint32_t *)0x0;
    bit = 0x4000;
    break;
  case 0x130007:
    if (((obj->field_0x38 == obj->field_0x90) && (arg_ptr == (uint32_t *)0x3)) &&
       (current_mode = check_status_bit1(obj->field_0xbc), current_mode != 0)) {
      obj->field_0xd5 = 0;
      rtos_event_flag_set((RtosEventFlag *)(void *)(&obj->field_0xcc), 0x100);
      rtos_event_flag_set((RtosEventFlag *)(void *)(&obj->field_0xcc), 0x400000);
    }
    if (obj->field_0x38 != obj->field_0x78) {
      return 1;
    }
    status_byte = read_byte_at_offset_0x65(obj->field_0x78);
    if (status_byte != '\0') {
      return 1;
    }
    set_flag_at_offset_100_103a4c22(obj->field_0x78);
    obj->field_0xd5 = 0;
    bit = 0x100;
    break;
  case 0x130008:
    if (obj->field_0xd6 == '\0') {
      return 1;
    }
    cuart_store_pointer_at_offset_0x44(obj->field_0x8c, arg_ptr);
    obj->field_0x48 = 0x65;
    bit = 0x8000000;
    break;
  case 0x130009:
    obj->field_0x36 = arg_ptr == (uint32_t *)0x1;
    return 1;
  default:
    return 1;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)(&obj->field_0xcc), bit);
  return 1;
}
