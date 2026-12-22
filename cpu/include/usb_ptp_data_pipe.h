#ifndef K10D_USB_PTP_DATA_PIPE_H
#define K10D_USB_PTP_DATA_PIPE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_ep_pipe_base.h"
#include "usb_xfer_buf.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct UsbPtpDataPipe {
    UsbEpPipeBase base;   /* +0x00: vtable = 0x105b7f50 */
    void *cb;             /* +0x04 */
    void *ep;             /* +0x08 */
    UsbXferBuf *xfer_buf; /* +0x0c */
    void *staging_buf;    /* +0x10: 512 B */
    uint32_t staging_len; /* +0x14 */
    uint32_t xfer_state;  /* +0x18: 0=idle,1=rx_prep,2=tx_prep,3=rx_busy,4=tx_busy */
} UsbPtpDataPipe;

_Static_assert(sizeof(UsbPtpDataPipe) == 0x1c, "UsbPtpDataPipe size");
_Static_assert(offsetof(UsbPtpDataPipe, base) == 0x00, "UsbPtpDataPipe.base");
_Static_assert(offsetof(UsbPtpDataPipe, cb) == 0x04, "UsbPtpDataPipe.cb");
_Static_assert(offsetof(UsbPtpDataPipe, ep) == 0x08, "UsbPtpDataPipe.ep");
_Static_assert(offsetof(UsbPtpDataPipe, xfer_buf) == 0x0c, "UsbPtpDataPipe.xfer_buf");
_Static_assert(offsetof(UsbPtpDataPipe, staging_buf) == 0x10, "UsbPtpDataPipe.staging_buf");
_Static_assert(offsetof(UsbPtpDataPipe, staging_len) == 0x14, "UsbPtpDataPipe.staging_len");
_Static_assert(offsetof(UsbPtpDataPipe, xfer_state) == 0x18, "UsbPtpDataPipe.xfer_state");

UsbPtpDataPipe *usb_ptp_data_pipe_new(UsbPtpDataPipe *self);
void usb_ptp_data_pipe_delete(UsbPtpDataPipe *self, uint param_2);
uint32_t usb_ptp_data_pipe_reset(UsbPtpDataPipe *self);
bool usb_ptp_data_pipe_set_ep(UsbPtpDataPipe *self, void *ep);
bool usb_ptp_data_pipe_set_cb(UsbPtpDataPipe *self, void *cb);
uint32_t usb_ptp_data_pipe_on_rx_done(UsbPtpDataPipe *self);
uint32_t usb_ptp_data_pipe_on_tx_done(UsbPtpDataPipe *self);
bool usb_ptp_data_pipe_prep_rx(UsbPtpDataPipe *self, uint32_t buf, uint32_t len);
bool usb_ptp_data_pipe_prep_tx(UsbPtpDataPipe *self, uint32_t buf, uint32_t len);
uint32_t usb_ptp_data_pipe_start_rx(UsbPtpDataPipe *self);
uint32_t usb_ptp_data_pipe_start_tx(UsbPtpDataPipe *self);
uint32_t usb_ptp_data_pipe_stage_buf(UsbPtpDataPipe *self, uint32_t *src, uint32_t len);
void usb_ptp_data_pipe_notify_ctrl(UsbPtpDataPipe *self);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7f08 * cls_105b7f50_new(cls_105b7f50 *param_1);
void cls_105b7f50_delete(cls_105b7f50 *param_1,uint param_2);
uint32_t query_child_object_flag(cls_105b7f50 *param_1);
uint32_t check_and_dispatch_state_change_104b2fb6(int param_1);
uint32_t check_and_dispatch_state_transition(int param_1);
bool call_once_if_flag_zero(int param_1,uint32_t param_2,uint32_t param_3);
bool init_object_if_flag_zero(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t process_pending_state_transition_104b30dc(int param_1);
uint32_t process_state_transition_104b3148(int param_1);
uint32_t store_result_at_offset_0x14_104b31b6(int param_1,uint32_t *param_2,uint32_t param_3);
void invoke_two_virtual_methods_104b31d8(int *param_1);

#endif /* K10D_USB_PTP_DATA_PIPE_H */
