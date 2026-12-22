#ifndef K10D_USB_TX_EP_H
#define K10D_USB_TX_EP_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_ep_cmd_reg.h"
#include "usb_ep_ctrl_reg.h"
#include "usb_ep_status_reg.h"
#include "usb_dma_channel.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbTxEp {
    cls_105b7458 base;          /* +0x00..+0x0f (vtable@0x00=0x105b7288) */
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
} UsbTxEp;

_Static_assert(sizeof(UsbTxEp) == 0x38, "UsbTxEp size");
_Static_assert(offsetof(UsbTxEp, fifo_reg) == 0x10, "UsbTxEp.fifo_reg");
_Static_assert(offsetof(UsbTxEp, dma) == 0x20, "UsbTxEp.dma");
_Static_assert(offsetof(UsbTxEp, max_pkt_size) == 0x28, "UsbTxEp.max_pkt_size");
_Static_assert(offsetof(UsbTxEp, xfer_status) == 0x34, "UsbTxEp.xfer_status");

UsbTxEp *usb_tx_ep_new(UsbTxEp *self, int param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5, int param_6, int param_7);
void usb_tx_ep_delete(UsbTxEp *self, uint param_2);
uint32_t usb_tx_ep_reset(UsbTxEp *self);
void usb_tx_ep_on_speed_change(UsbTxEp *self, int param_2);
uint32_t usb_tx_ep_on_irq(UsbTxEp *self);
uint32_t usb_tx_ep_submit(UsbTxEp *self, int param_2, int *param_3);
uint32_t usb_tx_ep_take_status(UsbTxEp *self);
void usb_tx_ep_start_xfer(UsbTxEp *self, int *param_2);
void usb_tx_ep_abort(UsbTxEp *self);
uint32_t usb_tx_ep_init_table(uint32_t param_1);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7288 * cls_105b7288_new(cls_105b7288 *param_1,int param_2,uint32_t param_3,uint32_t param_4,
                uint32_t param_5,int param_6,int param_7);
void cls_105b7288_delete(cls_105b7288 *param_1,uint param_2);
uint32_t reset_and_unlink_list_nodes(cls_105b7288 *param_1);
void invoke_virtual_slot_5_and_copy_field_104ac0fe(cls_105b7288 *param_1,int param_2);
uint32_t evaluate_state_transition_flags(cls_105b7288 *param_1);
uint32_t set_state_flag_and_dispatch(cls_105b7288 *param_1,int param_2,int *param_3);
void store_and_dispatch_buffer_update(int param_1,int *param_2);
void call_seventh_vtable_slot(int param_1);
uint32_t copy_two_words_to_sram(uint32_t param_1);

#endif /* K10D_USB_TX_EP_H */
