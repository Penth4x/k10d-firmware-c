/* @k10d cls_10565040_new @ 0x103a57ec
 * name: verified (structural evidence: heap_alloc(0x13c) when NULL; stores vtable 0x10565040; returns param_1)
 * unit: 045_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10565040 (vtable 0x10565040, 0x13c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x13c) when NULL; stores vtable 0x10565040; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

cls_105643d0 * cls_10565040_new(cls_10565040 *param_1)

{
  if ((param_1 != (cls_10565040 *)0x0) ||
     (param_1 = (cls_10565040 *)heap_alloc((void *)0x13c), (cls_105643d0 *)param_1 != (cls_105643d0 *)0x0))
  {
    cls_105643d0_new((cls_105643d0 *)param_1);
    ((cls_105643d0 *)param_1)->field_0x0 = (uintptr_t)((void *)0x10565040/*ROM*/);
    param_1->field_0x40 = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x44) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x45) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x46) = 0x0;
    param_1->field_0x48 = 0x0;
    param_1->field_0x4c = 0x0;
    param_1->field_0x50 = 0x0;
    param_1->field_0x54 = 0x0;
    param_1->field_0x58 = 0x0;
    param_1->field_0x5c = 0x0;
    param_1->field_0x60 = 0x0;
    param_1->field_0x64 = 0x0;
    param_1->field_0x68 = 0x0;
    param_1->field_0x6c = 0x0;
    param_1->field_0x70 = 0x0;
    param_1->field_0x74 = 0x0;
    param_1->field_0x78 = 0x0;
    param_1->field_0x7c = 0x0;
    param_1->field_0x80 = 0x0;
    param_1->field_0x84 = 0x0;
    param_1->field_0x88 = 0x0;
    param_1->field_0x8c = 0x0;
    param_1->field_0x90 = 0x0;
    param_1->field_0x94 = 0x0;
    param_1->field_0x98 = 0x0;
    param_1->field_0x9c = 0x0;
    param_1->field_0xa0 = 0x0;
    param_1->field_0xa4 = 0x0;
    param_1->field_0xa8 = 0x0;
    param_1->field_0xac = 0x0;
    param_1->field_0xb0 = 0x0;
    param_1->field_0xb4 = 0x0;
    param_1->field_0xb8 = 0x0;
    param_1->field_0xbc = 0x0;
    param_1->field_0xc0 = 0x0;
    param_1->field_0xc4 = 0x0;
    param_1->field_0xc8 = 0x0;
    param_1->field_0xcc = 0x0;
    param_1->field_0xd0 = 0x0;
    param_1->field_0xd4 = 0x0;
    param_1->field_0xd8 = 0x0;
    param_1->field_0xdc = 0x0;
    param_1->field_0xe0 = 0x0;
    param_1->field_0xe4 = 0x0;
    param_1->field_0xe8 = 0x0;
    param_1->field_0xec = 0x0;
    initialize_lens_update_object(&((cls_105643d0 *)param_1)->field160_0xf0,0x10);
    initialize_lens_update_object(&((cls_105643d0 *)param_1)->field176_0x100,0x10);
    param_1->field_0x110 = 0x0;
    param_1->field_0x112 = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x114) = 0x100;
    param_1->field_0x116 = 0x0;
    param_1->field_0x118 = 0x0;
    param_1->field_0x11a = 0x0;
    param_1->field_0x11c = 0x1;
    param_1->field_0x120 = 0x1;
    param_1->field_0x124 = 0x0;
    param_1->field_0x128 = 0x0;
    param_1->field_0x12c = 0x0;
    param_1->field_0x130 = 0x0;
    param_1->field_0x132 = 0x0;
    param_1->field_0x134 = 0x0;
    param_1->field_0x136 = 0x0;
    param_1->field_0x138 = 0x0;
  }
  return (cls_105643d0 *)param_1;
}
