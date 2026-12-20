/* ---------------------------------------------------------------------------
 * exif_datetime_codec.h — ExifDatetimeCodec (singleton parsing & formatting EXIF "YYYY:MM:DD HH:MM:SS" timestamps), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_DATETIME_CODEC_H
#define EXIF_DATETIME_CODEC_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t exif_datetime_codec_get_instance(void);
void exif_datetime_codec_parse(uint32_t param_1,byte *param_2,uint16_t *param_3);
void exif_datetime_codec_format(uint32_t param_1,void *param_2,char *param_3);
void exif_datetime_codec_new(int param_1);
void exif_datetime_codec_delete(int param_1,uint param_2);

#endif /* EXIF_DATETIME_CODEC_H */
