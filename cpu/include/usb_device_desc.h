#ifndef K10D_USB_DEVICE_DESC_H
#define K10D_USB_DEVICE_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_desc_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbDeviceDesc {
    UsbDescBase base; /* +0x00..+0x0b (vtable @ +0x08 = 0x105b7e14) */
} UsbDeviceDesc;

_Static_assert(sizeof(UsbDeviceDesc) == 0x0c, "UsbDeviceDesc size");
_Static_assert(offsetof(UsbDeviceDesc, base) == 0x00, "UsbDeviceDesc.base");

UsbDeviceDesc *usb_device_desc_new(UsbDeviceDesc *self, uint32_t pid, uint32_t i_mfg, uint32_t i_prod,
                                   uint8_t i_serial, int speed_idx, int cfg_info, uint32_t param_8, int cfg_list);
void usb_device_desc_delete(UsbDeviceDesc *self, uint param_2);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
int cls_105b7e14_new(cls_105b7e14 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                    uint8_t param_5,int param_6,int param_7,uint32_t param_8,int param_9);
void cls_105b7e14_delete(cls_105b7e14 *param_1,uint param_2);

#endif /* K10D_USB_DEVICE_DESC_H */
