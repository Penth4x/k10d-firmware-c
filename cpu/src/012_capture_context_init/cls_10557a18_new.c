/* @k10d cls_10557a18_new @ 0x10368710
 * name: verified (structural evidence: heap_alloc(0x140) when NULL; stores vtable 0x10557a18; returns param_1)
 * unit: 012_capture_context_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10557a18 (vtable 0x10557a18, 0x140 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x140) when NULL; stores vtable 0x10557a18; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"
#include "cluster_map2.h"

cls_10557c88 * cls_10557a18_new(cls_10557a18 *obj)

{
  int byte_off;
  int iter;

  if ((obj != (cls_10557a18 *)0x0) ||
     (obj = (cls_10557a18 *)heap_alloc((void *)0x140), (cls_10557c88 *)obj != (cls_10557c88 *)0x0))
  {
    cls_10557c88_new((cls_10557c88 *)obj);
    ((cls_10557c88 *)obj)->field_0x0 = (uintptr_t)(&DAT_10557a18/*ROM*/);
    ((cls_10557c88 *)obj)->field8_0x14 = 0;
    ((cls_10557c88 *)obj)->field_0x15 = 0;
    *(uint16_t *)&((cls_10557c88 *)obj)->field_0x16 = 0;
    *(uint16_t *)&((cls_10557c88 *)obj)->field_0x18 = 0;
    init_0x50_byte_object_1051e840(&((cls_10557c88 *)obj)->field_0x1c);
    cls_10558e74_new((cls_10558e74 *)&((cls_10557c88 *)obj)->field65_0x6c);
    ((cls_10557c88 *)obj)->field_0x114 = 0;
    cluster_map2_new((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)&((cls_10557c88 *)obj)->field_0x118));
    byte_off = 0;
    ((cls_10557c88 *)obj)->field_0x13c = 0;
    iter = 1;
    do {
      *(uint16_t *)(&((cls_10557c88 *)obj)->field_0x130 + byte_off) = 0;
      *(uint16_t *)(&((cls_10557c88 *)obj)->field_0x132 + byte_off) = 0;
      *(uint16_t *)((uint8_t *)&((cls_10557c88 *)obj)->field_0x134 + byte_off) = 0;
      iter = iter + -1;
      byte_off = byte_off + 6;
    } while (-1 < iter);
  }
  return (cls_10557c88 *)obj;
}
