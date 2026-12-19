/* ---------------------------------------------------------------------------
 * gui_text.c — GuiTextComponent widget class (vtable 0x105b46cc, 0x18 bytes, 6 methods)
 *
 * Methods (in ROM address order):
 *   gui_text_set_buffer_ex    @ 0x10493df8
 *   gui_text_set_buffer_copy  @ 0x10493e06
 *   gui_text_set_buffer       @ 0x10493e24
 *   gui_text_get_metrics      @ 0x10493ea4
 *   gui_text_component_new    @ 0x10493ede
 *   gui_text_component_delete @ 0x10493f2e
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text.h"

/* @k10d gui_text_set_buffer_ex @ 0x10493df8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Forwards self, src, and len (as style) to gui_text_set_buffer_copy.
 * @end */
void gui_text_set_buffer_ex(GuiTextComponent *self, const void *src,
                            uint32_t unused1, uint32_t unused2, uint16_t len)
{
  gui_text_set_buffer_copy(self, src, (uint32_t)len);
}

/* @k10d gui_text_set_buffer_copy @ 0x10493e06
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Copies the caller's GuiTextBuffer descriptor onto the stack and passes it to gui_text_set_buffer.
 * @end */
void gui_text_set_buffer_copy(GuiTextComponent *self, const void *src, uint32_t style)
{
  GuiTextBuffer copy;

  copy = *(const GuiTextBuffer *)src;
  gui_text_set_buffer(self, &copy, style);
}

/* @k10d gui_text_set_buffer @ 0x10493e24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Copies text bytes from src into self->text_buf, updates drawable via vt[4], and marks dirty.
 * @end */
void gui_text_set_buffer(GuiTextComponent *self, const GuiTextBuffer *src, uint32_t style)
{
  const vtbl_entry *vt;
  int i;

  self->text_buf.byte_len = src->byte_len;
  self->text_buf.format_flags = src->format_flags;

  if (src->data == NULL) {
    for (i = 0; i < (int)(uint32_t)src->byte_len; i++) {
      self->text_buf.data[i] = 0;
    }
  } else {
    for (i = 0; i < (int)(uint32_t)src->byte_len; i++) {
      self->text_buf.data[i] = src->data[i];
    }
  }

  vt = gui_drawable_vtable(self->base.drawable);
  vt[4].fn((int)self->base.drawable + (int)vt[4].adj, (int *)&self->text_buf, style);
  self->base.dirty = 1;
}

/* @k10d gui_text_get_metrics @ 0x10493ea4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Queries drawable vt[5] for rendered text metrics and writes them into out_metrics.
 * @end */
void gui_text_get_metrics(void *out_metrics, GuiTextComponent *self)
{
  uint32_t *out = (uint32_t *)out_metrics;
  const vtbl_entry *vt;
  uint32_t metrics[2];

  vt = gui_drawable_vtable(self->base.drawable);
  vt[5].fn((uint8_t *)metrics, (int)self->base.drawable + (int)vt[5].adj);
  out[1] = metrics[1];
  out[0] = metrics[0];
}

/* @k10d gui_text_component_new @ 0x10493ede
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105b46cc; returns param_1)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of GuiTextComponent (vtable 0x105b46cc, 0x18 bytes).
 * @end */
GuiTextComponent *gui_text_component_new(GuiTextComponent *self)
{
  if (self != NULL || (self = (GuiTextComponent *)heap_alloc((void *)0x18), self != NULL)) {
    gui_leaf_new(&self->base);
    self->base.vtable = (const vtbl_entry *)GUI_VTABLE_TEXT;
    self->text_buf.data = (uint8_t *)heap_alloc_2(0x280);
    self->text_buf.byte_len = 0;
    self->text_buf.format_flags = 0;
  }
  return self;
}

/* @k10d gui_text_component_delete @ 0x10493f2e
 * name: verified (structural evidence: stores vtable 0x105b46cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of GuiTextComponent (vtable 0x105b46cc).
 * @end */
void gui_text_component_delete(GuiTextComponent *self, uint flags)
{
  if (self != NULL) {
    self->base.vtable = (const vtbl_entry *)GUI_VTABLE_TEXT;
    heap_free(self->text_buf.data);
    gui_leaf_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free(self);
    }
  }
}
