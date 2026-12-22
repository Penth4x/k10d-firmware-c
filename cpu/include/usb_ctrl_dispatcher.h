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


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
int * allocate_and_init_six_field_struct(int *param_1);
void destroy_object_with_two_lists(int *param_1,uint param_2);
uint32_t release_object_member_and_flag(int param_1);
uint32_t init_object_and_call_virtual_slot_104b26e4(int param_1,uint32_t param_2);
uint32_t invoke_object_method_with_three_words(int *param_1);
uint32_t invoke_virtual_slot_4_104b27c8(int param_1);
int lookup_value_by_byte_key(int *param_1,uint param_2,int param_3);
bool test_high_bit_of_byte(void *param_1,byte *param_2);

#endif /* K10D_USB_CTRL_DISPATCHER_H */
