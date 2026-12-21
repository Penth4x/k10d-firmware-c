/* @k10d cls_105b96e4_new @ 0x104cecfc
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b96e4; returns param_1)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b96e4 (vtable 0x105b96e4, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b96e4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
cls_1059e380 * cls_105b96e4_new(cls_105b96e4 *param_1)

{
  if ((param_1 != (cls_105b96e4 *)0x0) ||
     (param_1 = (cls_105b96e4 *)heap_alloc((void *)8), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)param_1));
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105b96e4/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}
