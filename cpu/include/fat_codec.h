/* ---------------------------------------------------------------------------
 * fat_codec.h — FatCodec (singleton 0x80048834: FAT date/time + fs-type label tables), 5 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_CODEC_H
#define FAT_CODEC_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

/* Stateless singleton (1-byte placeholder struct; constructed at 0x80048834). */
typedef struct FatCodec {
  uint8_t _unused;
} FatCodec;

_Static_assert(sizeof(FatCodec) == 1, "FatCodec size");

uint32_t fat_codec_get_instance(void);
uint32_t fat_codec_fs_type_label(FatCodec *self,int fat_bits);
void fat_codec_decode_datetime(FatCodec *self,uint fat_date,uint fat_time,void *out);
void fat_codec_new(FatCodec *self);
void fat_codec_delete(FatCodec *self, uint flags);

#endif /* FAT_CODEC_H */
