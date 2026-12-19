/* @k10d gui_text_set_buffer @ 0x10493e24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_text_set_buffer(int *raw_self, int *raw_src, uint32_t style)
{
  GuiTextComponent *self = (GuiTextComponent *)(void *)raw_self;
  const GuiTextBuffer *src = (const GuiTextBuffer *)(const void *)raw_src;
  const vtbl_entry *vt;
  int i;

  self->text_buf.byte_len = src->byte_len;
  self->text_buf.format_flags = src->format_flags;

  if (src->data == (uint8_t *)0) {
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
