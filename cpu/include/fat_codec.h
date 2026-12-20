/* ---------------------------------------------------------------------------
 * fat_codec.h — FatCodec (singleton 0x80048834: FAT date/time + fs-type label tables), 5 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_CODEC_H
#define FAT_CODEC_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t fat_codec_get_instance(void);
uint32_t fat_codec_fs_type_label(uint32_t param_1,int param_2);
void fat_codec_decode_datetime(uint32_t param_1,uint param_2,uint param_3,void *param_4);
void fat_codec_new(int ptr);
void fat_codec_delete(int param_1,uint param_2);

#endif /* FAT_CODEC_H */
