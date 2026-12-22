#ifndef K10D_USB_MSC_BOT_FSM_H
#define K10D_USB_MSC_BOT_FSM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct UsbMscBotFsm {
    int32_t active;        /* +0x00: 0=stopped, 1=running */
    int32_t state;         /* +0x04: 0=idle, 1=cbw, 2=data, 3=csw */
    uint32_t vtable;       /* +0x08: 0x105b7838 (derives cls_105b7da4) */
    void *cmd_dispatcher;  /* +0x0c: BOT CBW/CSW dispatcher */
} UsbMscBotFsm;

_Static_assert(sizeof(UsbMscBotFsm) == 0x10, "UsbMscBotFsm size");
_Static_assert(offsetof(UsbMscBotFsm, active) == 0x00, "UsbMscBotFsm.active");
_Static_assert(offsetof(UsbMscBotFsm, state) == 0x04, "UsbMscBotFsm.state");
_Static_assert(offsetof(UsbMscBotFsm, vtable) == 0x08, "UsbMscBotFsm.vtable");
_Static_assert(offsetof(UsbMscBotFsm, cmd_dispatcher) == 0x0c, "UsbMscBotFsm.cmd_dispatcher");

UsbMscBotFsm *usb_msc_bot_fsm_new(UsbMscBotFsm *self);
void usb_msc_bot_fsm_delete(UsbMscBotFsm *self, uint param_2);
void usb_msc_bot_fsm_abort(UsbMscBotFsm *self);
uint32_t usb_msc_bot_fsm_start(UsbMscBotFsm *self);
bool usb_msc_bot_fsm_stop(UsbMscBotFsm *self);
void usb_msc_bot_fsm_on_reset(UsbMscBotFsm *self);
void usb_msc_bot_fsm_on_suspend(UsbMscBotFsm *self);
void usb_msc_bot_fsm_on_rx(UsbMscBotFsm *self, uint32_t arg);
void usb_msc_bot_fsm_on_tx_done(UsbMscBotFsm *self, uint32_t arg);
void usb_msc_bot_fsm_on_rx_stall(UsbMscBotFsm *self);
void usb_msc_bot_fsm_on_tx_stall(UsbMscBotFsm *self);
bool usb_msc_bot_fsm_step(UsbMscBotFsm *self, int event, uint32_t arg);
bool usb_msc_bot_fsm_state_idle(UsbMscBotFsm *self, int event);
uint32_t usb_msc_bot_fsm_state_cbw(UsbMscBotFsm *self, int event, uint32_t arg);
uint32_t usb_msc_bot_fsm_state_data(UsbMscBotFsm *self, uint32_t event, uint32_t arg);
uint32_t usb_msc_bot_fsm_state_csw(UsbMscBotFsm *self, int event);
uint32_t usb_msc_bot_fsm_exec_cbw(UsbMscBotFsm *self, uint32_t arg);
uint32_t usb_msc_bot_fsm_exec_data(UsbMscBotFsm *self, uint32_t arg);
uint32_t usb_msc_bot_fsm_finish_to_csw(UsbMscBotFsm *self);
void usb_msc_bot_fsm_send_csw(UsbMscBotFsm *self);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
int cls_105b7838_new(cls_105b7838 *param_1);
void cls_105b7838_delete(cls_105b7838 *param_1,uint param_2);
void call_helper_if_field_c_nonzero(cls_105b7838 *param_1);
uint32_t allocate_buffer_if_null(cls_105b7838 *param_1);
void call_helper_with_fixed_args_104af79e(cls_105b7838 *param_1);
void call_helper_with_fixed_args_104af7aa(cls_105b7838 *param_1);
void call_helper_with_one_and_param(cls_105b7838 *param_1,uint32_t param_2);
void call_helper_with_constant_two_104af7c2(cls_105b7838 *param_1,uint32_t param_2);
void call_helper_with_three_args_104af7ce(cls_105b7838 *param_1);
void call_helper_with_fixed_args_104af7da(cls_105b7838 *param_1);
bool dispatch_by_type_field_104af7e6(int *param_1,int param_2,uint32_t param_3);
bool set_flag_on_param_0x80(uint32_t *param_1,int param_2);
uint32_t dispatch_control_command(int *param_1,int param_2,uint32_t param_3);
uint32_t dispatch_param_two_handler(int *param_1,uint32_t param_2,uint32_t param_3);
uint32_t handle_state_transition_request(int *param_1,int param_2);
uint32_t call_subroutine_and_return_status(void *param_1,uint32_t param_2);
uint32_t check_and_handle_status(void *param_1, uint32_t param_2);
uint32_t call_helper_and_return_three(int param_1);
void call_with_offset_c_field_104af9be(int param_1);

#endif /* K10D_USB_MSC_BOT_FSM_H */
