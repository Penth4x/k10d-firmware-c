/* @k10d read_two_shorts_from_buffer @ 0x1036e26a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * purpose:
 *   Extracts two 16-bit values from a buffer at param_1+0x9c and passes them with context
 *   to a helper.
 * summary:
 *   The function copies three 32-bit words from param_1+0xbc to the stack. It then calls
 *   copy_two_words_from_param2 to initialize a local buffer (auStack_28) from param_1+0x9c,
 *   reads a short via return_first_word_1045c514, and cleans up with
 *   free_heap_if_flagged_1045c402. It repeats this process with
 *   read_struct_field_at_offset_4 to get a second short. Finally, it calls
 *   register_menu_item_and_update_1038d246 with param_1+0x18, a byte from param_1+0x2ac,
 *   and the stack data containing the copied words and the two extracted shorts.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

void read_two_shorts_from_buffer(int mode_ctrl)

{
  struct {
    uint32_t word_0xbc;
    uint32_t word_0xc0;
    uint32_t word_0xc4;
    uint16_t short_first;
    uint16_t short_second;
  } cfg;
  uint32_t tmp;
  uint32_t pair_buf[2];

  cfg.word_0xbc = *(uint32_t *)(mode_ctrl + 0xbc);
  cfg.word_0xc0 = *(uint32_t *)(mode_ctrl + 0xc0);
  cfg.word_0xc4 = *(uint32_t *)(mode_ctrl + 0xc4);

  copy_two_words_from_param2((int)pair_buf, mode_ctrl + 0x9c);
  tmp = gui_size_get_width((const GuiSize *)(const void *)pair_buf);
  cfg.short_first = (short)tmp;
  gui_size_delete((GuiSize *)(void *)pair_buf, 2);

  copy_two_words_from_param2((int)pair_buf, mode_ctrl + 0x9c);
  tmp = gui_size_get_height((const GuiSize *)(const void *)pair_buf);
  cfg.short_second = (uint16_t)tmp;
  gui_size_delete((GuiSize *)(void *)pair_buf, 2);

  register_menu_item_and_update_1038d246(
      (cls_10559dac *)(mode_ctrl + 0x18),
      (uint)*(byte *)(mode_ctrl + 0x2ac),
      &cfg.word_0xbc);
  return;
}
