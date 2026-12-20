/* ---------------------------------------------------------------------------
 * exif_image_reader_base.h — ExifImageReaderBase (vtable 0x105b56ec @+0x10, 0x14 bytes: abstract base of JpegExifReader & RawTiffReader), 12 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_IMAGE_READER_BASE_H
#define EXIF_IMAGE_READER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"

cls_105b56ec * exif_image_reader_base_new(cls_105b56ec *param_1);
void exif_image_reader_base_delete(int param_1,uint param_2);
uint32_t exif_image_reader_base_stub_true_a(void);
uint32_t exif_image_reader_base_stub_true_b(void);
uint32_t exif_image_reader_base_stub_noop_a(uint32_t param_1);
uint32_t exif_image_reader_base_stub_false_a(void);
uint32_t exif_image_reader_base_stub_false_b(void);
uint32_t exif_image_reader_base_stub_noop_b(uint32_t param_1);
uint32_t exif_image_reader_base_read_direct(int param_1,int param_2);
bool exif_image_reader_base_read_chunked(int *param_1,int param_2);
uint32_t exif_image_reader_base_write_chunk(int *param_1,uint32_t param_2);
uint32_t exif_image_reader_base_is_ready(int param_1);

#endif /* EXIF_IMAGE_READER_BASE_H */
