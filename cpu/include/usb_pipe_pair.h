#ifndef K10D_USB_PIPE_PAIR_H
#define K10D_USB_PIPE_PAIR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_pipe_pair_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbPipePair {
    uint32_t vtable;              /* +0x00: 0x105b8160 (extends UsbPipePairBase) */
    void *rx_ep;                  /* +0x04: UsbRxEp* */
    void *tx_ep;                  /* +0x08: UsbTxEp* */
} UsbPipePair;

_Static_assert(sizeof(UsbPipePair) == 0x0c, "UsbPipePair size");
_Static_assert(offsetof(UsbPipePair, vtable) == 0x00, "UsbPipePair.vtable");
_Static_assert(offsetof(UsbPipePair, rx_ep) == 0x04, "UsbPipePair.rx_ep");
_Static_assert(offsetof(UsbPipePair, tx_ep) == 0x08, "UsbPipePair.tx_ep");

UsbPipePair *usb_pipe_pair_new(UsbPipePair *self);
void usb_pipe_pair_delete(UsbPipePair *self, uint param_2);
uint32_t usb_pipe_pair_stub_one(void);
uint32_t usb_pipe_pair_noop_1(UsbPipePair *self);
uint32_t usb_pipe_pair_reset(UsbPipePair *self);
void usb_pipe_pair_rx_start(UsbPipePair *self);
void usb_pipe_pair_rx_poll(UsbPipePair *self);
void usb_pipe_pair_tx_start(UsbPipePair *self);
void usb_pipe_pair_tx_poll(UsbPipePair *self);
uint32_t usb_pipe_pair_noop_2(UsbPipePair *self);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b81b0 * cls_105b8160_new(cls_105b8160 *param_1);
void cls_105b8160_delete(cls_105b8160 *param_1,uint param_2);
uint32_t check_two_virtual_slots(cls_105b8160 *param_1);
void invoke_virtual_slot_13_104b3cd4(cls_105b8160 *param_1);
void invoke_virtual_slot_seven_104b3cee(cls_105b8160 *param_1);
void invoke_virtual_slot_13_104b3d08(cls_105b8160 *param_1);
void invoke_virtual_slot_seven_104b3d24(cls_105b8160 *param_1);

#endif /* K10D_USB_PIPE_PAIR_H */
