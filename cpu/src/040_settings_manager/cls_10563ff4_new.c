/* @k10d cls_10563ff4_new @ 0x1039cfc2
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x10563ff4; returns param_1)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10563ff4 (vtable 0x10563ff4, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x10563ff4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_10563ff4_new(cls_10563ff4 *obj)

{
  if ((obj != (cls_10563ff4 *)0x0) ||
     (obj = (cls_10563ff4 *)heap_alloc((void *)8), obj != (cls_10563ff4 *)0x0)) {
    obj->field_0x4 = (uint32_t)&DAT_10563ff4/*ROM*/;
    obj->field_0x0 = 0;
  }
  return;
}
