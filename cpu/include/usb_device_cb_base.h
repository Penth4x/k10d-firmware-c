#ifndef K10D_USB_DEVICE_CB_BASE_H
#define K10D_USB_DEVICE_CB_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbDeviceCbBase {
    uint32_t vtable;              /* +0x00: 0x105b82fc */
} UsbDeviceCbBase;

_Static_assert(sizeof(UsbDeviceCbBase) == 0x04, "UsbDeviceCbBase size");
_Static_assert(offsetof(UsbDeviceCbBase, vtable) == 0x00, "UsbDeviceCbBase.vtable");

void usb_device_cb_base_new(UsbDeviceCbBase *self);
void usb_device_cb_base_delete(UsbDeviceCbBase *self, uint param_2);
uint32_t usb_device_cb_base_default_zero(void);
uint32_t usb_device_cb_base_noop_1(UsbDeviceCbBase *self);
uint32_t usb_device_cb_base_noop_2(UsbDeviceCbBase *self);
uint32_t usb_device_cb_base_noop_3(UsbDeviceCbBase *self);
uint32_t usb_device_cb_base_noop_4(UsbDeviceCbBase *self);
uint32_t usb_device_cb_base_noop_5(UsbDeviceCbBase *self);

#endif /* K10D_USB_DEVICE_CB_BASE_H */
