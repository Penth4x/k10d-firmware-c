#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_desc_base.h"
#include "usb_device_desc.h"

/* @k10d cls_105b7e14_new @ 0x104b0770
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b7e14; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7e14 (vtable 0x105b7e14, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b7e14; returns param_1
 * @end */
/* WARNING: Instruction at (ram,0x104b0792) overlaps instruction at (ram,0x104b0790)
    */

int usb_device_desc_new(cls_105b7e14 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                    uint8_t param_5,int param_6,int param_7,uint32_t param_8,int param_9)

{
  if ((param_1 != (cls_105b7e14 *)0x0) ||
     (param_1 = (cls_105b7e14 *)heap_alloc((void *)0xc), param_1 != (cls_105b7e14 *)0x0)) {
    usb_desc_base_new((cls_105b7e2c *)param_1,0x12,1);
    ((cls_105b7e2c *)param_1)->field_0x8 = 0x105b7e14/*ROM*/;
    usb_desc_base_set_u16(&param_1->base_105b7e2c,uRam105f9c0a,2,1);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,0,4);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,0,5);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,0,6);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,*(uint8_t *)(param_6 + 0x105f9bc9/*ROM*/),7);
    usb_desc_base_set_u16(&param_1->base_105b7e2c,*(uint16_t *)(param_7 + 8),8,1);
    usb_desc_base_set_u16(&param_1->base_105b7e2c,param_2,10,1);
    usb_desc_base_set_u16(&param_1->base_105b7e2c,*(uint16_t *)(param_7 + 2),0xc,1);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,param_3,0xe);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,param_4,0xf);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,param_5,0x10);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,*(uint8_t *)(param_9 + 5),0x11);
  }
  return (int)param_1;
}

/* @k10d cls_105b7e14_delete @ 0x104b087c
 * name: verified (structural evidence: stores vtable 0x105b7e14 to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7e14 (vtable 0x105b7e14): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7e14 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_device_desc_delete(cls_105b7e14 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7e14 *)0x0) {
    param_1->field_0x8 = 0x105b7e14/*ROM*/;
    usb_desc_base_delete((cls_105b7e2c *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
