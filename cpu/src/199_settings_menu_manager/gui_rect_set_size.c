/* @k10d gui_rect_set_size @ 0x10494a20
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Reads two 16-bit values from param_2, invokes a virtual method on param_1[3] with them,
 *   and forwards them to write_two_words_to_struct_1048d4d6.
 * summary:
 *   The function extracts two short values via return_first_word_1045c514 and
 *   read_struct_field_at_offset_4. It then performs a virtual call through the vtable at
 *   param_1[3] (slot offset 0xfc) passing the local shorts. Finally, it calls
 *   write_two_words_to_struct_1048d4d6 with the first argument of param_1 and the two
 *   shorts, and sets a flag at offset 9 of param_1. The specific subsystem (e.g., key
 *   input, sensor event) is not determinable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_rect_set_size(uint32_t *raw_self, uint32_t *size_words)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  const vtbl_entry *vt;
  uint16_t width;
  uint16_t height;

  width = (uint16_t)return_first_word_1045c514(size_words);
  height = (uint16_t)read_struct_field_at_offset_4(size_words);
  vt = self->vtable;
  vt[31].fn((int)raw_self + (int)vt[31].adj, &width, &height);
  write_two_words_to_struct_1048d4d6((uint32_t)(uintptr_t)self->drawable, width, height);
  self->dirty = 1;
}
