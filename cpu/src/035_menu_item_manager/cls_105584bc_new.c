/* @k10d cls_105584bc_new @ 0x10373438
 * name: verified (structural evidence: heap_alloc(0x490) when NULL; stores vtable 0x105584bc; returns param_1)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105584bc (vtable 0x105584bc, 0x490 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x490) when NULL; stores vtable 0x105584bc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_pipe_cmd_ops.h"

cls_10557c88 * cls_105584bc_new(cls_105584bc *obj)

{
  cls_10557c88 *base;

  if ((obj != (cls_105584bc *)0x0) ||
     (obj = (cls_105584bc *)heap_alloc((void *)0x490), (cls_10557c88 *)obj != (cls_10557c88 *)0x0))
  {
    base = (cls_10557c88 *)obj;
    cls_10557c88_new(base);
    base->field_0x0 = (uintptr_t)(&DAT_105584bc/*ROM*/);
    base->field8_0x14 = 0;
    base->field_0x15 = 0;
    base->field_0x18 = 3000;
    base->field_0x1c = 0;
    base->field13_0x1d = 0;
    base->field14_0x1e = 0;
    base->field15_0x1f = 0;
    base->field_0x20 = 0;
    base->field17_0x24 = (uintptr_t)((void *)0x0);
    base->field18_0x28 = 0;
    base->field19_0x29 = 0;
    base->field20_0x2a = 0;
    base->field22_0x2c = 0;
    base->field23_0x2e = 0;
    *(uint16_t *)&base->field24_0x30 = 0;
    base->field26_0x32 = 0;
    base->field27_0x34 = 0;
    base->field28_0x38 = 0;
    cls_105b9458_new((cls_105b9458 *)&base->field_0x3c);
    cls_105b9458_new((cls_105b9458 *)&base->field461_0x250);
    cls_1055a234_new((cls_1055a234 *)&base->field985_0x464);
  }
  return (cls_10557c88 *)obj;
}
