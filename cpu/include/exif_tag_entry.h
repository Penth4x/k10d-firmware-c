#ifndef K10D_EXIF_TAG_ENTRY_H
#define K10D_EXIF_TAG_ENTRY_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint16_t * exif_tag_entry_new(uint16_t *param_1,uint16_t param_2,uint16_t param_3,uint32_t param_4, uint32_t param_5);
void exif_tag_entry_delete(void *param_1,uint param_2);
void exif_tag_entry_set_u8(int param_1,int param_2,uint8_t param_3);
void exif_tag_entry_set_u16(int param_1,int param_2,uint16_t param_3);
void exif_tag_entry_set_u32(int param_1,int param_2,uint32_t param_3);
void exif_tag_entry_set_bytes(int param_1,void *param_2,uint32_t param_3);
uint8_t exif_tag_entry_get_u8(int param_1,int param_2);
uint16_t exif_tag_entry_get_u16(int param_1,int param_2);
uint32_t exif_tag_entry_get_u32(void *param_1,int param_2);
int exif_tag_entry_get_data_ptr(int param_1);
int exif_tag_entry_get_byte_size(int param_1);
void exif_tag_entry_clear_data(int param_1);
uint32_t exif_tag_entry_read(int param_1,int *param_2,int param_3);
uint32_t exif_tag_entry_write(int param_1,int *param_2,int param_3);
uint32_t exif_tag_entry_pool_alloc(void *param_1);
void exif_tag_entry_pool_free(void *param_1);
void exif_tag_entry_pool_alloc_v(void *param_1);
void exif_tag_entry_pool_free_v(void *param_1);
uint32_t exif_tag_entry_read_payload(int param_1,int *param_2,uint32_t param_3,uint32_t param_4);
uint32_t exif_tag_entry_write_payload(int param_1,int *param_2,uint32_t param_3,uint32_t param_4);
bool exif_tag_entry_is_external(void *param_1);
void exif_tag_entry_alloc_ext_buf(void *param_1,void *param_2);
void exif_tag_entry_init_statics(void);

#endif /* K10D_EXIF_TAG_ENTRY_H */
