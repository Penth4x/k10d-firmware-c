#ifndef K10D_USB_DEVICE_DESC_H
#define K10D_USB_DEVICE_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int usb_device_desc_new(cls_105b7e14 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint8_t param_5,int param_6,int param_7,uint32_t param_8,int param_9);
void usb_device_desc_delete(cls_105b7e14 *param_1,uint param_2);

#endif /* K10D_USB_DEVICE_DESC_H */
