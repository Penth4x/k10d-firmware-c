#ifndef K10D_USB_EP_CMD_REG_H
#define K10D_USB_EP_CMD_REG_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b709c * usb_ep_cmd_reg_new(cls_105b709c *param_1,int param_2);
void usb_ep_cmd_reg_delete(cls_105b709c *param_1,uint param_2);
uint32_t usb_ep_cmd_reg_init_table(uint32_t param_1);

#endif /* K10D_USB_EP_CMD_REG_H */
