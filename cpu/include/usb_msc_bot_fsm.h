#ifndef K10D_USB_MSC_BOT_FSM_H
#define K10D_USB_MSC_BOT_FSM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int usb_msc_bot_fsm_new(cls_105b7838 *param_1);
void usb_msc_bot_fsm_delete(cls_105b7838 *param_1,uint param_2);
void usb_msc_bot_fsm_abort(cls_105b7838 *param_1);
uint32_t usb_msc_bot_fsm_start(cls_105b7838 *param_1);
bool usb_msc_bot_fsm_stop(int *param_1);
void usb_msc_bot_fsm_on_reset(cls_105b7838 *param_1);
void usb_msc_bot_fsm_on_suspend(cls_105b7838 *param_1);
void usb_msc_bot_fsm_on_rx(cls_105b7838 *param_1,uint32_t param_2);
void usb_msc_bot_fsm_on_tx_done(cls_105b7838 *param_1,uint32_t param_2);
void usb_msc_bot_fsm_on_rx_stall(cls_105b7838 *param_1);
void usb_msc_bot_fsm_on_tx_stall(cls_105b7838 *param_1);
bool usb_msc_bot_fsm_step(int *param_1,int param_2,uint32_t param_3);
bool usb_msc_bot_fsm_state_idle(uint32_t *param_1,int param_2);
uint32_t usb_msc_bot_fsm_state_cbw(int *param_1,int param_2,uint32_t param_3);
uint32_t usb_msc_bot_fsm_state_data(int *param_1,uint32_t param_2,uint32_t param_3);
uint32_t usb_msc_bot_fsm_state_csw(int *param_1,int param_2);
uint32_t usb_msc_bot_fsm_exec_cbw(void *param_1,uint32_t param_2);
uint32_t usb_msc_bot_fsm_exec_data(void *param_1, uint32_t param_2);
uint32_t usb_msc_bot_fsm_finish_to_csw(int param_1);
void usb_msc_bot_fsm_send_csw(int param_1);

#endif /* K10D_USB_MSC_BOT_FSM_H */
