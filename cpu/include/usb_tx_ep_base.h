#ifndef K10D_USB_TX_EP_BASE_H
#define K10D_USB_TX_EP_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_ep_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbTxEpBase {
    uint32_t vtable;            /* +0x00 (0x105b7458, derives UsbEpBase) */
    int num_speeds;             /* +0x04 */
    int cur_speed;              /* +0x08 (1-based index) */
    uint16_t *max_pkt_table;    /* +0x0c (array of num_speeds uint16_t) */
} UsbTxEpBase;

_Static_assert(sizeof(UsbTxEpBase) == 0x10, "UsbTxEpBase size");
_Static_assert(offsetof(UsbTxEpBase, num_speeds) == 0x04, "UsbTxEpBase.num_speeds");
_Static_assert(offsetof(UsbTxEpBase, cur_speed) == 0x08, "UsbTxEpBase.cur_speed");
_Static_assert(offsetof(UsbTxEpBase, max_pkt_table) == 0x0c, "UsbTxEpBase.max_pkt_table");

UsbTxEpBase *usb_tx_ep_base_new(UsbTxEpBase *self, int param_2, int param_3);
void usb_tx_ep_base_delete(UsbTxEpBase *self, uint param_2);
uint32_t usb_tx_ep_base_set_speed(UsbTxEpBase *self, int param_2);
uint16_t usb_tx_ep_base_get_max_pkt(UsbTxEpBase *self, int param_2);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7458 * cls_105b7458_new(cls_105b7458 *param_1,int param_2,int param_3);
void cls_105b7458_delete(cls_105b7458 *param_1,uint param_2);
uint32_t invoke_virtual_slot_5_and_store_param(cls_105b7458 *param_1,int param_2);

#endif /* K10D_USB_TX_EP_BASE_H */
