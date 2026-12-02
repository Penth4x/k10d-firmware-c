/* @k10d cls_10558b34_new @ 0x1037b598
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x10558b34; returns param_1)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10558b34 (vtable 0x10558b34, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x10558b34; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_10559fc0 * cls_10558b34_new(cls_10558b34 *obj)

{
  if ((obj != (cls_10558b34 *)0x0) ||
     (obj = (cls_10558b34 *)heap_alloc((void *)0x28), (cls_10559fc0 *)obj != (cls_10559fc0 *)0x0)) {
    cls_10559fc0 *self = (cls_10559fc0 *)obj;
    cls_10559fc0_new(self);
    self->field_0x0 = (uint32_t)&DAT_10558b34/*ROM*/;
    self->field_0x4 = (uint32_t)&DAT_10558bbc/*ROM*/;
    self->field_0x8 = (uint32_t)&DAT_10558be4/*ROM*/;
  }
  return (cls_10559fc0 *)obj;
}
