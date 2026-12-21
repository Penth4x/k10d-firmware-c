#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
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
UsbDeviceDesc *usb_device_desc_new(UsbDeviceDesc *self, uint32_t pid, uint32_t i_mfg, uint32_t i_prod,
                                   uint8_t i_serial, int speed_idx, int cfg_info, uint32_t param_8, int cfg_list)
{
  (void)param_8;
  if ((self != (UsbDeviceDesc *)0x0) ||
     (self = (UsbDeviceDesc *)heap_alloc((void *)sizeof(UsbDeviceDesc)), self != (UsbDeviceDesc *)0x0)) {
    usb_desc_base_new(&self->base, 0x12, 1);
    self->base.vtable = 0x105b7e14/*ROM*/;
    usb_desc_base_set_u16(&self->base, uRam105f9c0a, 2, 1);
    usb_desc_base_set_u8(&self->base, 0, 4);
    usb_desc_base_set_u8(&self->base, 0, 5);
    usb_desc_base_set_u8(&self->base, 0, 6);
    usb_desc_base_set_u8(&self->base, *(uint8_t *)(speed_idx + 0x105f9bc9/*ROM*/), 7);
    usb_desc_base_set_u16(&self->base, *(uint16_t *)(cfg_info + 8), 8, 1);
    usb_desc_base_set_u16(&self->base, pid, 10, 1);
    usb_desc_base_set_u16(&self->base, *(uint16_t *)(cfg_info + 2), 0xc, 1);
    usb_desc_base_set_u8(&self->base, (uint8_t)i_mfg, 0xe);
    usb_desc_base_set_u8(&self->base, (uint8_t)i_prod, 0xf);
    usb_desc_base_set_u8(&self->base, i_serial, 0x10);
    usb_desc_base_set_u8(&self->base, *(uint8_t *)(cfg_list + 5), 0x11);
  }
  return self;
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
void usb_device_desc_delete(UsbDeviceDesc *self, uint param_2)
{
  if (self != (UsbDeviceDesc *)0x0) {
    self->base.vtable = 0x105b7e14/*ROM*/;
    usb_desc_base_delete(&self->base, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
