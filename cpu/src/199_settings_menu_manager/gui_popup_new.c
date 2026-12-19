/* @k10d gui_popup_new @ 0x10494c28
 * name: verified (structural evidence: heap_alloc(0xb4) when NULL; stores vtable 0x105b4dac; returns param_1)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4dac (vtable 0x105b4dac, 0xb4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xb4) when NULL; stores vtable 0x105b4dac; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_popup_new(cls_105b4dac *raw_self, void *rect_src, uint8_t preview_flag, uint32_t *pos_pair)
{
  GuiPopupWindow *self;
  const uint32_t *src_words = (const uint32_t *)rect_src;
  uint32_t singleton;

  if ((raw_self != (cls_105b4dac *)0x0) ||
      (raw_self = (cls_105b4dac *)heap_alloc((void *)0xb4), raw_self != (cls_105b4dac *)0x0)) {
    gui_container_new((cls_105b44b4 *)raw_self);
    self = (GuiPopupWindow *)(void *)raw_self;
    self->base.base.base.vtable = (const vtbl_entry *)GUI_VTABLE_POPUP;
    self->pending_key = 0;

    self->popup_rect[1] = src_words[1];
    self->popup_rect[0] = src_words[0];
    self->popup_rect[3] = src_words[3];
    self->popup_rect[2] = src_words[2];

    allocate_and_init_widget(&self->saved_rect[0]);
    self->has_preview = preview_flag;
    self->preview_pos[0] = pos_pair[0];
    self->preview_pos[1] = pos_pair[1];
    self->popup_open = 0;
    self->saved_state[0] = 0;
    self->saved_state[1] = 0;
    self->saved_state[2] = 0;
    self->saved_state[3] = 0;
    self->saved_state[4] = 0;
    singleton = get_or_init_singleton_10491684();
    self->osd_ctx = singleton;
  }
  return (int)raw_self;
}
