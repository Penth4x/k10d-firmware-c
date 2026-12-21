/* @k10d cls_105d5428_new @ 0x1050a7c2
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105d5428; returns param_1)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d5428 (vtable 0x105d5428, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105d5428; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
uint32_t * cls_105d5428_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105d5428/*ROM*/;
    param_1[1] = 0x105d5458/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}
