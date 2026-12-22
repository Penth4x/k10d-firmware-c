#ifndef K10D_USB_HDC_MGR_H
#define K10D_USB_HDC_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_ep_cmd_reg.h"
#include "usb_ep_ctrl_reg.h"
#include "usb_ep_status_reg.h"
#include "usb_dma_channel.h"
#include "usb_hdc_ctrl.h"
#include "usb_tx_ep.h"
#include "usb_rx_ep.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbHdcMgr {
    uint8_t num_slots;              /* +0x00 */
    uint8_t pad_01[3];              /* +0x01..+0x03 */
    UsbEpCmdReg **tx_cmd_regs;      /* +0x04 (2 entries) */
    UsbEpCmdReg **rx_cmd_regs;      /* +0x08 (3 entries) */
    UsbEpCtrlReg **tx_ctrl_regs;    /* +0x0c (2 entries) */
    UsbEpCtrlReg **rx_ctrl_regs;    /* +0x10 (3 entries) */
    UsbEpStatusReg **tx_status_regs;/* +0x14 (2 entries) */
    UsbEpStatusReg **rx_status_regs;/* +0x18 (3 entries) */
    UsbDmaChannel *dma_ch;          /* +0x1c */
    void **tx_eps;                  /* +0x20 (slot 0=cls_106210ec, slot 1=UsbTxEp*) */
    UsbRxEp **rx_eps;               /* +0x24 (3 entries) */
    UsbHdcCtrl *hdc_ctrl;           /* +0x28 */
} UsbHdcMgr;

_Static_assert(sizeof(UsbHdcMgr) == 0x2c, "UsbHdcMgr size");
_Static_assert(offsetof(UsbHdcMgr, tx_cmd_regs) == 0x04, "UsbHdcMgr.tx_cmd_regs");
_Static_assert(offsetof(UsbHdcMgr, dma_ch) == 0x1c, "UsbHdcMgr.dma_ch");
_Static_assert(offsetof(UsbHdcMgr, tx_eps) == 0x20, "UsbHdcMgr.tx_eps");
_Static_assert(offsetof(UsbHdcMgr, hdc_ctrl) == 0x28, "UsbHdcMgr.hdc_ctrl");

UsbHdcMgr *usb_hdc_mgr_get_instance(void);
uint32_t usb_hdc_mgr_init(UsbHdcMgr *self);
uint32_t usb_hdc_mgr_enable_all(UsbHdcMgr *self);
void usb_hdc_mgr_teardown(UsbHdcMgr *self);
UsbHdcCtrl *usb_hdc_mgr_get_ctrl(UsbHdcMgr *self);
void usb_hdc_mgr_delete_reg_array_a(UsbHdcMgr *self, int param_2, uint param_3);
void usb_hdc_mgr_delete_reg_array_b(UsbHdcMgr *self, int param_2, uint param_3);
void usb_hdc_mgr_new(UsbHdcMgr *self);
void usb_hdc_mgr_delete(UsbHdcMgr *self, uint param_2);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
void * get_or_init_ram_buffer_104aba0c(void);
uint32_t initialize_exposure_metering_state(byte *param_1);
uint32_t iterate_virtual_object_arrays(void *param_1);
void release_object_slot_references(int param_1);
void invoke_virtual_slot_on_array_104abf04(uint32_t param_1,int param_2,uint param_3);
void invoke_virtual_slot_on_array_104abf48(uint32_t param_1,int param_2,uint param_3);
void alloc_and_zero_struct_104abf8c(uint8_t *param_1);
void free_heap_if_flag_set_104abfd2(int param_1,uint param_2);

#endif /* K10D_USB_HDC_MGR_H */
