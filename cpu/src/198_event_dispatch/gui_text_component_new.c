/* @k10d gui_text_component_new @ 0x10493ede
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105b46cc; returns param_1)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b46cc (vtable 0x105b46cc, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105b46cc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_leaf.h"
#include "gui_component.h"

cls_105b49ec * gui_text_component_new(cls_105b46cc *raw_self)
{
  GuiTextComponent *self;

  if ((raw_self != (cls_105b46cc *)0x0) ||
      (raw_self = (cls_105b46cc *)heap_alloc((void *)0x18), (cls_105b49ec *)raw_self != (cls_105b49ec *)0x0)) {
    gui_leaf_new((GuiLeaf *)(void *)(raw_self));
    self = (GuiTextComponent *)(void *)raw_self;
    self->base.vtable = (const vtbl_entry *)GUI_VTABLE_TEXT;
    self->text_buf.data = (uint8_t *)heap_alloc_2(0x280);
    self->text_buf.byte_len = 0;
    self->text_buf.format_flags = 0;
  }
  return (cls_105b49ec *)raw_self;
}
