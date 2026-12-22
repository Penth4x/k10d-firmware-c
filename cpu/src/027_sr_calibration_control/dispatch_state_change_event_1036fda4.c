/* @k10d dispatch_state_change_event_1036fda4 @ 0x1036fda4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Detects a change in a state field and dispatches a notification event with computed
 *   parameters.
 * summary:
 *   The function compares the value at offset 0x2c of the object before and after calling
 *   two helper functions. If the state changed, it constructs a message structure on the
 *   stack using values from helper functions and a global flag, then calls
 *   retry_virtual_call_until_success_1036f0fe to send the event. It also invokes a virtual
 *   method on the object and conditionally calls another helper if the state changed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "sensor_pipe_cmd_ops.h"

void dispatch_state_change_event_1036fda4(cls_10557f3c *obj)

{
  int saved_state;
  uint word_a;
  uint word_b;
  uint word_c;
  uint32_t word_d;
  uint32_t *msg_ptr;
  uint8_t msg_buf[8];
  uint32_t event_code;
  uint32_t event_ctx[23];
  uint32_t pair_a[4];
  uint8_t pair_b[16];

  msg_ptr = (uint32_t *)msg_buf;
  saved_state = obj->field_0x2c;
  dispatch_event_with_state_check_1036f384(obj, 0);
  initialize_mode_context_block(obj);
  if (saved_state != (int)obj->field_0x2c) {
    if (DAT_800043a0/*SDRAM*/ == '\0') {
      event_code = 5;
    }
    else {
      event_code = read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/, 0);
    }
    playback_viewport_new((PlaybackViewport *)(uintptr_t)(event_ctx));
    word_a = gui_size_get_width((const GuiSize *)(const void *)((int)obj + 0xa8));
    word_b = gui_size_get_height((const GuiSize *)(const void *)((int)obj + 0xa8));
    copy_two_words_from_param2((int)pair_a, -0x7ffea510);
    word_c = gui_size_get_width((const GuiSize *)(const void *)pair_a);
    copy_two_words_from_param2((int)pair_b, -0x7ffea510);
    word_d = gui_size_get_height((const GuiSize *)(const void *)pair_b);
    *(uint16_t *)((int)msg_ptr + 2) = (uint16_t)word_d;
    *(uint16_t *)((int)msg_ptr + 6) = 100;
    playback_viewport_init((PlaybackViewport *)(uintptr_t)(event_ctx), word_a & 0xffff, word_b & 0xffff,
                                  word_c & 0xffff,
                                  *(uint16_t *)((int)msg_ptr + 2),
                                  *(uint16_t *)((int)msg_ptr + 6));
    gui_size_delete((GuiSize *)(void *)pair_b, 2);
    gui_size_delete((GuiSize *)(void *)pair_a, 2);
    playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)(event_ctx), event_code);
    reset_object_fields_and_call_base((cls_105b9458 *)0x80015d04/*SDRAM*/);
    *msg_ptr = 3;
    retry_virtual_call_until_success_1036f0fe((int)obj, (int)event_ctx,
                                              0x80015af0/*SDRAM*/, -0x7ffea2fc, *msg_ptr);
    playback_viewport_delete((PlaybackViewport *)(uintptr_t)(event_ctx), 2);
  }
  (((vtbl_entry *)(obj->field_0x0))[8].fn)((int)((vtbl_entry *)(obj->field_0x0))[8].adj + (int)obj);
  if (saved_state != (int)obj->field_0x2c) {
    release_object_at_offset_0x2c_1036f2b4(obj);
  }
  saved_state = check_setting_0x72_enabled((int *)(0x800158d4/*SDRAM*/));
  dispatch_event_with_state_check_1036f384(obj, saved_state);
  return;
}
