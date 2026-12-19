/* @k10d svc_run_blink_ramp_sequence @ 0x1047059c
 * ServiceCtrl: drives 100-step blink timer +0x4c/+0x50/+0x54 waiting on +0x44 bit 2.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t svc_run_blink_ramp_sequence(int param_1)

{
  void *timer_obj_a;
  void *timer_obj_b;

  timer_obj_a = (void *)get_or_init_sram_buffer_104277bc();
  timer_obj_a = (void *)read_table_entry_field(timer_obj_a, 0x31);
  set_flag_with_notify(timer_obj_a);
  check_kernel_call_success_10459fea(0xa);

  timer_obj_b = (void *)get_or_init_sram_buffer_104277bc();
  timer_obj_b = (void *)read_table_entry_field(timer_obj_b, 0x32);
  set_flag_with_notify(timer_obj_b);
  check_kernel_call_success_10459fea(0xa);

  set_flag2_with_notify(*(void **)svc_ctrl_get_blink_step(param_1));
  eventflag_clr_flg(svc_obj_get_done_flg(param_1), 2);
  *(uint32_t *)svc_ctrl_get_blink_counter(param_1) = 0;

  /* Start 100-step ramp: vtable[8](0x14, 1, 0) on blink timer sub-object */
  blink_timer_start_ramp(param_1, 0x14, 1, 0);

  twai_flg_obj(svc_obj_get_done_flg(param_1), 2, (void *)0x0, _DAT_105a2af0/*ROM*/);

  /* Stop ramp: vtable[5]() on blink timer sub-object */
  blink_timer_stop_ramp(param_1);

  check_kernel_call_success_10459fea(0x3e8);
  clear_flag_with_notify(*(void **)svc_ctrl_get_blink_step(param_1));
  check_kernel_call_success_10459fea(0xa);
  clear_flag_with_notify(timer_obj_b);
  check_kernel_call_success_10459fea(0xa);
  clear_flag_with_notify(timer_obj_a);
  return 1;
}
