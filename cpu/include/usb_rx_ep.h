#ifndef K10D_USB_RX_EP_H
#define K10D_USB_RX_EP_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_ep_cmd_reg.h"
#include "usb_ep_ctrl_reg.h"
#include "usb_ep_status_reg.h"
#include "usb_dma_channel.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbRxEp {
    cls_105b7498 base;          /* +0x00..+0x0f (vtable@0x00=0x105b72e0) */
    uint32_t fifo_reg;          /* +0x10 */
    UsbEpCmdReg *cmd_reg;       /* +0x14 */
    UsbEpCtrlReg *ctrl_reg;     /* +0x18 */
    UsbEpStatusReg *status_reg; /* +0x1c */
    UsbDmaChannel *dma;         /* +0x20 */
    int *xfer_buf;              /* +0x24 */
    uint32_t max_pkt_size;      /* +0x28 */
    uint32_t fs_max_pkt;        /* +0x2c */
    uint32_t hs_max_pkt;        /* +0x30 */
    uint32_t xfer_status;       /* +0x34 */
} UsbRxEp;

_Static_assert(sizeof(UsbRxEp) == 0x38, "UsbRxEp size");
_Static_assert(offsetof(UsbRxEp, fifo_reg) == 0x10, "UsbRxEp.fifo_reg");
_Static_assert(offsetof(UsbRxEp, dma) == 0x20, "UsbRxEp.dma");
_Static_assert(offsetof(UsbRxEp, max_pkt_size) == 0x28, "UsbRxEp.max_pkt_size");
_Static_assert(offsetof(UsbRxEp, xfer_status) == 0x34, "UsbRxEp.xfer_status");

UsbRxEp *usb_rx_ep_new(UsbRxEp *self, int param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5, int param_6, int param_7);
void usb_rx_ep_delete(UsbRxEp *self, uint param_2);
uint32_t usb_rx_ep_reset(UsbRxEp *self);
void usb_rx_ep_on_speed_change(UsbRxEp *self, int param_2);
bool usb_rx_ep_on_irq(UsbRxEp *self);
uint32_t usb_rx_ep_submit(UsbRxEp *self, int param_2, uint32_t param_3);
uint32_t usb_rx_ep_take_status(UsbRxEp *self);
void usb_rx_ep_start_xfer(UsbRxEp *self, int param_2);
void usb_rx_ep_abort_and_wait(UsbRxEp *self);
uint32_t usb_rx_ep_init_table(uint32_t param_1);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b72e0 * cls_105b72e0_new(cls_105b72e0 *param_1,int param_2,uint32_t param_3,uint32_t param_4,
                uint32_t param_5,int param_6,int param_7);
void cls_105b72e0_delete(cls_105b72e0 *param_1,uint param_2);
uint32_t reset_object_state_and_release_refs(cls_105b72e0 *param_1);
void invoke_virtual_slot_5_and_copy_field_104ac4ee(cls_105b72e0 *param_1,int param_2);
bool check_and_update_timer_state(cls_105b72e0 *param_1);
uint32_t dispatch_on_param_two(cls_105b72e0 *param_1,int param_2,uint32_t param_3);
void update_object_state_and_dispatch_104ac69a(int param_1,int param_2);
void wait_for_flag_clear_with_timeout(int param_1);
uint32_t copy_three_words_from_rom(uint32_t param_1);

#endif /* K10D_USB_RX_EP_H */
