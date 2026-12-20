/* ---------------------------------------------------------------------------
 * fat_dev_ctx.c — FatDevCtx (vtable 0x105aae7c, 0x120 bytes, derives cls_105aae34), 2 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_dev_ctx.h"

/* @k10d fat_dev_ctx_new @ 0x1047e03a
 * name: verified (structural evidence: heap_alloc(0x120) when NULL; stores vtable 0x105aae7c; returns param_1)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aae7c (vtable 0x105aae7c, 0x120 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x120) when NULL; stores vtable 0x105aae7c; returns param_1
 * @end */
int fat_dev_ctx_new(cls_105aae7c *param_1)

{
  if ((param_1 != (cls_105aae7c *)0x0) ||
     (param_1 = (cls_105aae7c *)heap_alloc((void *)0x120), param_1 != (cls_105aae7c *)0x0)) {
    cls_105aae34_new((cls_105aae34 *)param_1);
    ((cls_105aae34 *)param_1)->field_0x11c = 0x105aae7c/*ROM*/;
  }
  return (int)(cls_105aae34 *)param_1;
}

/* @k10d fat_dev_ctx_delete @ 0x1047e074
 * name: verified (structural evidence: stores vtable 0x105aae7c to *this; heap_free(this) under (param_2 & 1))
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aae7c (vtable 0x105aae7c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aae7c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void fat_dev_ctx_delete(cls_105aae7c *param_1,uint param_2)

{
  if (param_1 != (cls_105aae7c *)0x0) {
    param_1->field_0x11c = 0x105aae7c/*ROM*/;
    cls_105aae34_delete(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
