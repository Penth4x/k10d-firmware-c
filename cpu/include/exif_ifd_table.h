#ifndef K10D_EXIF_IFD_TABLE_H
#define K10D_EXIF_IFD_TABLE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int exif_ifd_table_new(uint32_t *param_1,uint32_t param_2);
void exif_ifd_table_delete(uint32_t *param_1,uint param_2);
void exif_ifd_table_add_entry(int param_1,uint32_t param_2);
uint32_t exif_ifd_table_first(int param_1);
uint32_t exif_ifd_table_next(int param_1);
ushort * exif_ifd_table_find_tag(int param_1,uint param_2);
int exif_ifd_table_get_tag_entry_offset(int param_1,uint param_2);
void exif_ifd_table_destroy_entries(int param_1);
int exif_ifd_table_get_total_size(void *param_1);
bool exif_ifd_table_write(int param_1,int *param_2,int param_3);
void exif_ifd_table_layout_offsets(int param_1);
uint32_t exif_ifd_table_pool_alloc(void *param_1);
void exif_ifd_table_pool_free(void *param_1);
void exif_ifd_table_pool_alloc_v(void *param_1);
void exif_ifd_table_pool_free_v(void *param_1);
int exif_ifd_table_get_dir_bytes(int param_1);
int exif_ifd_table_get_ext_data_bytes(int param_1);
uint exif_ifd_table_ext_data_size(uint32_t param_1,uint param_2);

#endif /* K10D_EXIF_IFD_TABLE_H */
