#ifndef K10D_USB_TX_EP_BASE_H
#define K10D_USB_TX_EP_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7458 * usb_tx_ep_base_new(cls_105b7458 *param_1,int param_2,int param_3);
void usb_tx_ep_base_delete(cls_105b7458 *param_1,uint param_2);
uint32_t usb_tx_ep_base_set_speed(cls_105b7458 *param_1,int param_2);
uint16_t usb_tx_ep_base_get_max_pkt(int param_1,int param_2);

#endif /* K10D_USB_TX_EP_BASE_H */
