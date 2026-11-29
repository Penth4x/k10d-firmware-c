/* @k10d cls_105a1698_new @ 0x104450a2
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a1698; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1698 (vtable 0x105a1698, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a1698; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * cls_105a1698_new(cls_105a1698 *obj)

{
  if ((obj != 0) ||
     (obj = (cls_105a1698 *)heap_alloc((void *)8), obj != 0)) {
    cls_1059e380_new((cls_1059e380 *)obj);
    ((cls_1059e380 *)obj)->field_0x0 = (uint32_t)&DAT_105a1698/*ROM*/;
    ((cls_1059e380 *)obj)->field1_0x4 = 0;
  }
  return (cls_1059e380 *)obj;
}
