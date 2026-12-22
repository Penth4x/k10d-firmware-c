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


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
uint32_t * alloc_and_zero_small_object(uint32_t *param_1);
void zero_four_words_and_maybe_free(uint32_t *param_1,uint param_2);
void clear_two_fields_and_reset(uint32_t *param_1,int param_2);
uint advance_buffer_read_pointer_104ad326(int *param_1,uint param_2);
uint advance_buffer_read_pointer_104ad348(int *param_1,uint param_2);
int advance_buffer_pointer(int *param_1,uint32_t *param_2,uint32_t param_3);
int dispatch_aligned_or_unaligned_copy(int *param_1,int *param_2,uint32_t param_3);
int advance_stream_read_cursor(int *param_1,uint8_t *param_2,uint32_t param_3);
uint append_bytes_to_dynamic_buffer(int *param_1,uint32_t *param_2,uint param_3);
int advance_buffer_read_pointer_104ad4f8(int *param_1,void *param_2,uint32_t param_3);
int dispatch_buffer_copy(int *param_1,int *param_2,uint32_t param_3);
uint32_t append_to_buffer(int *param_1,uint8_t *param_2,uint32_t param_3);
uint read_bytes_from_buffer(int *param_1,uint32_t *param_2,uint param_3);
void store_byte_from_helper(void);

#endif /* K10D_USB_XFER_BUF_H */
