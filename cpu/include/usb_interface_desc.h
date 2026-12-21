#ifndef K10D_USB_INTERFACE_DESC_H
#define K10D_USB_INTERFACE_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int usb_interface_desc_new(cls_105b7eac *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint8_t param_5,uint8_t param_6,uint8_t param_7,uint8_t param_8);
void usb_interface_desc_delete(cls_105b7eac *param_1,uint param_2);

#endif /* K10D_USB_INTERFACE_DESC_H */
