/* @k10d cls_10558fd4_new @ 0x1038226c
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x10558fd4; returns param_1)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10558fd4 (vtable 0x10558fd4, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x10558fd4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_10559fc0 * cls_10558fd4_new(cls_10558fd4 *this)

{
  if ((this != (cls_10558fd4 *)0x0) ||
     (this = (cls_10558fd4 *)heap_alloc((void *)0x28), (cls_10559fc0 *)this != (cls_10559fc0 *)0x0)) {
    cls_10559fc0 *obj = (cls_10559fc0 *)this;
    cls_10559fc0_new(obj);
    obj->field_0x0 = (uint32_t)&DAT_10558fd4/*ROM*/;
    obj->field_0x4 = (uint32_t)&DAT_1055905c/*ROM*/;
    obj->field_0x8 = (uint32_t)&DAT_10559084/*ROM*/;
  }
  return (cls_10559fc0 *)this;
}
