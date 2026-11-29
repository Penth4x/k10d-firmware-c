/* @k10d cls_1062112c_new @ 0x10535a46
 * name: verified (structural evidence: heap_alloc(0x70) when NULL; stores vtable 0x1062112c; returns param_1)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1062112c (vtable 0x1062112c, 0x70 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x70) when NULL; stores vtable 0x1062112c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_1062112c_new(cls_1062112c *obj)

{
  int byte_off;
  int iter;

  if ((obj != (cls_1062112c *)0x0) ||
     (obj = (cls_1062112c *)heap_alloc((void *)0x70), obj != (cls_1062112c *)0x0)) {
    /* vtable pointer at offset 0x6c */
    obj->field_0x6c = (uintptr_t)(&DAT_1062112c);
    byte_off = 0;
    obj->field_0x0 = 0;
    obj->field_0x1 = 0;
    obj->field_0x2 = 0;
    obj->field_0x3 = 0;
    obj->field_0x4 = 0;
    obj->field_0x5 = 0;
    obj->field_0x6 = 0;
    obj->field_0x7 = 0;
    obj->field_0x8 = 0;
    obj->field_0x9 = 0;
    obj->field_0xa = 0;
    obj->field_0xc = 0;
    obj->field_0xd = 0;
    obj->field_0xe = 0;
    obj->field_0xf = 0;
    obj->field_0x10 = 1;
    obj->field_0x11 = 0;
    obj->field_0x12 = 0;
    obj->field_0x13 = 0;
    obj->field_0x14 = 0;
    obj->field_0x15 = 0;
    obj->field_0x16 = 0;
    obj->field_0x17 = 0;
    obj->field_0x18 = 0;
    obj->field_0x19 = 0;
    obj->field_0x1a = 0;
    obj->field_0x1b = 1;
    obj->field_0x1c = 1;
    obj->field_0x1d = 0;
    obj->field_0x1e = 0;
    obj->field_0x1f = 0;
    obj->field_0x20 = 0;
    obj->field_0x22 = 0;
    obj->field_0x24 = 0;
    obj->field_0x28 = 0;
    obj->field_0x2c = 0x20;
    obj->field_0x2e = 0x20;
    obj->field_0x30 = 0;
    obj->field_0x32 = 0;
    obj->field_0x34 = 8;
    obj->field_0x36 = 0;
    obj->field_0x38 = 0;
    obj->field_0x3a = 0;
    obj->field_0x3c = 0;
    obj->field_0x3e = 0;
    obj->field_0x40 = 0;
    iter = 1;
    do {
      *(uint32_t *)((int)&obj->field_0x44 + byte_off) = 0;
      *(uint32_t *)((int)&obj->field_0x48 + byte_off) = 0;
      *(uint32_t *)((int)&obj->field_0x4c + byte_off) = 0;
      *(uint32_t *)((int)&obj->field_0x50 + byte_off) = 0;
      *(uint32_t *)((int)&obj->field_0x54 + byte_off) = 0;
      iter = iter + -1;
      byte_off = byte_off + 0x14;
    } while (-1 < iter);
  }
  return;
}
