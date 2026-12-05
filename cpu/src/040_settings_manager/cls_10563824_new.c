/* @k10d cls_10563824_new @ 0x1039a532
 * name: verified (structural evidence: heap_alloc(0x6c) when NULL; stores vtable 0x10563824; returns param_1)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10563824 (vtable 0x10563824, 0x6c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x6c) when NULL; stores vtable 0x10563824; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_10563dd8 * cls_10563824_new(cls_10563824 *param_1)

{
  if ((param_1 != (cls_10563824 *)0x0) ||
     (param_1 = (cls_10563824 *)heap_alloc((void *)0x6c), (cls_10563dd8 *)param_1 != (cls_10563dd8 *)0x0)) {
    cls_10563dd8_new((cls_10563dd8 *)param_1);
    ((cls_10563dd8 *)param_1)->field_0x0 = (uintptr_t)(&DAT_10563824/*ROM*/);
    ((cls_10563dd8 *)param_1)->field_0x4 = (uintptr_t)(&DAT_10563894/*ROM*/);
    ((cls_10563dd8 *)param_1)->field_0x8 = (uintptr_t)(&DAT_105638bc/*ROM*/);
    ((cls_10563dd8 *)param_1)->field_0x24 = 0;
    initialize_lens_update_object(&((cls_10563dd8 *)param_1)->field_0x28,0xc);
    *(uint32_t *)((uint8_t *)param_1 + 0x34) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x38) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x3c) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x40) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x44) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x48) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x4c) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x50) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x54) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x58) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x5c) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x60) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x64) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x68) = 0x0;
    init_two_byte_pairs_to_one(param_1);
  }
  return (cls_10563dd8 *)param_1;
}
