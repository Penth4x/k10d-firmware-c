#ifndef K10D_USB_CTRL_DISPATCHER_H
#define K10D_USB_CTRL_DISPATCHER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_xfer_buf.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct UsbCtrlDispatcher {
    void **req_handlers;   /* +0x00: 16-entry bRequest handler table */
    void *setup_buf;       /* +0x04: 8-byte SETUP packet buffer */
    UsbXferBuf *xfer_buf;  /* +0x08 */
    void *ep0;             /* +0x0c */
    void **fallback_reqs;  /* +0x10: 2 fallback handlers (OUT/IN) */
    void *active_handler;  /* +0x14 */
} UsbCtrlDispatcher;

_Static_assert(sizeof(UsbCtrlDispatcher) == 0x18, "UsbCtrlDispatcher size");
_Static_assert(offsetof(UsbCtrlDispatcher, req_handlers) == 0x00, "UsbCtrlDispatcher.req_handlers");
_Static_assert(offsetof(UsbCtrlDispatcher, setup_buf) == 0x04, "UsbCtrlDispatcher.setup_buf");
_Static_assert(offsetof(UsbCtrlDispatcher, xfer_buf) == 0x08, "UsbCtrlDispatcher.xfer_buf");
_Static_assert(offsetof(UsbCtrlDispatcher, ep0) == 0x0c, "UsbCtrlDispatcher.ep0");
_Static_assert(offsetof(UsbCtrlDispatcher, fallback_reqs) == 0x10, "UsbCtrlDispatcher.fallback_reqs");
_Static_assert(offsetof(UsbCtrlDispatcher, active_handler) == 0x14, "UsbCtrlDispatcher.active_handler");

UsbCtrlDispatcher *usb_ctrl_dispatcher_new(UsbCtrlDispatcher *self);
void usb_ctrl_dispatcher_delete(UsbCtrlDispatcher *self, uint param_2);
uint32_t usb_ctrl_dispatcher_reset(UsbCtrlDispatcher *self);
uint32_t usb_ctrl_dispatcher_register_req(UsbCtrlDispatcher *self, void *handler, uint req_code);
uint32_t usb_ctrl_dispatcher_bind_ep0(UsbCtrlDispatcher *self, void *ep0);
uint32_t usb_ctrl_dispatcher_handle_setup(UsbCtrlDispatcher *self);
uint32_t usb_ctrl_dispatcher_on_data_done(UsbCtrlDispatcher *self);
void *usb_ctrl_dispatcher_lookup_req(UsbCtrlDispatcher *self, uint req_code, int dir_in);
bool usb_ctrl_dispatcher_is_dir_in(UsbCtrlDispatcher *self, byte *setup);

#endif /* K10D_USB_CTRL_DISPATCHER_H */
