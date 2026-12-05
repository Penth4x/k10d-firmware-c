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
#include "globals.h"
#include "funcs.h"

cls_105643d0 * cls_10565040_new(cls_10565040 *param_1)

{
  if ((param_1 != (cls_10565040 *)0x0) ||
     (param_1 = (cls_10565040 *)heap_alloc((void *)0x13c), (cls_105643d0 *)param_1 != (cls_105643d0 *)0x0))
  {
    cls_105643d0_new((cls_105643d0 *)param_1);
    ((cls_105643d0 *)param_1)->field_0x0 = (uintptr_t)((void *)0x10565040/*ROM*/);
    *(uint32_t *)((uint8_t *)param_1 + 0x40) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x44) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x45) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x46) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x48) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x4c) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x50) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x54) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x58) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x5c) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x60) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x64) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x68) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x6c) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x70) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x74) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x78) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x7c) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x80) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x84) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x88) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x8c) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x90) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x94) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x98) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x9c) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xa0) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xa4) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xa8) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xac) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xb0) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xb4) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xb8) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xbc) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xc0) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xc4) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xc8) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xcc) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xd0) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xd4) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xd8) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xdc) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xe0) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xe4) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xe8) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0xec) = 0x0;
    initialize_lens_update_object(&((cls_105643d0 *)param_1)->field160_0xf0,0x10);
    initialize_lens_update_object(&((cls_105643d0 *)param_1)->field176_0x100,0x10);
    ((cls_105643d0 *)param_1)->field192_0x110 = 0;
    ((cls_105643d0 *)param_1)->field193_0x112 = 0;
    ((cls_105643d0 *)param_1)->field194_0x114 = 0x100;
    ((cls_105643d0 *)param_1)->field195_0x116 = 0;
    *(uint16_t *)&((cls_105643d0 *)param_1)->field196_0x118 = 0;
    ((cls_105643d0 *)param_1)->field197_0x119 = 0;
    ((cls_105643d0 *)param_1)->field198_0x11a = 0;
    ((cls_105643d0 *)param_1)->field199_0x11c = 1;
    ((cls_105643d0 *)param_1)->field200_0x120 = 1;
    ((cls_105643d0 *)param_1)->field201_0x124 = 0;
    ((cls_105643d0 *)param_1)->field202_0x128 = 0;
    ((cls_105643d0 *)param_1)->field203_0x12c = 0;
    ((cls_105643d0 *)param_1)->field204_0x130 = 0;
    ((cls_105643d0 *)param_1)->field205_0x132 = 0;
    ((cls_105643d0 *)param_1)->field206_0x134 = 0;
    ((cls_105643d0 *)param_1)->field207_0x136 = 0;
    ((cls_105643d0 *)param_1)->field208_0x138 = 0;
  }
  return (cls_105643d0 *)param_1;
}
