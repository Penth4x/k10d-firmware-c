/* @k10d cls_1059e100_new @ 0x10426e56
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e100; returns param_1)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e100 (vtable 0x1059e100, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059e100; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_1059e100_new(uint32_t *obj_ptr)

{
  if ((obj_ptr != 0) ||
     (obj_ptr = (uint32_t *)heap_alloc((void *)4), obj_ptr != 0)) {
    *obj_ptr = (uint32_t)&DAT_1059e100/*ROM*/;
  }
  return;
}
