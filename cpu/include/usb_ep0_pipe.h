#ifndef K10D_USB_EP0_PIPE_H
#define K10D_USB_EP0_PIPE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_ep_pipe_base.h"
#include "usb_xfer_buf.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEp0Pipe {
    UsbEpPipeBase base;   /* +0x00: vtable = 0x105b7f20 */
    void *cb;             /* +0x04 */
    void *ep;             /* +0x08 */
    void *raw_buf;        /* +0x0c */
    UsbXferBuf *xfer_buf; /* +0x10 */
} UsbEp0Pipe;

_Static_assert(sizeof(UsbEp0Pipe) == 0x14, "UsbEp0Pipe size");
_Static_assert(offsetof(UsbEp0Pipe, base) == 0x00, "UsbEp0Pipe.base");
_Static_assert(offsetof(UsbEp0Pipe, cb) == 0x04, "UsbEp0Pipe.cb");
_Static_assert(offsetof(UsbEp0Pipe, ep) == 0x08, "UsbEp0Pipe.ep");
_Static_assert(offsetof(UsbEp0Pipe, raw_buf) == 0x0c, "UsbEp0Pipe.raw_buf");
_Static_assert(offsetof(UsbEp0Pipe, xfer_buf) == 0x10, "UsbEp0Pipe.xfer_buf");

UsbEp0Pipe *usb_ep0_pipe_new(UsbEp0Pipe *self, uint32_t buf_size);
void usb_ep0_pipe_delete(UsbEp0Pipe *self, uint param_2);
uint32_t usb_ep0_pipe_reset(UsbEp0Pipe *self);
bool usb_ep0_pipe_set_ep(UsbEp0Pipe *self, void *ep);
bool usb_ep0_pipe_set_cb(UsbEp0Pipe *self, void *cb);
uint32_t usb_ep0_pipe_send_status(UsbEp0Pipe *self);
bool usb_ep0_pipe_stall(UsbEp0Pipe *self);
bool usb_ep0_pipe_clear_stall(UsbEp0Pipe *self);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7f08 * cls_105b7f20_new(cls_105b7f20 *param_1,uint32_t param_2);
void cls_105b7f20_delete(cls_105b7f20 *param_1,uint param_2);
uint32_t query_child_flag_zero(cls_105b7f20 *param_1);
uint32_t invoke_virtual_slot_two_and_notify(int *param_1);
bool invoke_virtual_slot_7_104b2a3a(int param_1);
bool invoke_virtual_slot_9_104b2a60(int param_1);

#endif /* K10D_USB_EP0_PIPE_H */
