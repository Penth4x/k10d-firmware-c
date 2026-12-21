#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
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
UsbEndpointDesc *usb_endpoint_desc_new(UsbEndpointDesc *self, byte ep_num, char dir_in, uint32_t attr,
                                       uint16_t max_pkt, uint8_t interval)
{
  if ((self != (UsbEndpointDesc *)0x0) ||
     (self = (UsbEndpointDesc *)heap_alloc((void *)sizeof(UsbEndpointDesc)), self != (UsbEndpointDesc *)0x0)) {
    usb_desc_base_new(&self->base, 7, 5);
    self->base.vtable = 0x105b7e94/*ROM*/;
    usb_desc_base_set_u8(&self->base, (uint8_t)(dir_in << 7 | ep_num), 2);
    usb_desc_base_set_u8(&self->base, (uint8_t)attr, 3);
    usb_desc_base_set_u16(&self->base, max_pkt, 4, 1);
    usb_desc_base_set_u8(&self->base, interval, 6);
  }
  return self;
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
void usb_endpoint_desc_delete(UsbEndpointDesc *self, uint param_2)
{
  if (self != (UsbEndpointDesc *)0x0) {
    self->base.vtable = 0x105b7e94/*ROM*/;
    usb_desc_base_delete(&self->base, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
