#ifndef K10D_USB_MSC_DATA_PIPE_H
#define K10D_USB_MSC_DATA_PIPE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_ep_pipe_base.h"
#include "usb_xfer_buf.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct UsbMscDataPipe {
    UsbEpPipeBase base;   /* +0x00: vtable = 0x105b7f38 */
    void *cb;             /* +0x04 */
    void *ep;             /* +0x08 */
    UsbXferBuf *xfer_buf; /* +0x0c */
    void *staging_buf;    /* +0x10: 512 B */
    uint32_t staging_len; /* +0x14 */
    uint32_t xfer_state;  /* +0x18: 0=idle,1=rx_prep,2=tx_prep,3=rx_busy,4=tx_busy,5/6=stall */
} UsbMscDataPipe;

_Static_assert(sizeof(UsbMscDataPipe) == 0x1c, "UsbMscDataPipe size");
_Static_assert(offsetof(UsbMscDataPipe, base) == 0x00, "UsbMscDataPipe.base");
_Static_assert(offsetof(UsbMscDataPipe, cb) == 0x04, "UsbMscDataPipe.cb");
_Static_assert(offsetof(UsbMscDataPipe, ep) == 0x08, "UsbMscDataPipe.ep");
_Static_assert(offsetof(UsbMscDataPipe, xfer_buf) == 0x0c, "UsbMscDataPipe.xfer_buf");
_Static_assert(offsetof(UsbMscDataPipe, staging_buf) == 0x10, "UsbMscDataPipe.staging_buf");
_Static_assert(offsetof(UsbMscDataPipe, staging_len) == 0x14, "UsbMscDataPipe.staging_len");
_Static_assert(offsetof(UsbMscDataPipe, xfer_state) == 0x18, "UsbMscDataPipe.xfer_state");

UsbMscDataPipe *usb_msc_data_pipe_new(UsbMscDataPipe *self);
void usb_msc_data_pipe_delete(UsbMscDataPipe *self, uint param_2);
uint32_t usb_msc_data_pipe_reset(UsbMscDataPipe *self);
bool usb_msc_data_pipe_set_ep(UsbMscDataPipe *self, void *ep);
bool usb_msc_data_pipe_set_cb(UsbMscDataPipe *self, void *cb);
uint32_t usb_msc_data_pipe_on_rx_done(UsbMscDataPipe *self);
uint32_t usb_msc_data_pipe_on_tx_done(UsbMscDataPipe *self);
bool usb_msc_data_pipe_prep_rx(UsbMscDataPipe *self, uint32_t buf, uint32_t len, uint8_t flags);
bool usb_msc_data_pipe_prep_tx(UsbMscDataPipe *self, uint32_t buf, uint32_t len, uint8_t flags);
uint32_t usb_msc_data_pipe_start_rx(UsbMscDataPipe *self);
uint32_t usb_msc_data_pipe_start_tx(UsbMscDataPipe *self);
uint32_t usb_msc_data_pipe_stall_rx(UsbMscDataPipe *self);
uint32_t usb_msc_data_pipe_stall_tx(UsbMscDataPipe *self);
uint32_t usb_msc_data_pipe_stage_buf(UsbMscDataPipe *self, uint32_t *src, uint32_t len);
void usb_msc_data_pipe_notify_ctrl(UsbMscDataPipe *self);

#endif /* K10D_USB_MSC_DATA_PIPE_H */
