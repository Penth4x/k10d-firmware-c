/* @k10d write_six_param_config_block_10364da4 @ 0x10364da4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Computes six 16-bit parameters from two data sources and writes them to a struct at
 *   offset 0x23c.
 * summary:
 *   The function initializes a local buffer, then calls return_first_word_1045c514 and
 *   read_struct_field_at_offset_4 on two different addresses (0x80018058 and a local stack
 *   buffer) to extract four 16-bit values. It combines these with a constant (100) and a
 *   conditional value (5 or result of read_struct_field_at_index_104c2890) to form a
 *   6-parameter payload. This payload is passed to playback_viewport_init at offset
 *   0x23c of param_1, followed by a second call to playback_viewport_set_exif_orientation with the
 *   conditional value. Finally, it calls free_heap_if_flagged_1045c402 to clean up the
 *   local buffer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "sensor_pipe_cmd_ops.h"

void write_six_param_config_block_10364da4(int obj)

{
  uint word_a;
  uint word_b;
  uint word_c;
  uint32_t word_d;
  uint8_t local_buf[8];
  uint32_t cond_val;

  copy_two_words_from_param2((int)local_buf, -0x7ffea510);
  if (DAT_800043a0/*SDRAM*/ == '\0') {
    cond_val = 5;
  }
  else {
    cond_val = read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/, 0);
  }
  word_a = gui_size_get_width((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
  word_b = gui_size_get_height((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
  word_c = gui_size_get_width((const GuiSize *)(const void *)local_buf);
  word_d = gui_size_get_height((const GuiSize *)(const void *)local_buf);
  *(uint16_t *)(local_buf + 2) = (uint16_t)word_d;
  *(uint16_t *)(local_buf + 6) = 100;
  playback_viewport_init((PlaybackViewport *)(uintptr_t)((void *)(obj + 0x23c)), word_a & 0xffff, word_b & 0xffff,
                                word_c & 0xffff, *(uint16_t *)(local_buf + 2),
                                *(uint16_t *)(local_buf + 6));
  playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)((char *)(obj + 0x23c)), cond_val);
  gui_size_delete((GuiSize *)(void *)local_buf, 2);
  return;
}
