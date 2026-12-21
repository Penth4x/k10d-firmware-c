#ifndef K10D_USB_HDC_CTRL_H
#define K10D_USB_HDC_CTRL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int usb_hdc_ctrl_new(cls_105b71d4 *param_1,uint8_t param_2,uint8_t param_3);
void usb_hdc_ctrl_delete(cls_105b71d4 *param_1,uint param_2);
uint32_t usb_hdc_ctrl_alloc_ep_arrays(cls_105b71d4 *param_1);
uint32_t usb_hdc_ctrl_enable_irqs(cls_105b71d4 *param_1);
void usb_hdc_ctrl_free_ep_arrays(cls_105b71d4 *param_1);
void usb_hdc_ctrl_on_irq(cls_105b71d4 *param_1);
uint8_t usb_hdc_ctrl_connect(cls_105b71d4 *param_1,int param_2);
uint32_t usb_hdc_ctrl_disconnect(cls_105b71d4 *param_1);
uint8_t usb_hdc_ctrl_is_connected(cls_105b71d4 *param_1);
uint32_t usb_hdc_ctrl_get_speed(cls_105b71d4 *param_1);
uint32_t usb_hdc_ctrl_poll_reg_bits(void *param_1,uint *param_2,uint param_3,uint param_4,uint param_5);
uint32_t usb_hdc_ctrl_handle_bus_irq(void *param_1);
uint32_t usb_hdc_ctrl_handle_ep_irqs(void *param_1);
uint32_t usb_hdc_ctrl_apply_speed_and_unmask(void *param_1,int param_2);
void usb_hdc_ctrl_set_speed(int param_1,int param_2);
void usb_hdc_ctrl_notify_eps_speed(int param_1,uint32_t param_2);

#endif /* K10D_USB_HDC_CTRL_H */
