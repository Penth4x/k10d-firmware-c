#ifndef K10D_USB_PTP_DATA_PIPE_H
#define K10D_USB_PTP_DATA_PIPE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7f08 * usb_ptp_data_pipe_new(cls_105b7f50 *param_1);
void usb_ptp_data_pipe_delete(cls_105b7f50 *param_1,uint param_2);
uint32_t usb_ptp_data_pipe_reset(cls_105b7f50 *param_1);
bool usb_ptp_data_pipe_set_ep(int param_1,int param_2);
bool usb_ptp_data_pipe_set_cb(int param_1,int param_2);
uint32_t usb_ptp_data_pipe_on_rx_done(int param_1);
uint32_t usb_ptp_data_pipe_on_tx_done(int param_1);
bool usb_ptp_data_pipe_prep_rx(int param_1,uint32_t param_2,uint32_t param_3);
bool usb_ptp_data_pipe_prep_tx(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t usb_ptp_data_pipe_start_rx(int param_1);
uint32_t usb_ptp_data_pipe_start_tx(int param_1);
uint32_t usb_ptp_data_pipe_stage_buf(int param_1,uint32_t *param_2,uint32_t param_3);
void usb_ptp_data_pipe_notify_ctrl(int *param_1);

#endif /* K10D_USB_PTP_DATA_PIPE_H */
