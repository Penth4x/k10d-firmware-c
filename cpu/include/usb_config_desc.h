#ifndef K10D_USB_CONFIG_DESC_H
#define K10D_USB_CONFIG_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int usb_config_desc_new(cls_105b7dfc *param_1,char param_2,uint32_t param_3,int param_4,int param_5, uint32_t param_6,int param_7,int param_8);
void usb_config_desc_delete(cls_105b7dfc *param_1,uint param_2);
uint usb_config_desc_append_subdescs(int *param_1,int param_2,uint param_3);

#endif /* K10D_USB_CONFIG_DESC_H */
