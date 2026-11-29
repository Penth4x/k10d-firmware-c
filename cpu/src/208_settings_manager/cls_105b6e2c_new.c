/* @k10d cls_105b6e2c_new @ 0x104aa3e6
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b6e2c; returns param_1)
 * unit: 208_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6e2c (vtable 0x105b6e2c, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b6e2c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * cls_105b6e2c_new(cls_105b6e2c *obj)

{
  cls_1059e380 *base;
  if (obj == NULL) {
    obj = (cls_105b6e2c *)heap_alloc((void *)0xc);
    if (obj == NULL) {
      return NULL;
    }
  }
  base = (cls_1059e380 *)obj;
  cls_1059e380_new(base);
  base->field_0x0 = (uint32_t)&DAT_105b6e2c/*ROM*/;
  base->field1_0x4 = 0;
  base->field2_0x8 = 0;
  return base;
}
