/* @k10d cls_105a5da4_new @ 0x1045dc68
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105a5da4; returns param_1)
 * unit: 131_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a5da4 (vtable 0x105a5da4, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105a5da4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * cls_105a5da4_new(cls_105a5da4 *obj)
{
    cls_1059e380 *base;

    if (obj == NULL) {
        obj = (cls_105a5da4 *)heap_alloc((void *)0x2c);
        if (obj == NULL) {
            return NULL;
        }
    }
    base = (cls_1059e380 *)obj;
    cls_1059e380_new(base);
    base->field_0x0 = (uintptr_t)(&DAT_105a5da4);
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
    return base;
}
