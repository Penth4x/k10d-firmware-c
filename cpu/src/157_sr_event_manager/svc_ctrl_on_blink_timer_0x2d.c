/* @k10d svc_ctrl_on_blink_timer_0x2d @ 0x1046d60c
 * ServiceCtrl: event 0x2d — 100-step blink/ramp timer on +0x4c/+0x50/+0x54; signals +0x44 bit 2 at >= 100.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint32_t svc_ctrl_on_blink_timer_0x2d(int param_1, int param_2)

{
  uint counter;
  int step;
  uint32_t timeout;

  if (param_2 != 0x2d) {
    return 0;
  }
  counter = *svc_ctrl_get_blink_counter(param_1);
  if (counter == (counter - ((int)counter >> 0x1f) & 0xfffffffe)) {
    /* Even step: increment ramp */
    set_flag_with_notify(*(void **)(svc_ctrl_get_blink_step(param_1)));
    step = *(int *)svc_ctrl_get_blink_counter(param_1);
    if (step < 0x14) {
      timeout = 0x14;
    }
    else if (step < 0x32) {
      timeout = 0x28;
    }
    else {
      if (99 < step) {
        set_flag_with_notify(*(void **)(svc_ctrl_get_blink_step(param_1)));
        set_flg_obj(svc_obj_get_done_flg(param_1), 0x2);
        goto done;
      }
      timeout = 100;
    }
  }
  else {
    /* Odd step: decrement ramp */
    clear_flag_with_notify(*(void **)(svc_ctrl_get_blink_step(param_1)));
    step = *(int *)svc_ctrl_get_blink_counter(param_1);
    if (step < 0x14) {
      timeout = 10;
    }
    else if (step < 0x32) {
      timeout = 0x14;
    }
    else {
      if (99 < step) {
        set_flag_with_notify(*(void **)(svc_ctrl_get_blink_step(param_1)));
        set_flg_obj(svc_obj_get_done_flg(param_1), 0x2);
        goto done;
      }
      timeout = 0x28;
    }
  }
  write_offset_to_object_field(*(uint32_t *)svc_ctrl_get_blink_timer_state(param_1), timeout);
  set_bit0_in_word_at_offset_0x18(*(uint32_t *)svc_ctrl_get_blink_timer_state(param_1));
done:
  *svc_ctrl_get_blink_counter(param_1) = *svc_ctrl_get_blink_counter(param_1) + 1;
  return 0;
}
