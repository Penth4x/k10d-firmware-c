/* @k10d cls_10566478_new @ 0x103b2f42
 * name: verified (structural evidence: heap_alloc(0x6c) when NULL; stores vtable 0x10566478; returns param_1)
 * unit: 050_debug_settings_menu (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10566478 (vtable 0x10566478, 0x6c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x6c) when NULL; stores vtable 0x10566478; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105643d0 * cls_10566478_new(cls_10566478 *param_1)

{
  if ((param_1 != (cls_10566478 *)0x0) ||
     (param_1 = (cls_10566478 *)heap_alloc((void *)0x6c), (cls_105643d0 *)param_1 != (cls_105643d0 *)0x0)) {
    cls_105643d0_new((cls_105643d0 *)param_1);
    ((cls_105643d0 *)param_1)->field_0x0 = (uintptr_t)((void *)0x10566478/*ROM*/);
    /* field initialisation exactly as stock 0x103b2f42 stores it (offset, width, value) */
    *(uint32_t *)((uint8_t *)param_1 + 0x40) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x44) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x45) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x46) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x48) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x4a) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x66) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x67) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x68) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x64) = 0x24;
    *(uint16_t *)((uint8_t *)param_1 + 0x62) = 0x22;
    *(uint16_t *)((uint8_t *)param_1 + 0x60) = 0x21;
    *(uint16_t *)((uint8_t *)param_1 + 0x5e) = 0x20;
    *(uint16_t *)((uint8_t *)param_1 + 0x5c) = 0x1e;
    *(uint16_t *)((uint8_t *)param_1 + 0x5a) = 0x1c;
    *(uint16_t *)((uint8_t *)param_1 + 0x58) = 0x1b;
    *(uint16_t *)((uint8_t *)param_1 + 0x56) = 0x1a;
    *(uint16_t *)((uint8_t *)param_1 + 0x54) = 0x18;
    *(uint16_t *)((uint8_t *)param_1 + 0x52) = 0x16;
    *(uint16_t *)((uint8_t *)param_1 + 0x50) = 0x15;
    *(uint16_t *)((uint8_t *)param_1 + 0x4e) = 0x14;
    *(uint16_t *)((uint8_t *)param_1 + 0x4c) = 0x12;
  }
  return (cls_105643d0 *)param_1;
}
