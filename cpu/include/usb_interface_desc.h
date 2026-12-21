#ifndef K10D_USB_INTERFACE_DESC_H
#define K10D_USB_INTERFACE_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_desc_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbInterfaceDesc {
    UsbDescBase base; /* +0x00..+0x0b (vtable @ +0x08 = 0x105b7eac) */
} UsbInterfaceDesc;

_Static_assert(sizeof(UsbInterfaceDesc) == 0x0c, "UsbInterfaceDesc size");
_Static_assert(offsetof(UsbInterfaceDesc, base) == 0x00, "UsbInterfaceDesc.base");

UsbInterfaceDesc *usb_interface_desc_new(UsbInterfaceDesc *self, uint32_t if_num, uint32_t alt_set,
                                         uint32_t num_eps, uint8_t if_class, uint8_t if_sub, uint8_t if_proto, uint8_t i_if);
void usb_interface_desc_delete(UsbInterfaceDesc *self, uint param_2);

#endif /* K10D_USB_INTERFACE_DESC_H */
