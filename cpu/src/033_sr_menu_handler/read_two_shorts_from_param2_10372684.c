/* @k10d read_two_shorts_from_param2_10372684 @ 0x10372684
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * purpose:
 *   Conditionally reads two 16-bit values from a structure at param_2 and passes them to a
 *   helper.
 * summary:
 *   Checks if the byte at offset 0x210 in param_2 is non-zero. If so, it copies three
 *   32-bit words from offsets 0x20-0x28 of param_2 to the stack, then calls
 *   copy_two_words_from_param2 and return_first_word_1045c514/read_struct_field_at_offset_4
 *   to extract two 16-bit values into local variables. Finally, it calls
 *   copy_buffer_and_dispatch_event_10404858 with param_1+0x20, the boolean flag, and the
 *   stack data.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

void read_two_shorts_from_param2_10372684(void *mode_obj, void *src_ptr)

{
  struct {
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
  } pair_buf;
  uint32_t word_val;
  bool has_pair;
  uint32_t scratch[4];

  has_pair = *(uint8_t *)((int)src_ptr + 0x210) != 0;
  if (has_pair) {
    pair_buf.uStack_28 = *(uint32_t *)((int)src_ptr + 0x20);
    pair_buf.uStack_24 = *(uint32_t *)((int)src_ptr + 0x24);
    pair_buf.uStack_20 = *(uint32_t *)((int)src_ptr + 0x28);
    copy_two_words_from_param2((int)scratch, (int)src_ptr);
    word_val = gui_size_get_width((const GuiSize *)(const void *)scratch);
    pair_buf.uStack_1c = (short)word_val;
    gui_size_delete((GuiSize *)(void *)scratch, 2);
    copy_two_words_from_param2((int)scratch, (int)src_ptr);
    word_val = gui_size_get_height((const GuiSize *)(const void *)scratch);
    pair_buf.uStack_1a = (uint16_t)word_val;
    gui_size_delete((GuiSize *)(void *)scratch, 2);
  }
  copy_buffer_and_dispatch_event_10404858(
      (cls_10598538 *)((int)mode_obj + 0x20), (uint)has_pair, &pair_buf.uStack_28);
  return;
}
