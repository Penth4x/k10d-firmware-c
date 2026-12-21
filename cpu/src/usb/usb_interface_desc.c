#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_interface_desc.h"

/* @k10d cls_105b7eac_new @ 0x104b163c
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b7eac; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7eac (vtable 0x105b7eac, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b7eac; returns param_1
 * @end */
UsbInterfaceDesc *usb_interface_desc_new(UsbInterfaceDesc *self, uint32_t if_num, uint32_t alt_set,
                                         uint32_t num_eps, uint8_t if_class, uint8_t if_sub, uint8_t if_proto, uint8_t i_if)
{
  if ((self != (UsbInterfaceDesc *)0x0) ||
     (self = (UsbInterfaceDesc *)heap_alloc((void *)sizeof(UsbInterfaceDesc)), self != (UsbInterfaceDesc *)0x0)) {
    usb_desc_base_new(&self->base, 9, 4);
    self->base.vtable = 0x105b7eac/*ROM*/;
    usb_desc_base_set_u8(&self->base, (uint8_t)if_num, 2);
    usb_desc_base_set_u8(&self->base, (uint8_t)alt_set, 3);
    usb_desc_base_set_u8(&self->base, (uint8_t)num_eps, 4);
    usb_desc_base_set_u8(&self->base, if_class, 5);
    usb_desc_base_set_u8(&self->base, if_sub, 6);
    usb_desc_base_set_u8(&self->base, if_proto, 7);
    usb_desc_base_set_u8(&self->base, i_if, 8);
  }
  return self;
}

/* @k10d cls_105b7eac_delete @ 0x104b16e2
 * name: verified (structural evidence: stores vtable 0x105b7eac to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7eac (vtable 0x105b7eac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7eac to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_interface_desc_delete(UsbInterfaceDesc *self, uint param_2)
{
  if (self != (UsbInterfaceDesc *)0x0) {
    self->base.vtable = 0x105b7eac/*ROM*/;
    usb_desc_base_delete(&self->base, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
