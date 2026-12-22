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


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
int cls_105b7dfc_new(cls_105b7dfc *param_1,char param_2,uint32_t param_3,int param_4,int param_5,
                    uint32_t param_6,int param_7,int param_8);
void cls_105b7dfc_delete(cls_105b7dfc *param_1,uint param_2);
uint iterate_and_dispatch_byte_records(int *param_1,int param_2,uint param_3);

#endif /* K10D_USB_CONFIG_DESC_H */
