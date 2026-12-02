/* @k10d cls_10558da4_new @ 0x1037f0aa
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x10558da4; returns param_1)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10558da4 (vtable 0x10558da4, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x10558da4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_10559fc0 * cls_10558da4_new(cls_10558da4 *obj)

{
  cls_10559fc0 *base;

  if ((obj != NULL) ||
      (obj = (cls_10558da4 *)heap_alloc((void *)0x28), obj != NULL)) {
    base = (cls_10559fc0 *)obj;
    cls_10559fc0_new(base);
    base->field_0x0 = (uint32_t)&DAT_10558da4/*ROM*/;
    base->field_0x4 = (uint32_t)&DAT_10558e2c/*ROM*/;
    base->field_0x8 = (uint32_t)&DAT_10558e54/*ROM*/;
  }
  return (cls_10559fc0 *)obj;
}
