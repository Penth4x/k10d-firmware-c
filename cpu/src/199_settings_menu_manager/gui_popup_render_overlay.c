/* @k10d gui_popup_render_overlay @ 0x10494eaa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Conditionally calls a sequence of cleanup functions on an object if a byte at offset
 *   0xac is non-zero.
 * summary:
 *   Checks if the byte at param_1 + 0xac is non-zero. If so, it calls
 *   get_or_init_sram_block_10409fec, invokes a function pointer at 0x1040a01e with the
 *   result and a value from param_1+4, then calls gui_item_render,
 *   gui_popup_clear_osd_region, and gui_container_on_exit. It then calls
 *   get_or_init_sram_block_10409fec again and invokes a function pointer at 0x1040a020.
 *   Finally, it unconditionally calls gui_container_set_children_dirty with param_1
 *   and 0. The specific subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_popup_render_overlay(cls_105b4dac *raw_self, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  uint32_t sram_block;

  if (self->popup_open != '\0') {
    sram_block = get_or_init_sram_block_10409fec();
    empty_stub_1040a01e(sram_block, self->base.base.base.component_id);
    gui_item_render((cls_105b48dc *)raw_self);
    gui_popup_clear_osd_region((int)raw_self, (void *)(uint32_t)arg2, (void *)(uint32_t)arg3, (void *)(uint32_t)arg4);
    gui_container_on_exit((cls_105b44b4 *)raw_self);
    sram_block = get_or_init_sram_block_10409fec();
    empty_stub_1040a020(sram_block, self->base.base.base.component_id);
  }
  gui_container_set_children_dirty(raw_self, 0);
}
