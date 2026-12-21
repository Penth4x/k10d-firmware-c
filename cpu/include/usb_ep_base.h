#ifndef K10D_USB_EP_BASE_H
#define K10D_USB_EP_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEpBase {
    uint32_t vtable;            /* +0x00 (0x105b74d8) */
} UsbEpBase;

_Static_assert(sizeof(UsbEpBase) == 0x04, "UsbEpBase size");

void usb_ep_base_new(UsbEpBase *self);
void usb_ep_base_delete(UsbEpBase *self, uint param_2);

#endif /* K10D_USB_EP_BASE_H */
