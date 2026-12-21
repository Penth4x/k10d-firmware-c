#ifndef K10D_USB_XFER_BUF_H
#define K10D_USB_XFER_BUF_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t * usb_xfer_buf_new(uint32_t *param_1);
void usb_xfer_buf_delete(uint32_t *param_1,uint param_2);
void usb_xfer_buf_init_empty(uint32_t *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4);
void usb_xfer_buf_init_full(uint32_t *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4);
void usb_xfer_buf_reset(uint32_t *param_1,int param_2);
uint usb_xfer_buf_advance_write(int *param_1,uint param_2);
uint usb_xfer_buf_advance_read(int *param_1,uint param_2);
int usb_xfer_buf_write_words(int *param_1,uint32_t *param_2,uint32_t param_3);
int usb_xfer_buf_copy_from_buf(int *param_1,int *param_2,uint32_t param_3);
int usb_xfer_buf_write_bytes(int *param_1,uint8_t *param_2,uint32_t param_3);
uint usb_xfer_buf_write_from_fifo(int *param_1,uint32_t *param_2,uint param_3);
int usb_xfer_buf_read_words(int *param_1,void *param_2,uint32_t param_3);
int usb_xfer_buf_copy_to_buf(int *param_1,int *param_2,uint32_t param_3);
uint32_t usb_xfer_buf_read_bytes(int *param_1,uint8_t *param_2,uint32_t param_3);
uint usb_xfer_buf_read_to_fifo(int *param_1,uint32_t *param_2,uint param_3);
void usb_xfer_buf_init_shift(void);

#endif /* K10D_USB_XFER_BUF_H */
