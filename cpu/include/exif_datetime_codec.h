/* ---------------------------------------------------------------------------
 * exif_datetime_codec.h — ExifDatetimeCodec (0x01 bytes: singleton parsing & formatting EXIF "YYYY:MM:DD HH:MM:SS" timestamps), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_DATETIME_CODEC_H
#define EXIF_DATETIME_CODEC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifDatetimeCodec {
  uint8_t dummy; /* +0x00: empty C++ singleton class (1 byte) */
} ExifDatetimeCodec;

_Static_assert(sizeof(ExifDatetimeCodec) == 0x01, "ExifDatetimeCodec size");

ExifDatetimeCodec *exif_datetime_codec_get_instance(void);
void exif_datetime_codec_parse(ExifDatetimeCodec *self, byte *src_str, uint16_t *out_date);
void exif_datetime_codec_format(ExifDatetimeCodec *self, void *src_date, char *dst_buf);
void exif_datetime_codec_new(ExifDatetimeCodec *self);
void exif_datetime_codec_delete(ExifDatetimeCodec *self, uint flags);

#endif /* EXIF_DATETIME_CODEC_H */
