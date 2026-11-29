/* @k10d cls_1059e128_new @ 0x10426e96
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x1059e128; returns param_1)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e128 (vtable 0x1059e128, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x1059e128; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t * cls_1059e128_new(uint32_t *obj)

{
  if ((obj != (uint32_t *)0x0) ||
     (obj = (uint32_t *)heap_alloc((void *)0x40), obj != (uint32_t *)0x0)) {
    cls_1059e100_new(obj);
    cls_1059e458_new((cls_1059e458 *)(obj + 1));
    cls_1059e3b0_new((cls_1059e3b0 *)(obj + 2));
    cls_105a2c1c_new((cls_105a2c1c *)(obj + 7));
    cls_1059e490_new((cls_1059e490 *)(obj + 0xc));
    cls_105b5224_new((cls_105b5224 *)(obj + 0xd));
    obj[0]  = (uint32_t)&DAT_1059e128/*ROM*/;
    obj[1]  = (uint32_t)&DAT_1059e1c0/*ROM*/;
    obj[6]  = (uint32_t)&DAT_1059e1e0/*ROM*/;
    obj[0xb]= (uint32_t)&DAT_1059e210/*ROM*/;
    obj[0xc]= (uint32_t)&DAT_1059e228/*ROM*/;
    obj[0xd]= (uint32_t)&DAT_1059e248/*ROM*/;
    obj[0xe]= 0;
    obj[0xf]= 0;
  }
  return obj;
}
