/* @k10d write_exposure_params_to_object @ 0x10365e42
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 006_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Computes and writes a set of exposure-related parameters to a structure at param_1 +
 *   0x84.
 * summary:
 *   The function retrieves values from two memory locations (0x80018058 and a stack buffer)
 *   using helper functions return_first_word_1045c514 and read_struct_field_at_offset_4. It
 *   constructs a small structure on the stack with a fixed value of 100 and a computed
 *   value. It then calls playback_viewport_init to write these four 16-bit values to
 *   the offset 0x84 of the object pointed to by param_1. Finally, it calls
 *   playback_viewport_set_exif_orientation to write a status or mode value (either 5 or a result from
 *   read_struct_field_at_index_104c2890) to the same object offset.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "sensor_pipe_cmd_ops.h"

void write_exposure_params_to_object(int ctx)

{
  uint word_a;
  uint word_b;
  uint word_c;
  uint32_t word_d;
  uint8_t *pair_ptr;
  uint8_t pair_buf[8];
  uint32_t status_val;
  uint32_t scratch_buf[4];

  pair_ptr = pair_buf;
  copy_two_words_from_param2((int)scratch_buf, -0x7ffea510);
  if (DAT_800043a0/*SDRAM*/ == '\0') {
    status_val = 5;
  }
  else {
    status_val = read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/, 0);
  }
  word_a = gui_size_get_width((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
  word_b = gui_size_get_height((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
  word_c = gui_size_get_width((const GuiSize *)(const void *)scratch_buf);
  word_d = gui_size_get_height((const GuiSize *)(const void *)scratch_buf);
  *(uint16_t *)(pair_ptr + 2) = (uint16_t)word_d;
  *(uint16_t *)(pair_ptr + 6) = 100;
  playback_viewport_init((PlaybackViewport *)(uintptr_t)((void *)(ctx + 0x84)), word_a & 0xffff, word_b & 0xffff,
                                word_c & 0xffff, *(uint16_t *)(pair_ptr + 2),
                                *(uint16_t *)(pair_ptr + 6));
  playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)((char *)(ctx + 0x84)), status_val);
  gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
  return;
}
