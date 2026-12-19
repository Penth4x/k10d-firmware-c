/* @k10d gui_popup_move_focus_to_preview @ 0x10495072
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Resolves a virtual method via a vtable pointer and invokes it with computed arguments
 *   and two helper values.
 * summary:
 *   The function reads a pointer from param_1+0x60, dereferences it to get an object, and
 *   calls a virtual method at offset 0x94. It then calls another virtual method on a
 *   related object, copies four integers from a stack buffer to param_1+0x90, and finally
 *   calls an external function at 0x1048cc66 with the results of two helper functions
 *   (read_first_word_1045bd4c, get_second_word_of_struct) masked to 16 bits. The specific
 *   camera subsystem is not identifiable from the available callees or memory operations.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

/* WARNING: Type propagation algorithm not settling */

void gui_popup_move_focus_to_preview(int raw_self)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  GuiComponent *focused = *self->base.focused_item;
  const vtbl_entry *vt = focused->vtable;
  const vtbl_entry *draw_vt;
  int drawable;
  uint pos_x;
  uint pos_y;
  int copy_off;
  int prev_off;
  /* stock frame offsets 0x44..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_44[8];
    uint8_t pad_0_[16];
    int aiStack_2c[9];
  } frame_;

  drawable = (int)vt[18].fn((int)(uintptr_t)focused + (int)vt[18].adj);
  frame_.aiStack_2c[0] = drawable + 4;
  draw_vt = gui_drawable_vtable((void *)(uintptr_t)drawable);
  draw_vt[3].fn(frame_.aiStack_2c + 1, (int)draw_vt[3].adj + drawable);
  copy_off = 0x10;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)(prev_off + (int)self->saved_rect) = *(uint32_t *)((int)frame_.aiStack_2c + copy_off);
    copy_off = prev_off;
  } while (prev_off != 0);
  destroy_text_widget(frame_.aiStack_2c + 1, 2);
  pos_x = read_first_word_1045bd4c((uint32_t *)self->preview_pos);
  pos_y = get_second_word_of_struct((uint32_t *)self->preview_pos);
  FUN_1048cc66((uint16_t *)(drawable), (int)(frame_.aiStack_2c[0]), (uint16_t)(pos_x & 0xffff), (uint16_t)(pos_y & 0xffff), (uint8_t)(1), (uint8_t)(0));   /* stack args: stock stores them at @(r15+3/+7) */
}
