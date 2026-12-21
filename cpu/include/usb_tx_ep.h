#ifndef K10D_USB_TX_EP_H
#define K10D_USB_TX_EP_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7288 * usb_tx_ep_new(cls_105b7288 *param_1,int param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5,int param_6,int param_7);
void usb_tx_ep_delete(cls_105b7288 *param_1,uint param_2);
uint32_t usb_tx_ep_reset(cls_105b7288 *param_1);
void usb_tx_ep_on_speed_change(cls_105b7288 *param_1,int param_2);
uint32_t usb_tx_ep_on_irq(cls_105b7288 *param_1);
uint32_t usb_tx_ep_submit(cls_105b7288 *param_1,int param_2,int *param_3);
uint32_t usb_tx_ep_take_status(int param_1);
void usb_tx_ep_start_xfer(int param_1,int *param_2);
void usb_tx_ep_abort(int param_1);
uint32_t usb_tx_ep_init_table(uint32_t param_1);

#endif /* K10D_USB_TX_EP_H */
