/* @k10d cpucom_cam_ctrl_mgr_new @ 0x104bb39e
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b931c; returns param_1)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b931c (vtable 0x105b931c, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b931c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * cpucom_cam_ctrl_mgr_new(cls_105b931c *obj)

{
  if ((obj != (cls_105b931c *)0x0) ||
     (obj = (cls_105b931c *)heap_alloc((void *)0xc), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
    cls_1059e380 *base = (cls_1059e380 *)obj;
    cls_1059e380_new(base);
    base->field_0x0   = (uint32_t)&DAT_105b931c/*ROM*/;
    base->field1_0x4  = (uint32_t)(void *)0x0;
    base->field2_0x8  = (uint32_t)(void *)0x0;
  }
  return (cls_1059e380 *)obj;
}
