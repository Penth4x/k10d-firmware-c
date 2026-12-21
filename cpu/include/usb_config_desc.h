#ifndef K10D_USB_CONFIG_DESC_H
#define K10D_USB_CONFIG_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_desc_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbConfigDesc {
    UsbDescBase base; /* +0x00..+0x0b (vtable @ +0x08 = 0x105b7dfc) */
} UsbConfigDesc;

_Static_assert(sizeof(UsbConfigDesc) == 0x0c, "UsbConfigDesc size");
_Static_assert(offsetof(UsbConfigDesc, base) == 0x00, "UsbConfigDesc.base");

UsbConfigDesc *usb_config_desc_new(UsbConfigDesc *self, char cfg_idx, uint32_t str_idx, int other_speed,
                                   int power_idx, uint32_t param_6, int iface_list, int ep_list);
void usb_config_desc_delete(UsbConfigDesc *self, uint param_2);
uint usb_config_desc_append_subdescs(UsbConfigDesc *self, int list, uint offset);

#endif /* K10D_USB_CONFIG_DESC_H */
