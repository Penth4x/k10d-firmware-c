/* @k10d cls_105b3370_new @ 0x1048823a
 * name: verified (structural evidence: heap_alloc(0x54) when NULL; stores vtable 0x105b3370; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3370 (vtable 0x105b3370, 0x54 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x54) when NULL; stores vtable 0x105b3370; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

int cls_105b3370_new(cls_105b3370 *param_1)

{
  if ((param_1 != (cls_105b3370 *)0x0) ||
     (param_1 = (cls_105b3370 *)heap_alloc((void *)0x54), param_1 != (cls_105b3370 *)0x0)) {
    svc_screen_base_new((SvcScreenBase *)(uintptr_t)((cls_105b2e98 *)param_1));
    param_1->field_0x48 = (uint32_t)&DAT_105b3370/*ROM*/;
    param_1->field_0x48 = 0x105b3370;
    *(uint8_t *)((uint8_t *)param_1 + 0x4c) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x4d) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x4e) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x4f) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x50) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x51) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x52) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x53) = 0x0;
    param_1->field_0x44 = 0x2;
  }
  return (int)param_1;
}
