/* @k10d build_and_send_param_record @ 0x10368e4a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 013_ae_bracketing_control (unit names are model-proposed)
 * purpose:
 *   Copies a 12-byte block from a table, appends two 16-bit values, and passes the result
 *   to a handler.
 * summary:
 *   The function reads a pointer from param_1+0x13c, uses it as an index into a table
 *   (stride 0x214), and copies three 32-bit words to the stack. It calls
 *   copy_two_words_from_param2 to initialize a local buffer, extracts two 16-bit values via
 *   return_first_word_1045c514 and read_struct_field_at_offset_4, and finally calls
 *   register_menu_item_entry_10381d32 with a pointer to param_1+0x6c, the index, and the
 *   constructed stack data. free_heap_if_flagged_1045c402 is called to finalize or release
 *   the local buffer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

void build_and_send_param_record(cls_10558e74 *obj)

{
  struct {
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
  } cfg;
  uint32_t word_val;
  uint32_t scratch_buf[4];

  cfg.uStack_28 = *(uint32_t *)(*(int *)((uint8_t *)obj + 0x13c) * 0x214 + 0x80015f38);
  cfg.uStack_24 = *(uint32_t *)(*(int *)((uint8_t *)obj + 0x13c) * 0x214 + 0x80015f3c);
  cfg.uStack_20 = *(uint32_t *)(*(int *)((uint8_t *)obj + 0x13c) * 0x214 + 0x80015f40);
  copy_two_words_from_param2((int)scratch_buf, *(int *)((uint8_t *)obj + 0x13c) * 0x214 + 0x80015f18);
  word_val = gui_size_get_width((const GuiSize *)(const void *)scratch_buf);
  cfg.uStack_1c = (short)word_val;
  word_val = gui_size_get_height((const GuiSize *)(const void *)scratch_buf);
  cfg.uStack_1a = (uint16_t)word_val;
  register_menu_item_entry_10381d32((cls_10558e74 *)((uint8_t *)obj + 0x6c), *(int *)((uint8_t *)obj + 0x13c), &cfg.uStack_28);
  gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
  return;
}
