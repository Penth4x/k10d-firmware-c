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
    *(uint32_t *)&((cls_105643d0 *)param_1)->field40_0x40 = 0;
    ((cls_105643d0 *)param_1)->field44_0x44 = 0;
    ((cls_105643d0 *)param_1)->field45_0x45 = 0;
    ((cls_105643d0 *)param_1)->field46_0x46 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field48_0x48 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field52_0x4c = '\0';
    ((cls_105643d0 *)param_1)->field56_0x50 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field57_0x54 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field_0x58 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field64_0x5c = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field66_0x60 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field68_0x64 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field70_0x68 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field72_0x6c = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field74_0x70 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field76_0x74 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field79_0x78 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field81_0x7c = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field83_0x80 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field85_0x84 = 0;
    *(uint16_t *)&((cls_105643d0 *)param_1)->field87_0x86 = 0x0;   /* stock: one 2-byte store */
    *(uint32_t *)&((cls_105643d0 *)param_1)->field89_0x88 = 0;
    *(uint16_t *)&((cls_105643d0 *)param_1)->field91_0x8a = 0x0;   /* stock: one 2-byte store */
    *(uint32_t *)&((cls_105643d0 *)param_1)->field93_0x8c = 0;
    ((cls_105643d0 *)param_1)->field97_0x90 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field98_0x94 = 0x0;   /* stock: one 4-byte store */
    *(uint32_t *)&((cls_105643d0 *)param_1)->field102_0x98 = 0x0;   /* stock: one 4-byte store */
    *(uint32_t *)&((cls_105643d0 *)param_1)->field106_0x9c = 0x0;   /* stock: one 4-byte store */
    *(uint32_t *)&((cls_105643d0 *)param_1)->field110_0xa0 = 0x0;   /* stock: one 4-byte store */
    ((cls_105643d0 *)param_1)->field114_0xa4 = 0;
    ((cls_105643d0 *)param_1)->field115_0xa8 = 0;
    ((cls_105643d0 *)param_1)->field116_0xac = 0;
    ((cls_105643d0 *)param_1)->field117_0xb0 = 0;
    ((cls_105643d0 *)param_1)->field118_0xb4 = 0;
    ((cls_105643d0 *)param_1)->field119_0xb8 = 0;
    ((cls_105643d0 *)param_1)->field120_0xbc = 0;
    ((cls_105643d0 *)param_1)->field121_0xc0 = 0;
    ((cls_105643d0 *)param_1)->field122_0xc4 = 0;
    ((cls_105643d0 *)param_1)->field123_0xc8 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field124_0xcc = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field128_0xd0 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field132_0xd4 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field136_0xd8 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field140_0xdc = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field144_0xe0 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field148_0xe4 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field152_0xe8 = 0;
    *(uint32_t *)&((cls_105643d0 *)param_1)->field156_0xec = 0;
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
