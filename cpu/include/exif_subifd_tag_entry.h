#ifndef K10D_EXIF_SUBIFD_TAG_ENTRY_H
#define K10D_EXIF_SUBIFD_TAG_ENTRY_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int exif_subifd_tag_entry_new(int param_1,uint32_t param_2,uint32_t param_3,int param_4,uint32_t param_5);
void exif_subifd_tag_entry_delete(void *param_1,uint param_2);
uint32_t exif_subifd_tag_entry_read(int param_1,int *param_2,int param_3);
void exif_subifd_tag_entry_set_subifd(void *param_1,void *param_2,uint32_t param_3,int param_4);
uint32_t exif_subifd_tag_entry_get_subifd(int param_1,uint param_2);
uint32_t exif_subifd_tag_entry_get_offset(void *param_1,uint param_2);

#endif /* K10D_EXIF_SUBIFD_TAG_ENTRY_H */
