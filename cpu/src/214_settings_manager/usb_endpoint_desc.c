#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_desc_base.h"
#include "usb_endpoint_desc.h"

/* @k10d cls_105b7e94_new @ 0x104b1580
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b7e94; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7e94 (vtable 0x105b7e94, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b7e94; returns param_1
 * @end */
/* WARNING: Instruction at (ram,0x104b15a2) overlaps instruction at (ram,0x104b15a0)
    */

int usb_endpoint_desc_new(cls_105b7e94 *param_1,byte param_2,char param_3,uint32_t param_4,
                    uint16_t param_5,uint8_t param_6)

{
  if ((param_1 != (cls_105b7e94 *)0x0) ||
     (param_1 = (cls_105b7e94 *)heap_alloc((void *)0xc), param_1 != (cls_105b7e94 *)0x0)) {
    usb_desc_base_new((cls_105b7e2c *)param_1,7,5);
    ((cls_105b7e2c *)param_1)->field_0x8 = 0x105b7e94/*ROM*/;
    usb_desc_base_set_u8(&param_1->base_105b7e2c,param_3 << 7 | param_2,2);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,param_4,3);
    usb_desc_base_set_u16(&param_1->base_105b7e2c,param_5,4,1);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,param_6,6);
  }
  return (int)param_1;
}

/* @k10d cls_105b7e94_delete @ 0x104b1604
 * name: verified (structural evidence: stores vtable 0x105b7e94 to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7e94 (vtable 0x105b7e94): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7e94 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_endpoint_desc_delete(cls_105b7e94 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7e94 *)0x0) {
    param_1->field_0x8 = 0x105b7e94/*ROM*/;
    usb_desc_base_delete((cls_105b7e2c *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
