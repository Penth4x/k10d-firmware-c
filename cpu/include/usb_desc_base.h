#ifndef K10D_USB_DESC_BASE_H
#define K10D_USB_DESC_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7e2c * usb_desc_base_new(cls_105b7e2c *param_1,int param_2,uint8_t param_3);
void usb_desc_base_delete(cls_105b7e2c *param_1,uint param_2);
void usb_desc_base_write_to_buf(cls_105d6d30 *param_1,int *param_2,uint param_3);
bool usb_desc_base_set_u8(cls_105b7e2c *param_1,uint8_t param_2,uint param_3);
uint32_t usb_desc_base_set_u16(cls_105b7e2c *param_1,uint32_t param_2,uint param_3,int param_4);
uint32_t usb_desc_base_set_u32(int *param_1,uint32_t param_2,uint param_3,int param_4);
bool usb_desc_base_copy_bytes(int *param_1,uint8_t *param_2,int param_3,int param_4);

#endif /* K10D_USB_DESC_BASE_H */
