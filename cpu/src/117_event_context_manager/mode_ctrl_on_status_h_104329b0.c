/* @k10d mode_ctrl_on_status_h_104329b0 @ 0x104329b0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Handles the 'H' status event by setting a flag and initializing two cls_1059f170
 *   objects with specific parameters.
 * summary:
 *   The function first calls set_flag_if_param_in_range_or_fields_nonzero and sets a byte
 *   at offset 0x2c of the object to 1. It then calls call_two_helpers_with_flag and
 *   resubmit_cpucom_context. If a flag at offset 0x9e is clear, it sets it based on offset
 *   0x9c, creates two instances of cls_1059f170 on the stack, and configures them using
 *   ec_store_value_to_pointer_1043309c (with values 2 and 3) and other setters. It finally
 *   calls set_flg_obj and clone_object_with_sem_guard. The caller mode_ctrl_on_event
 *   identifies this as the handler for event 0xa0009 ('H' status).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "top_lcd_ctrl.h"
#include "event_context_ops.h"

void mode_ctrl_on_status_h_104329b0(int param_1,void *param_2)

{
  uint8_t buf[0x34];
  cls_1059f170 *pObj1;
  cls_1059f170 *pObj2;

  set_flag_if_param_in_range_or_fields_nonzero(param_1,(int)param_2);
  *(uint8_t *)(param_1 + 0x2c) = 1;
  top_lcd_ctrl_set_backlight((TopLcdCtrl *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x34))),(uint8_t)(uintptr_t)(param_2),(int)(1));
  resubmit_cpucom_context(*(uint32_t *)(param_1 + 0x30));
  if (*(char *)(param_1 + 0x9e) == '\0') {
    *(bool *)(param_1 + 0x9e) = *(char *)(param_1 + 0x9c) != '\0';
    pObj1 = (cls_1059f170 *)buf;
    pObj2 = (cls_1059f170 *)(buf + 0x14);
    cls_1059f170_new(pObj1);
    cls_1059f170_new(pObj2);
    *(uint32_t *)(buf + 0x28) = param_1 + 0x20;
    buf[0x2c] = 0;
    *(uint32_t *)(buf + 0x30) = (uint32_t)0x0;
    ec_store_value_to_pointer_1043309c((uint32_t *)pObj1, 2);
    ec_write_field_at_offset_four_104330a0(pObj1,0);
    ec_store_value_at_offset_eight_104330a6(pObj1,0);
    ec_set_byte_at_offset_0xc(pObj1,0);
    ec_store_value_to_pointer_1043309c((uint32_t *)pObj2, 3);
    ec_write_field_at_offset_four_104330a0(pObj2,0);
    ec_store_value_at_offset_eight_104330a6(pObj2,0);
    ec_set_byte_at_offset_0xc(pObj2,0);
    buf[0x2c] = 1;
    *(uint32_t *)(buf + 0x30) = (uint32_t)param_2;
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x500);
    mode_ctrl_on_status_h_10432030(param_1);
    clone_object_with_sem_guard(param_1,buf);
    cls_1059f170_destructor(pObj2,2);
    cls_1059f170_destructor(pObj1,2);
  }
  return;
}