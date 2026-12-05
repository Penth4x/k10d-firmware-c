/* @k10d cls_10565d08_new @ 0x103ada9c
 * name: verified (structural evidence: heap_alloc(0x58) when NULL; stores vtable 0x10565d08; returns param_1)
 * unit: 049_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10565d08 (vtable 0x10565d08, 0x58 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x58) when NULL; stores vtable 0x10565d08; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105643d0 * cls_10565d08_new(cls_10565d08 *param_1)

{
  if ((param_1 != (cls_10565d08 *)0x0) ||
     (param_1 = (cls_10565d08 *)heap_alloc((void *)0x58), (cls_105643d0 *)param_1 != (cls_105643d0 *)0x0)) {
    cls_105643d0_new((cls_105643d0 *)param_1);
    cls_105a2a8c_new((cls_105a2a8c *)&((cls_105643d0 *)param_1)->field40_0x40);
    ((cls_105643d0 *)param_1)->field_0x0 = (uintptr_t)((void *)0x10565d08/*ROM*/);
    *(uint32_t *)((uint8_t *)param_1 + 0x44) = 0x10565da8;
    *(uint8_t *)((uint8_t *)param_1 + 0x48) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x49) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x4a) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x4c) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x4e) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x4f) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x50) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x54) = 0x12c;
  }
  return (cls_105643d0 *)param_1;
}
