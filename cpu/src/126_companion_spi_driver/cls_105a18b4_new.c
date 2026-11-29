/* @k10d cls_105a18b4_new @ 0x10446df4
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105a18b4; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a18b4 (vtable 0x105a18b4, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105a18b4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * cls_105a18b4_new(cls_105a18b4 *obj_ptr)

{
    if ((obj_ptr != (cls_105a18b4 *)0x0) ||
        (obj_ptr = (cls_105a18b4 *)heap_alloc((void *)0x24), (cls_1059e380 *)obj_ptr != (cls_1059e380 *)0x0)) {
        cls_1059e380 *obj = (cls_1059e380 *)obj_ptr;
        cls_1059e380_new(obj);
        obj->field_0x0   = (uintptr_t)(&DAT_105a18b4/*ROM*/);
        obj->field5_0x14 = (uintptr_t)((void *)0x0);
        obj->field6_0x18 = (uintptr_t)((void *)0x0);
        obj->field7_0x1c = (uintptr_t)((void *)0x0);
        obj->field8_0x20 = (uintptr_t)((void *)0x0);
        obj->field1_0x4  = (uintptr_t)((void *)0x0);
        obj->field3_0xc  = (uintptr_t)((void *)0x0);
        obj->field2_0x8  = (uintptr_t)((void *)0x0);
        obj->field4_0x10 = (uintptr_t)((void *)0x0);
    }
    return (cls_1059e380 *)obj_ptr;
}
