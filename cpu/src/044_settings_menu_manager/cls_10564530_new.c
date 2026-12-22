/* @k10d cls_10564530_new @ 0x1039fe1e
 * name: verified (structural evidence: heap_alloc(0xa0) when NULL; stores vtable 0x10564530; returns param_1)
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10564530 (vtable 0x10564530, 0xa0 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xa0) when NULL; stores vtable 0x10564530; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

cls_105643d0 * cls_10564530_new(cls_10564530 *param_1)

{
  if ((param_1 != (cls_10564530 *)0x0) ||
     (param_1 = (cls_10564530 *)heap_alloc((void *)0xa0), (cls_105643d0 *)param_1 != (cls_105643d0 *)0x0)) {
    cls_105643d0_new((cls_105643d0 *)param_1);
    ((cls_105643d0 *)param_1)->field_0x0 = (uintptr_t)((void *)0x10564530/*ROM*/);
    initialize_lens_update_object(&((cls_105643d0 *)param_1)->field40_0x40,0x10);
    param_1->field_0x50 = 0x0;
    param_1->field_0x54 = 0x2b;
    param_1->field_0x56 = 0x30;
    param_1->field_0x58 = 0x23;
    param_1->field_0x5a = 0x2;
    param_1->field_0x5c = 0x2;
    param_1->field_0x5e = 0x23;
    param_1->field_0x60 = 0x27;
    param_1->field_0x62 = 0x2b;
    param_1->field_0x64 = 0x1d;
    param_1->field_0x66 = 0x3c;
    param_1->field_0x68 = 0x3c;
    param_1->field_0x6a = 0x1d;
    param_1->field_0x6c = 0x24;
    param_1->field_0x6e = 0x6;
    param_1->field_0x70 = 0x25;
    param_1->field_0x72 = 0x6;
    param_1->field_0x74 = 0x25;
    param_1->field_0x76 = 0x6;
    param_1->field_0x78 = 0x27;
    param_1->field_0x7a = 0x7;
    param_1->field_0x7c = 0x1a;
    param_1->field_0x7e = 0x25;
    param_1->field_0x80 = 0x1a;
    param_1->field_0x82 = 0x25;
    param_1->field_0x84 = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x86) = 0x24;
    *(uint16_t *)((uint8_t *)param_1 + 0x88) = 0x6;
    *(uint16_t *)((uint8_t *)param_1 + 0x8a) = 0x25;
    *(uint16_t *)((uint8_t *)param_1 + 0x8c) = 0x6;
    *(uint32_t *)((uint8_t *)param_1 + 0x90) = 0xfa0;
    *(uint32_t *)((uint8_t *)param_1 + 0x94) = 0xfa0;
    *(uint32_t *)((uint8_t *)param_1 + 0x98) = 0xfa0;
    *(uint32_t *)((uint8_t *)param_1 + 0x9c) = 0xfa0;
  }
  return (cls_105643d0 *)param_1;
}
