/* @k10d nv_settings_subsystem_new @ 0x10484328
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105ab8d4; returns param_1)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab8d4 (vtable 0x105ab8d4, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105ab8d4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * nv_settings_subsystem_new(cls_105ab8d4 *obj)

{
  if ((obj != (cls_105ab8d4 *)0x0) ||
     (obj = (cls_105ab8d4 *)heap_alloc((void *)8), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)obj);
    ((cls_1059e380 *)obj)->field_0x0 = (uint32_t)&DAT_105ab8d4/*ROM*/;
    ((cls_1059e380 *)obj)->field1_0x4 = (uint32_t)(void *)0x0;
  }
  return (cls_1059e380 *)obj;
}
