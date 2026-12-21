#ifndef K10D_USB_ENDPOINT_DESC_H
#define K10D_USB_ENDPOINT_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_desc_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEndpointDesc {
    UsbDescBase base; /* +0x00..+0x0b (vtable @ +0x08 = 0x105b7e94) */
} UsbEndpointDesc;

_Static_assert(sizeof(UsbEndpointDesc) == 0x0c, "UsbEndpointDesc size");
_Static_assert(offsetof(UsbEndpointDesc, base) == 0x00, "UsbEndpointDesc.base");

UsbEndpointDesc *usb_endpoint_desc_new(UsbEndpointDesc *self, byte ep_num, char dir_in, uint32_t attr,
                                       uint16_t max_pkt, uint8_t interval);
void usb_endpoint_desc_delete(UsbEndpointDesc *self, uint param_2);

#endif /* K10D_USB_ENDPOINT_DESC_H */
