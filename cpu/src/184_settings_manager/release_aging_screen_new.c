/* @k10d release_aging_screen_new @ 0x10489a6c
 * name: verified (structural evidence: heap_alloc(0x70) when NULL; stores vtable 0x105b3928; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3928 (vtable 0x105b3928, 0x70 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x70) when NULL; stores vtable 0x105b3928; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

int release_aging_screen_new(cls_105b3928 *param_1)

{
  if ((param_1 != (cls_105b3928 *)0x0) ||
     (param_1 = (cls_105b3928 *)heap_alloc((void *)0x70), param_1 != (cls_105b3928 *)0x0)) {
    svc_screen_base_new((SvcScreenBase *)(uintptr_t)((cls_105b2e98 *)param_1));
    cls_105a2c1c_new((cls_105a2c1c *)&param_1->field_0x4c);
    param_1->field_0x48 = (uintptr_t)(&DAT_105b3928/*ROM*/);
    param_1->field_0x5c = (uintptr_t)(&DAT_105b3958/*ROM*/);
    cls_105a2af8_new((cls_105a2af8 *)&param_1->field_0x60);
    param_1->field_0x68 = 0;
    param_1->field_0x6c = 0;
    wait_flg_obj(&param_1->field_0x60,0);
    alloc_pool_and_init_task(&param_1->base_105a2c1c,0x10,0x1000,4);
  }
  return (int)param_1;
}
