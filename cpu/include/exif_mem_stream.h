#ifndef K10D_EXIF_MEM_STREAM_H
#define K10D_EXIF_MEM_STREAM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b99ec * exif_mem_stream_new(cls_105b68e8 *param_1);
void exif_mem_stream_delete(cls_105b68e8 *param_1,uint param_2);
uint32_t exif_mem_stream_write_bytes(int param_1,int param_2,int param_3,int param_4);
uint32_t exif_mem_stream_write_u16(int param_1,int param_2,int param_3,int param_4);
uint32_t exif_mem_stream_write_u32(int param_1,int param_2,int param_3,int param_4);
void exif_mem_stream_set_big_endian(int param_1,uint8_t param_2);
uint8_t exif_mem_stream_is_big_endian(int param_1);
uint8_t exif_mem_stream_get_error_flag(int param_1);
void exif_mem_stream_set_base_offset(int param_1,uint32_t param_2);
uint32_t exif_mem_stream_get_base_offset(int param_1);

#endif /* K10D_EXIF_MEM_STREAM_H */
