/* @k10d cls_105b7e7c_new @ 0x104b1498
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b7e7c; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7e7c (vtable 0x105b7e7c, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b7e7c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x104b14b6) overlaps instruction at (ram,0x104b14b4)
    */

int usb_dev_qual_desc_new(cls_105b7e7c *param_1,int param_2,uint32_t param_3,int param_4)

{
  if ((param_1 != (cls_105b7e7c *)0x0) ||
     (param_1 = (cls_105b7e7c *)heap_alloc((void *)0xc), param_1 != (cls_105b7e7c *)0x0)) {
    usb_desc_base_new((cls_105b7e2c *)param_1,10,6);
    ((cls_105b7e2c *)param_1)->field_0x8 = 0x105b7e7c/*ROM*/;
    usb_desc_base_set_u16(&param_1->base_105b7e2c,uRam105f9c0a,2,1);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,0,4);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,0,5);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,0,6);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,*(uint8_t *)(param_2 + 0x105f9bc9/*ROM*/),7);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,*(uint8_t *)(param_4 + 5),8);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,0,9);
  }
  return (int)param_1;
}
