/* @k10d cls_105d6450_new @ 0x10516eb6
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105d6450; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6450 (vtable 0x105d6450, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105d6450; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * cls_105d6450_new(cls_105d6450 *obj)
{
  if ((obj != (cls_105d6450 *)0x0) ||
     (obj = (cls_105d6450 *)heap_alloc((void *)0x10), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)obj);
    ((cls_1059e380 *)obj)->field_0x0 = (uint32_t)&DAT_105d6450/*ROM*/;
    ((cls_1059e380 *)obj)->field1_0x4 = (uint32_t)(void *)0x0;
    ((cls_1059e380 *)obj)->field2_0x8 = (uint32_t)(void *)0x0;
    ((cls_1059e380 *)obj)->field3_0xc = (uint32_t)(void *)0x0;
  }
  return (cls_1059e380 *)obj;
}
