/* @k10d cls_1059f284_new @ 0x104338b8
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x1059f284; returns param_1)
 * unit: 119_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f284 (vtable 0x1059f284, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x1059f284; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * cls_1059f284_new(cls_1059f284 *obj)

{
  cls_1059e380 *base;

  if ((obj != (cls_1059f284 *)0x0) ||
     (obj = (cls_1059f284 *)heap_alloc((void *)0x40), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
    base = (cls_1059e380 *)obj;
    cls_1059e380_new(base);
    base->field_0x0  = (uintptr_t)(&DAT_1059f284/*ROM*/);
    base->field1_0x4 = 0;
    base->field2_0x8 = 0;
    base->field3_0xc = 0;
    base->field4_0x10 = 0;
    base->field5_0x14 = 0;
    base->field6_0x18 = 0;
    base->field7_0x1c = 0;
    base->field8_0x20 = 0;
    base->field9_0x24 = 0;
    base->field10_0x28 = 0;
    base->field11_0x2c = 0;
    base->field12_0x30 = 0;
    base->field13_0x34 = 0;
    base->field14_0x38 = 0;
    base->field15_0x3c = 0;
  }
  return (cls_1059e380 *)obj;
}
