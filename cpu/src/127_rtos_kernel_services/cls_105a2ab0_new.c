/* @k10d cls_105a2ab0_new @ 0x10459462
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105a2ab0; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2ab0 (vtable 0x105a2ab0, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105a2ab0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105a2ab0_new(cls_105a2ab0 *obj)

{
  /* Allocate on first call (obj == NULL), then stamp vtable and zero data fields. */
  if ((obj != 0) ||
     (obj = (cls_105a2ab0 *)heap_alloc((void *)0xc), obj != 0)) {
    obj->field_0x8 = (uint32_t)&DAT_105a2ab0/*ROM*/;
    obj->field_0x0 = 0;
    obj->field_0x4 = 0;
  }
  return;
}
