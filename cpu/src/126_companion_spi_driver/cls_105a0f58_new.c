/* @k10d cls_105a0f58_new @ 0x1044409e
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a0f58; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0f58 (vtable 0x105a0f58, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a0f58; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * cls_105a0f58_new(cls_105a0f58 *obj)
{
    if ((obj != (cls_105a0f58 *)0x0) ||
        (obj = (cls_105a0f58 *)heap_alloc((void *)8), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
        cls_1059e380_new((cls_1059e380 *)obj);
        ((cls_1059e380 *)obj)->field_0x0 = (uint32_t)&DAT_105a0f58/*ROM*/;
        ((cls_1059e380 *)obj)->field1_0x4 = 0;
    }
    return (cls_1059e380 *)obj;
}
