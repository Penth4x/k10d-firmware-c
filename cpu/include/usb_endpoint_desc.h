#ifndef K10D_USB_ENDPOINT_DESC_H
#define K10D_USB_ENDPOINT_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int usb_endpoint_desc_new(cls_105b7e94 *param_1,byte param_2,char param_3,uint32_t param_4, uint16_t param_5,uint8_t param_6);
void usb_endpoint_desc_delete(cls_105b7e94 *param_1,uint param_2);

#endif /* K10D_USB_ENDPOINT_DESC_H */
