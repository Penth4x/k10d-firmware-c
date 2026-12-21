#ifndef K10D_USB_PIPE_PAIR_H
#define K10D_USB_PIPE_PAIR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b81b0 * usb_pipe_pair_new(cls_105b8160 *param_1);
void usb_pipe_pair_delete(cls_105b8160 *param_1,uint param_2);
uint32_t usb_pipe_pair_stub_one(void);
uint32_t usb_pipe_pair_noop_1(uint32_t param_1);
uint32_t usb_pipe_pair_reset(cls_105b8160 *param_1);
void usb_pipe_pair_rx_start(cls_105b8160 *param_1);
void usb_pipe_pair_rx_poll(cls_105b8160 *param_1);
void usb_pipe_pair_tx_start(cls_105b8160 *param_1);
void usb_pipe_pair_tx_poll(cls_105b8160 *param_1);
uint32_t usb_pipe_pair_noop_2(uint32_t param_1);

#endif /* K10D_USB_PIPE_PAIR_H */
