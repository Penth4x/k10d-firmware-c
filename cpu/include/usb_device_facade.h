#ifndef K10D_USB_DEVICE_FACADE_H
#define K10D_USB_DEVICE_FACADE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbDeviceFacade {
    uint8_t tag;                  /* +0x00: 1-byte singleton marker @ 0x80049284 */
} UsbDeviceFacade;

_Static_assert(sizeof(UsbDeviceFacade) == 0x01, "UsbDeviceFacade size");
_Static_assert(offsetof(UsbDeviceFacade, tag) == 0x00, "UsbDeviceFacade.tag");

UsbDeviceFacade *usb_device_facade_get_instance(void);
uint32_t usb_device_facade_init(UsbDeviceFacade *self, uint32_t param_2);
uint32_t usb_device_facade_start(UsbDeviceFacade *self, uint32_t param_2);
void usb_device_facade_teardown(UsbDeviceFacade *self);
void usb_device_facade_diag_stack(void);
uint32_t usb_device_facade_get_hdc_iface(void);
void usb_device_facade_set_ep_cb(UsbDeviceFacade *self, void *cb);
void usb_device_facade_on_vbus(UsbDeviceFacade *self, uint32_t param_2);
void usb_device_facade_set_max_lun(UsbDeviceFacade *self, uint32_t param_2);
void usb_device_facade_new(UsbDeviceFacade *self);
void usb_device_facade_delete(UsbDeviceFacade *self, uint param_2);

#endif /* K10D_USB_DEVICE_FACADE_H */
