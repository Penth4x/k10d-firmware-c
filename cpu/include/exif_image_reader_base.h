/* ---------------------------------------------------------------------------
 * exif_image_reader_base.h — ExifImageReaderBase (vtable 0x105b56ec @+0x10, 0x14 bytes: abstract base of JpegExifReader & RawTiffReader), 12 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_IMAGE_READER_BASE_H
#define EXIF_IMAGE_READER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_photo_info.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifImageReaderBase {
  void            *progress_cb; /* +0x00: optional progress callback object (slot 2) */
  ExifImageRecord *record;      /* +0x04: active ExifImageRecord being decoded */
  void            *file_io;     /* +0x08: virtual file stream (slot 6 seek, slot 4 read) */
  uint32_t         chunk_size;  /* +0x0c: max read chunk size (0x100000 = 1 MB) */
  uint32_t         vtable;      /* +0x10: 0x105b56ec (overridden by derived readers) */
} ExifImageReaderBase;

_Static_assert(offsetof(ExifImageReaderBase, progress_cb) == 0x00, "ExifImageReaderBase.progress_cb");
_Static_assert(offsetof(ExifImageReaderBase, record) == 0x04, "ExifImageReaderBase.record");
_Static_assert(offsetof(ExifImageReaderBase, file_io) == 0x08, "ExifImageReaderBase.file_io");
_Static_assert(offsetof(ExifImageReaderBase, chunk_size) == 0x0c, "ExifImageReaderBase.chunk_size");
_Static_assert(offsetof(ExifImageReaderBase, vtable) == 0x10, "ExifImageReaderBase.vtable");
_Static_assert(sizeof(ExifImageReaderBase) == 0x14, "ExifImageReaderBase size");

ExifImageReaderBase *exif_image_reader_base_new(ExifImageReaderBase *self);
void exif_image_reader_base_delete(ExifImageReaderBase *self, uint flags);
uint32_t exif_image_reader_base_stub_true_a(void);
uint32_t exif_image_reader_base_stub_true_b(void);
uint32_t exif_image_reader_base_stub_noop_a(uint32_t param_1);
uint32_t exif_image_reader_base_stub_false_a(void);
uint32_t exif_image_reader_base_stub_false_b(void);
uint32_t exif_image_reader_base_stub_noop_b(uint32_t param_1);
uint32_t exif_image_reader_base_read_direct(ExifImageReaderBase *self, int subimage_idx);
bool exif_image_reader_base_read_chunked(ExifImageReaderBase *self, int subimage_idx);
uint32_t exif_image_reader_base_write_chunk(ExifImageReaderBase *self, uint32_t chunk_len);
uint32_t exif_image_reader_base_is_ready(ExifImageReaderBase *self);

#endif /* EXIF_IMAGE_READER_BASE_H */
