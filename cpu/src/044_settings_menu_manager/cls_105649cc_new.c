/* @k10d cls_105649cc_new @ 0x103a123e
 * name: verified (structural evidence: heap_alloc(0x11c) when NULL; stores vtable 0x105649cc; returns param_1)
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105649cc (vtable 0x105649cc, 0x11c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x11c) when NULL; stores vtable 0x105649cc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105643d0 * cls_105649cc_new(cls_105649cc *param_1)

{
  if ((param_1 != (cls_105649cc *)0x0) ||
     (param_1 = (cls_105649cc *)heap_alloc((void *)0x11c), (cls_105643d0 *)param_1 != (cls_105643d0 *)0x0))
  {
    cls_105643d0_new((cls_105643d0 *)param_1);
    ((cls_105643d0 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105649cc/*ROM*/);
    *(uint8_t *)((uint8_t *)param_1 + 0x40) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x41) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x42) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x43) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x44) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x45) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x46) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x48) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x4a) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x4c) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x4d) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x4e) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x118) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x119) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x50) = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x52) = 0x18;
    *(uint16_t *)((uint8_t *)param_1 + 0x54) = 0x1a;
    *(uint16_t *)((uint8_t *)param_1 + 0x56) = 0x1b;
    *(uint16_t *)((uint8_t *)param_1 + 0x58) = 0x1c;
    *(uint16_t *)((uint8_t *)param_1 + 0x5a) = 0x1e;
    *(uint16_t *)((uint8_t *)param_1 + 0x5c) = 0x20;
    *(uint16_t *)((uint8_t *)param_1 + 0x5e) = 0x21;
    *(uint16_t *)((uint8_t *)param_1 + 0x60) = 0x22;
    *(uint16_t *)((uint8_t *)param_1 + 0x62) = 0x24;
    *(uint16_t *)((uint8_t *)param_1 + 0x64) = 0x26;
    *(uint16_t *)((uint8_t *)param_1 + 0x66) = 0x27;
    *(uint16_t *)((uint8_t *)param_1 + 0x68) = 0x28;
    *(uint16_t *)((uint8_t *)param_1 + 0x6a) = 0x2a;
    *(uint16_t *)((uint8_t *)param_1 + 0x6c) = 0x2c;
    *(uint16_t *)((uint8_t *)param_1 + 0x6e) = 0x2d;
    *(uint16_t *)((uint8_t *)param_1 + 0x70) = 0x2e;
    *(uint16_t *)((uint8_t *)param_1 + 0x72) = 0x30;
    *(uint16_t *)((uint8_t *)param_1 + 0x74) = 0x32;
    *(uint16_t *)((uint8_t *)param_1 + 0x76) = 0x33;
    *(uint16_t *)((uint8_t *)param_1 + 0x78) = 0x34;
    *(uint16_t *)((uint8_t *)param_1 + 0x7a) = 0x36;
    *(uint16_t *)((uint8_t *)param_1 + 0x7c) = 0x38;
    *(uint16_t *)((uint8_t *)param_1 + 0x7e) = 0x39;
    *(uint16_t *)((uint8_t *)param_1 + 0x80) = 0x3a;
    *(uint16_t *)((uint8_t *)param_1 + 0x82) = 0x3c;
    *(uint8_t *)((uint8_t *)param_1 + 0xb4) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0xcc) = 0x1;
    *(uint8_t *)((uint8_t *)param_1 + 0xce) = 0x2;
    *(uint8_t *)((uint8_t *)param_1 + 0xcf) = 0x3;
    *(uint8_t *)((uint8_t *)param_1 + 0xd0) = 0x4;
    *(uint8_t *)((uint8_t *)param_1 + 0xd2) = 0x5;
    *(uint8_t *)((uint8_t *)param_1 + 0xd4) = 0x6;
    *(uint8_t *)((uint8_t *)param_1 + 0xd5) = 0x7;
    *(uint8_t *)((uint8_t *)param_1 + 0xd6) = 0x8;
    *(uint8_t *)((uint8_t *)param_1 + 0xd8) = 0x9;
    *(uint8_t *)((uint8_t *)param_1 + 0xda) = 0xa;
    *(uint8_t *)((uint8_t *)param_1 + 0xdb) = 0xb;
    *(uint8_t *)((uint8_t *)param_1 + 0xdc) = 0xc;
    *(uint8_t *)((uint8_t *)param_1 + 0xde) = 0xd;
    *(uint8_t *)((uint8_t *)param_1 + 0xe0) = 0xe;
    *(uint8_t *)((uint8_t *)param_1 + 0xe1) = 0xf;
    *(uint8_t *)((uint8_t *)param_1 + 0xe2) = 0x10;
    *(uint8_t *)((uint8_t *)param_1 + 0xe4) = 0x11;
    *(uint8_t *)((uint8_t *)param_1 + 0xe6) = 0x12;
    *(uint8_t *)((uint8_t *)param_1 + 0xe7) = 0x13;
    *(uint8_t *)((uint8_t *)param_1 + 0xe8) = 0x14;
    *(uint8_t *)((uint8_t *)param_1 + 0xea) = 0x15;
    *(uint8_t *)((uint8_t *)param_1 + 0xec) = 0x16;
    *(uint8_t *)((uint8_t *)param_1 + 0xed) = 0x17;
    *(uint8_t *)((uint8_t *)param_1 + 0xee) = 0x18;
    *(uint8_t *)((uint8_t *)param_1 + 0xf0) = 0x19;
  }
  return (cls_105643d0 *)param_1;
}
