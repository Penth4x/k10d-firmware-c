/* @k10d camera_settings_mgr_new @ 0x10485460
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105ab92c; returns param_1)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab92c (vtable 0x105ab92c, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105ab92c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * camera_settings_mgr_new(cls_105ab92c *obj)

{
  int byte_offset;
  int iter_count;

  if ((obj != (cls_105ab92c *)0x0) ||
     (obj = (cls_105ab92c *)heap_alloc((void *)0x28), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)obj);
    ((cls_1059e380 *)obj)->field_0x0 = (uintptr_t)(&DAT_105ab92c/*ROM*/);
    iter_count = 1;
    byte_offset = 0;
    do {
      *(uint32_t *)((uint8_t *)&((cls_1059e380 *)obj)->field1_0x4 + byte_offset) = 0;
      *(uint32_t *)((uint8_t *)&((cls_1059e380 *)obj)->field2_0x8 + byte_offset) = 0;
      *(uint32_t *)((uint8_t *)&((cls_1059e380 *)obj)->field3_0xc + byte_offset) = 0;
      *(uint32_t *)((uint8_t *)&((cls_1059e380 *)obj)->field4_0x10 + byte_offset) = 0;
      iter_count = iter_count + -1;
      byte_offset = byte_offset + 0x10;
    } while (-1 < iter_count);
    ((cls_1059e380 *)obj)->field9_0x24 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)obj;
}
