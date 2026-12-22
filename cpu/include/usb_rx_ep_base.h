#ifndef K10D_USB_RX_EP_BASE_H
#define K10D_USB_RX_EP_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_ep_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbRxEpBase {
    uint32_t vtable;            /* +0x00 (0x105b7498, derives UsbEpBase) */
    int num_speeds;             /* +0x04 */
    int cur_speed;              /* +0x08 (1-based index) */
    uint16_t *max_pkt_table;    /* +0x0c (array of num_speeds uint16_t) */
} UsbRxEpBase;

_Static_assert(sizeof(UsbRxEpBase) == 0x10, "UsbRxEpBase size");
_Static_assert(offsetof(UsbRxEpBase, num_speeds) == 0x04, "UsbRxEpBase.num_speeds");
_Static_assert(offsetof(UsbRxEpBase, cur_speed) == 0x08, "UsbRxEpBase.cur_speed");
_Static_assert(offsetof(UsbRxEpBase, max_pkt_table) == 0x0c, "UsbRxEpBase.max_pkt_table");

UsbRxEpBase *usb_rx_ep_base_new(UsbRxEpBase *self, int param_2, int param_3);
void usb_rx_ep_base_delete(UsbRxEpBase *self, uint param_2);
uint32_t usb_rx_ep_base_set_speed(UsbRxEpBase *self, int param_2);
uint16_t usb_rx_ep_base_get_max_pkt(UsbRxEpBase *self, int param_2);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7498 * cls_105b7498_new(cls_105b7498 *param_1,int param_2,int param_3);
void cls_105b7498_delete(cls_105b7498 *param_1,uint param_2);
uint32_t invoke_virtual_slot_5_104ad21e(cls_105b7498 *param_1,int param_2);

#endif /* K10D_USB_RX_EP_BASE_H */
