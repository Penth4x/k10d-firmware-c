#ifndef K10D_EXIF_MEM_STREAM_H
#define K10D_EXIF_MEM_STREAM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifMemStream {
    uint32_t vtable;       /* +0x00 (0x105b68e8, derives cls_105b99ec) */
    uint8_t *buf;          /* +0x04 */
    uint32_t capacity;     /* +0x08 */
    uint8_t is_big_endian; /* +0x0c (init 1) */
    uint8_t error_flag;    /* +0x0d (init 0) */
    uint8_t pad_0e[2];     /* +0x0e */
    uint32_t base_offset;  /* +0x10 */
} ExifMemStream;

_Static_assert(sizeof(ExifMemStream) == 0x14, "ExifMemStream size");
_Static_assert(offsetof(ExifMemStream, buf) == 0x04, "ExifMemStream.buf");
_Static_assert(offsetof(ExifMemStream, capacity) == 0x08, "ExifMemStream.capacity");
_Static_assert(offsetof(ExifMemStream, is_big_endian) == 0x0c, "ExifMemStream.is_big_endian");
_Static_assert(offsetof(ExifMemStream, error_flag) == 0x0d, "ExifMemStream.error_flag");
_Static_assert(offsetof(ExifMemStream, base_offset) == 0x10, "ExifMemStream.base_offset");

ExifMemStream *exif_mem_stream_new(ExifMemStream *self);
void exif_mem_stream_delete(ExifMemStream *self, uint param_2);
uint32_t exif_mem_stream_write_bytes(ExifMemStream *self, int param_2, int param_3, int param_4);
uint32_t exif_mem_stream_write_u16(ExifMemStream *self, int param_2, int param_3, int param_4);
uint32_t exif_mem_stream_write_u32(ExifMemStream *self, int param_2, int param_3, int param_4);
void exif_mem_stream_set_big_endian(ExifMemStream *self, uint8_t param_2);
uint8_t exif_mem_stream_is_big_endian(ExifMemStream *self);
uint8_t exif_mem_stream_get_error_flag(ExifMemStream *self);
void exif_mem_stream_set_base_offset(ExifMemStream *self, uint32_t param_2);
uint32_t exif_mem_stream_get_base_offset(ExifMemStream *self);

#endif /* K10D_EXIF_MEM_STREAM_H */
