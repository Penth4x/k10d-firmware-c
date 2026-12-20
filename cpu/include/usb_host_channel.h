/* ---------------------------------------------------------------------------
 * usb_host_channel.h — UsbHostChannel (vtable 0x105ab720, 0x2c bytes: USB/PTP tether storage transfer channel), 20 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef USB_HOST_CHANNEL_H
#define USB_HOST_CHANNEL_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct UsbHostChannel {
  uint32_t vtable;       /* +0x00: primary vtable (0x105ab720) */
  uint32_t sdfs_vtable;  /* +0x04: secondary vtable (0x105ab780, SdFsIface) */
  uint32_t xfer_vtable;  /* +0x08: tertiary vtable (0x105ab7b8, cls_1059e4b0) */
  uint32_t arg_a;        /* +0x0c */
  uint32_t arg_b;        /* +0x10 */
  uint32_t pending_op;   /* +0x14 */
  uint32_t sem[2];       /* +0x18..+0x1f: cls_105a2be0 semaphore */
  uint32_t evflag[2];    /* +0x20..+0x27: cls_105a2af8 event flag */
  uint8_t  locked;       /* +0x28 */
  uint8_t  _pad[3];      /* +0x29..+0x2b */
} UsbHostChannel;

_Static_assert(offsetof(UsbHostChannel, sem) == 0x18, "UsbHostChannel.sem");
_Static_assert(offsetof(UsbHostChannel, evflag) == 0x20, "UsbHostChannel.evflag");
_Static_assert(offsetof(UsbHostChannel, locked) == 0x28, "UsbHostChannel.locked");
_Static_assert(sizeof(UsbHostChannel) == 0x2c, "UsbHostChannel size");

UsbHostChannel *usb_host_channel_new(UsbHostChannel *self);
void usb_host_channel_delete(UsbHostChannel *self, uint flags);
bool usb_host_channel_init(UsbHostChannel *self);
uint32_t usb_host_channel_start(void);
UsbHostChannel *usb_host_channel_stop(UsbHostChannel *self);
bool usb_host_channel_open_file(UsbHostChannel *self, uint32_t param_2, uint32_t param_3);
bool usb_host_channel_close_file(UsbHostChannel *self);
bool usb_host_channel_abort(UsbHostChannel *self);
bool usb_host_channel_read(UsbHostChannel *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
bool usb_host_channel_write(UsbHostChannel *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
uint8_t usb_host_channel_is_locked(UsbHostChannel *self);
uint32_t usb_host_channel_on_transfer(UsbHostChannel *self, uint32_t param_2, int param_3);
uint32_t usb_host_channel_lock(UsbHostChannel *self);
uint32_t usb_host_channel_unlock(UsbHostChannel *self);
uint32_t usb_host_channel_on_open_ack(UsbHostChannel *self, int param_2);
uint32_t usb_host_channel_fill_write_hdr(UsbHostChannel *self, int param_2);
uint32_t usb_host_channel_on_close_ack(UsbHostChannel *self);
void usb_host_channel_set_pending(UsbHostChannel *self, uint32_t a, uint32_t b);
void usb_host_channel_clear_pending(UsbHostChannel *self);
bool usb_host_channel_wait_ack(UsbHostChannel *self, uint32_t op);

#endif /* USB_HOST_CHANNEL_H */
