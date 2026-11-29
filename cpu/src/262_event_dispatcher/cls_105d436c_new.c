/* @k10d cls_105d436c_new @ 0x104fc616
 * name: verified (structural evidence: heap_alloc(0x80) when NULL; stores vtable 0x105d436c; returns param_1)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d436c (vtable 0x105d436c, 0x80 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x80) when NULL; stores vtable 0x105d436c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * cls_105d436c_new(cls_105d436c *obj)

{
  cls_1059e380 *base;

  if ((obj != (cls_105d436c *)0x0) ||
     (obj = (cls_105d436c *)heap_alloc((void *)0x80), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
    base = (cls_1059e380 *)obj;
    cls_1059e380_new(base);
    base->field_0x0 = (uintptr_t)(&DAT_105d436c/*ROM*/);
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
    *(uint32_t *)&base->field16_0x40 = 0;
    base->field20_0x44 = 0;
    base->field21_0x48 = 0;
    base->field22_0x4c = 0;
    base->field23_0x50 = 0;
    base->field24_0x54 = 0;
    base->field25_0x58 = 0;
    base->field26_0x5c = 0;
    base->field27_0x60 = 0;
    base->field28_0x64 = 0;
    base->field29_0x68 = 0;
    base->field30_0x6c = 0;
    base->field31_0x70 = 0;
    base->field32_0x74 = 0;
    base->field33_0x78 = 0;
    base->field34_0x7c = 0;
  }
  return (cls_1059e380 *)obj;
}
