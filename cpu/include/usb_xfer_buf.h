#ifndef K10D_USB_XFER_BUF_H
#define K10D_USB_XFER_BUF_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbXferBuf {
    uint32_t data;              /* +0x00 (buffer base address) */
    uint32_t capacity;          /* +0x04 (buffer byte capacity) */
    uint32_t read_pos;          /* +0x08 (consumer byte offset) */
    uint32_t write_pos;         /* +0x0c (producer byte offset) */
    uint8_t flags;              /* +0x10 */
    uint8_t pad_11[3];          /* +0x11..+0x13 */
} UsbXferBuf;

_Static_assert(sizeof(UsbXferBuf) == 0x14, "UsbXferBuf size");
_Static_assert(offsetof(UsbXferBuf, capacity) == 0x04, "UsbXferBuf.capacity");
_Static_assert(offsetof(UsbXferBuf, read_pos) == 0x08, "UsbXferBuf.read_pos");
_Static_assert(offsetof(UsbXferBuf, write_pos) == 0x0c, "UsbXferBuf.write_pos");
_Static_assert(offsetof(UsbXferBuf, flags) == 0x10, "UsbXferBuf.flags");

UsbXferBuf *usb_xfer_buf_new(UsbXferBuf *self);
void usb_xfer_buf_delete(UsbXferBuf *self, uint param_2);
void usb_xfer_buf_init_empty(UsbXferBuf *self, uint32_t param_2, uint32_t param_3, uint8_t param_4);
void usb_xfer_buf_init_full(UsbXferBuf *self, uint32_t param_2, uint32_t param_3, uint8_t param_4);
void usb_xfer_buf_reset(UsbXferBuf *self, int param_2);
uint usb_xfer_buf_advance_write(UsbXferBuf *self, uint param_2);
uint usb_xfer_buf_advance_read(UsbXferBuf *self, uint param_2);
int usb_xfer_buf_write_words(UsbXferBuf *self, uint32_t *param_2, uint32_t param_3);
int usb_xfer_buf_copy_from_buf(UsbXferBuf *self, UsbXferBuf *param_2, uint32_t param_3);
int usb_xfer_buf_write_bytes(UsbXferBuf *self, uint8_t *param_2, uint32_t param_3);
uint usb_xfer_buf_write_from_fifo(UsbXferBuf *self, uint32_t *param_2, uint param_3);
int usb_xfer_buf_read_words(UsbXferBuf *self, void *param_2, uint32_t param_3);
int usb_xfer_buf_copy_to_buf(UsbXferBuf *self, UsbXferBuf *param_2, uint32_t param_3);
uint32_t usb_xfer_buf_read_bytes(UsbXferBuf *self, uint8_t *param_2, uint32_t param_3);
uint usb_xfer_buf_read_to_fifo(UsbXferBuf *self, uint32_t *param_2, uint param_3);
void usb_xfer_buf_init_shift(void);

#endif /* K10D_USB_XFER_BUF_H */
