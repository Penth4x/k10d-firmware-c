#ifndef K10D_USB_BUF_UTIL_H
#define K10D_USB_BUF_UTIL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int usb_buf_div_pow2(uint packed_value, int field_id, int include_carry);
byte usb_buf_log2_pow2(int search_value);
uint usb_buf_copy_words32(void *param_1,void *param_2,uint param_3,uint param_4);
uint usb_buf_copy_words16(uint16_t *param_1,uint16_t *param_2,uint param_3,uint param_4);
uint usb_buf_copy_bytes(void *param_1,void *param_2,uint param_3,uint param_4);
uint usb_buf_copy_bytes_raw(uint8_t *param_1,uint8_t *param_2,uint param_3,uint param_4);
void usb_buf_zero(uint32_t *param_1, uint param_2, uint32_t param_x2);
uint usb_buf_to_bcd8(uint param_1);
uint usb_buf_read_be(int param_1,uint param_2);
uint usb_buf_read_le(void *param_1,uint param_2);
uint32_t usb_buf_write_be(int param_1,uint param_2,uint param_3);
uint32_t usb_buf_write_le(int param_1,uint param_2,uint param_3);
void usb_buf_read_fifo32(uint32_t *param_1,uint32_t *param_2,uint param_3);
void usb_buf_write_fifo32(uint32_t *param_1,uint32_t *param_2,uint param_3);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
int extract_bitfield_with_offset(uint packed_value, int field_id, int include_carry);
byte find_index_in_table(int search_value);
uint copy_bytes_with_alignment(void *param_1,void *param_2,uint param_3,uint param_4);
uint copy_words_with_tail(uint16_t *param_1,uint16_t *param_2,uint param_3,uint param_4);
uint copy_bytes_aligned(void *param_1,void *param_2,uint param_3,uint param_4);
void zero_memory_region(uint32_t *param_1, uint param_2, uint32_t param_x2);
uint read_big_endian_bytes(int param_1,uint param_2);
uint read_little_endian_word_104acb5e(void *param_1,uint param_2);
uint32_t write_little_endian_bytes(int param_1,uint param_2,uint param_3);
void copy_aligned_word_block(uint32_t *param_1,uint32_t *param_2,uint param_3);
void copy_bytes_aligned_tail(uint32_t *param_1,uint32_t *param_2,uint param_3);

#endif /* K10D_USB_BUF_UTIL_H */
