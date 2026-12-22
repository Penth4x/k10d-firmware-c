/* @k10d write_timer_params_to_object @ 0x10367bde
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 009_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads two 32-bit values from memory, extracts their low 16 bits, and writes them plus a
 *   constant to an object at offset 0x40.
 * summary:
 *   The function initializes a local buffer via copy_two_words_from_param2. It retrieves
 *   32-bit values from address 0x80018058 and a local stack buffer using
 *   return_first_word_1045c514 and read_struct_field_at_offset_4. It passes the lower 16
 *   bits of these values, a constant 100, and a conditional value (5 or result of
 *   read_struct_field_at_index_104c2890) to playback_viewport_init and
 *   playback_viewport_set_exif_orientation, targeting param_1 + 0x40. Finally, it calls
 *   free_heap_if_flagged_1045c402 on the local buffer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "sensor_pipe_cmd_ops.h"

void write_timer_params_to_object(cls_105579a8 *obj)

{
  uint timer_word_a;
  uint timer_word_b;
  uint timer_word_c;
  uint32_t timer_word_d;
  uint8_t *scratch;
  uint8_t scratch_buf[8];
  uint32_t timer_mode_sel;
  uint32_t timer_buf[4];

  scratch = scratch_buf;
  copy_two_words_from_param2((int)timer_buf, -0x7ffea510);
  if (DAT_800043a0/*SDRAM*/ == '\0') {
    timer_mode_sel = 5;
  }
  else {
    timer_mode_sel = read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/, 0);
  }
  timer_word_a = gui_size_get_width((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
  timer_word_b = gui_size_get_height((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
  timer_word_c = gui_size_get_width((const GuiSize *)(const void *)timer_buf);
  timer_word_d = gui_size_get_height((const GuiSize *)(const void *)timer_buf);
  *(short *)(scratch + 2) = (short)timer_word_d;
  *(uint16_t *)(scratch + 6) = 100;
  playback_viewport_init((PlaybackViewport *)(uintptr_t)((void *)((int)obj + 0x40)), timer_word_a & 0xffff,
                                timer_word_b & 0xffff, timer_word_c & 0xffff,
                                *(uint16_t *)(scratch + 2), *(uint16_t *)(scratch + 6));
  playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)((char *)((int)obj + 0x40)), timer_mode_sel);
  gui_size_delete((GuiSize *)(void *)timer_buf, 2);
  return;
}
