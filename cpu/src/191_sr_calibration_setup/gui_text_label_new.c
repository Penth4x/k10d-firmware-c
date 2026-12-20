/* @k10d gui_text_label_new @ 0x1048ed3c
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105b3ee0; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3ee0 (vtable 0x105b3ee0, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105b3ee0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_drawable.h"

int gui_text_label_new(cls_105b3ee0 *self)

{
  if ((self != NULL) ||
     (self = (cls_105b3ee0 *)heap_alloc((void *)0x34), self != NULL)) {
    gui_drawable_new((GuiDrawable *)(uintptr_t)((cls_105b3cdc *)self));
    self->field_0x20 = (uint32_t)&DAT_105b3ee0/*ROM*/;
    self->field_0x24 = 0x7;
    self->field_0x26 = 0x0;
    self->field_0x28 = 0x0;
    self->field_0x2a = 0x0;
    self->field_0x2c = 0x0;
    self->field_0x30 = 0x0;
  }
  return (int)self;
}
