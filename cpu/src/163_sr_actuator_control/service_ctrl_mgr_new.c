/* @k10d service_ctrl_mgr_new @ 0x10470e68
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a97bc; returns param_1)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a97bc (vtable 0x105a97bc, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a97bc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * service_ctrl_mgr_new(cls_1059e380 *obj)

{
  if ((obj != (cls_1059e380 *)0x0) ||
     (obj = (cls_1059e380 *)heap_alloc((void *)8), obj != (cls_1059e380 *)0x0)) {
    cls_1059e380_new(obj);
    obj->field_0x0 = (uint32_t)&DAT_105a97bc/*ROM*/;
    obj->field1_0x4 = 0;
  }
  return obj;
}
