#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_dev_qual_desc.h"

/* @k10d cls_105b7e7c_new @ 0x104b1498
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b7e7c; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7e7c (vtable 0x105b7e7c, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b7e7c; returns param_1
 * @end */
UsbDevQualDesc *usb_dev_qual_desc_new(UsbDevQualDesc *self, int speed_idx, uint32_t param_3, int cfg_list)
{
  (void)param_3;
  if ((self != (UsbDevQualDesc *)0x0) ||
     (self = (UsbDevQualDesc *)heap_alloc((void *)sizeof(UsbDevQualDesc)), self != (UsbDevQualDesc *)0x0)) {
    usb_desc_base_new(&self->base, 10, 6);
    self->base.vtable = 0x105b7e7c/*ROM*/;
    usb_desc_base_set_u16(&self->base, uRam105f9c0a, 2, 1);
    usb_desc_base_set_u8(&self->base, 0, 4);
    usb_desc_base_set_u8(&self->base, 0, 5);
    usb_desc_base_set_u8(&self->base, 0, 6);
    usb_desc_base_set_u8(&self->base, *(uint8_t *)(speed_idx + 0x105f9bc9/*ROM*/), 7);
    usb_desc_base_set_u8(&self->base, *(uint8_t *)(cfg_list + 5), 8);
    usb_desc_base_set_u8(&self->base, 0, 9);
  }
  return self;
}

/* @k10d cls_105b7e7c_delete @ 0x104b1548
 * name: verified (structural evidence: stores vtable 0x105b7e7c to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7e7c (vtable 0x105b7e7c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7e7c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_dev_qual_desc_delete(UsbDevQualDesc *self, uint param_2)
{
  if (self != (UsbDevQualDesc *)0x0) {
    self->base.vtable = 0x105b7e7c/*ROM*/;
    usb_desc_base_delete(&self->base, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
