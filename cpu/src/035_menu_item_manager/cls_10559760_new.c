/* @k10d cls_10559760_new @ 0x103883fe
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x10559760; returns param_1)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10559760 (vtable 0x10559760, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x10559760; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_10559fc0 * cls_10559760_new(cls_10559760 *obj)

{
  if ((obj != (cls_10559760 *)0x0) ||
     (obj = (cls_10559760 *)heap_alloc((void *)0x28), (cls_10559fc0 *)obj != (cls_10559fc0 *)0x0)) {
    cls_10559fc0_new((cls_10559fc0 *)obj);
    ((cls_10559fc0 *)obj)->field_0x0 = (uint32_t)&DAT_10559760/*ROM*/;
    ((cls_10559fc0 *)obj)->field_0x4 = (uint32_t)&DAT_105597e8/*ROM*/;
    ((cls_10559fc0 *)obj)->field_0x8 = (uint32_t)&DAT_10559810/*ROM*/;
  }
  return (cls_10559fc0 *)obj;
}
