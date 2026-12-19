/* @k10d svc_ctrl_on_blink_timer_0x2d @ 0x1046d60c
 * ServiceCtrl: event 0x2d — 100-step blink/ramp timer on +0x4c/+0x50/+0x54; signals +0x44 bit 2 at >= 100.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint32_t svc_ctrl_on_blink_timer_0x2d(int raw_self, int arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  uint counter;
  int step;
  uint32_t timeout;

  if (arg2 != 0x2d) {
    return 0;
  }
  counter = self->blink_counter;
  if (counter == (counter - ((int)counter >> 0x1f) & 0xfffffffe)) {
    /* Even step: increment ramp */
    set_flag_with_notify(self->blink_flag);
    step = (int)self->blink_counter;
    if (step < 0x14) {
      timeout = 0x14;
    }
    else if (step < 0x32) {
      timeout = 0x28;
    }
    else {
      if (99 < step) {
        set_flag_with_notify(self->blink_flag);
        set_flg_obj(self->done_flg, 0x2);
        goto done;
      }
      timeout = 100;
    }
  }
  else {
    /* Odd step: decrement ramp */
    clear_flag_with_notify(self->blink_flag);
    step = (int)self->blink_counter;
    if (step < 0x14) {
      timeout = 10;
    }
    else if (step < 0x32) {
      timeout = 0x14;
    }
    else {
      if (99 < step) {
        set_flag_with_notify(self->blink_flag);
        set_flg_obj(self->done_flg, 0x2);
        goto done;
      }
      timeout = 0x28;
    }
  }
  write_offset_to_object_field(self->blink_timer_state, timeout);
  set_bit0_in_word_at_offset_0x18(self->blink_timer_state);
done:
  self->blink_counter = self->blink_counter + 1;
  return 0;
}
