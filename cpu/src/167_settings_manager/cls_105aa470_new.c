/* @k10d cls_105aa470_new @ 0x104761c6
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aa470; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa470 (vtable 0x105aa470, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aa470; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
uint32_t * cls_105aa470_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa470/*ROM*/;
    param_1[1] = 0;
  }
  return param_1;
}
