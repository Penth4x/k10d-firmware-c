/* @k10d write_six_param_config_block_10370be6 @ 0x10370be6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 031_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Computes four values from two data pointers and writes a six-parameter configuration
 *   block to an object offset.
 * summary:
 *   The function initializes a local buffer via copy_two_words_from_param2. It determines a
 *   fifth parameter (uStack_1c) based on the state of DAT_800043a0, either setting it to 5
 *   or calling read_struct_field_at_index_104c2890. It then calls
 *   return_first_word_1045c514 and read_struct_field_at_offset_4 on two different pointers
 *   (0x80018058 and the local buffer) to extract four 16-bit values. These values, along
 *   with a constant 100 and the fifth parameter, are passed to
 *   playback_viewport_init and playback_viewport_set_exif_orientation which write to param_1 +
 *   0x78. Finally, it calls free_heap_if_flagged_1045c402 on the local buffer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "sensor_pipe_cmd_ops.h"

void write_six_param_config_block_10370be6(int param_1)

{
  uint32_t hw_val_a;
  uint32_t hw_val_b;
  uint32_t buf_val_a;
  uint32_t buf_val_b;
  uint32_t fifth_param;
  uint32_t buf[4];
  uint8_t scratch[8];
  uint8_t *scratch_ptr;

  scratch_ptr = scratch;
  copy_two_words_from_param2((int)buf, -0x7ffea510);
  if (DAT_800043a0/*SDRAM*/ == '\0') {
    fifth_param = 5;
  }
  else {
    fifth_param = read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/, 0);
  }
  hw_val_a = gui_size_get_width((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
  hw_val_b = gui_size_get_height((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
  buf_val_a = gui_size_get_width((const GuiSize *)(const void *)buf);
  buf_val_b = gui_size_get_height((const GuiSize *)(const void *)buf);
  *(uint16_t *)(scratch_ptr + 2) = (uint16_t)buf_val_b;
  *(uint16_t *)(scratch_ptr + 6) = 100;
  playback_viewport_init((PlaybackViewport *)(uintptr_t)((void *)(param_1 + 0x78)), hw_val_a & 0xffff, hw_val_b & 0xffff,
                                buf_val_a & 0xffff,
                                *(uint16_t *)(scratch_ptr + 2), *(uint16_t *)(scratch_ptr + 6));
  playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)((char *)(param_1 + 0x78)), fifth_param);
  gui_size_delete((GuiSize *)(void *)buf, 2);
  return;
}
