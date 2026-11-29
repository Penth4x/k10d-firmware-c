/* @k10d cls_1059e3b0_new @ 0x1042794c
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x1059e3b0; returns param_1)
 * unit: 105_memory_block_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e3b0 (vtable 0x1059e3b0, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x1059e3b0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e3b0 * cls_1059e3b0_new(cls_1059e3b0 *obj)

{
  if ((obj != (cls_1059e3b0 *)0x0) ||
     (obj = (cls_1059e3b0 *)heap_alloc((void *)0x14), obj != (cls_1059e3b0 *)0x0)) {
    obj->field_0x10 = (uint32_t)&DAT_1059e3b0/*ROM*/;
    obj->field_0x0 = 0;
    obj->field_0x4 = 0;
    cls_105a2af8_new((cls_105a2af8 *)&obj->field_0x8);
    wait_flg_obj(&obj->field_0x8, 0);
  }
  return obj;
}
