#ifndef K10D_USB_EP0_PIPE_H
#define K10D_USB_EP0_PIPE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7f08 * usb_ep0_pipe_new(cls_105b7f20 *param_1,uint32_t param_2);
void usb_ep0_pipe_delete(cls_105b7f20 *param_1,uint param_2);
uint32_t usb_ep0_pipe_reset(cls_105b7f20 *param_1);
bool usb_ep0_pipe_set_ep(int param_1,int param_2);
bool usb_ep0_pipe_set_cb(int param_1,int param_2);
uint32_t usb_ep0_pipe_send_status(int *param_1);
bool usb_ep0_pipe_stall(int param_1);
bool usb_ep0_pipe_clear_stall(int param_1);

#endif /* K10D_USB_EP0_PIPE_H */
