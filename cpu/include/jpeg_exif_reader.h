/* ---------------------------------------------------------------------------
 * jpeg_exif_reader.h — JpegExifReader (vtable 0x105b5628 @+0x10, 0x54 bytes: derives ExifImageReaderBase; reads JPEG APP1 Exif\0\0 & sub-images), 17 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#ifndef JPEG_EXIF_READER_H
#define JPEG_EXIF_READER_H

#include "frv_intrinsics.h"
#include "structs.h"

cls_105b56ec * jpeg_exif_reader_new(cls_105b5628 *param_1);
void jpeg_exif_reader_delete(cls_105b5628 *param_1,uint param_2);
uint32_t jpeg_exif_reader_reset_state(int param_1);
uint32_t jpeg_exif_reader_stub_true(void);
uint32_t jpeg_exif_reader_stub_noop(uint32_t param_1);
uint jpeg_exif_reader_read_image(cls_105b5628 *param_1,int param_2);
int jpeg_exif_reader_parse_header(cls_105b5628 *param_1,uint32_t param_2);
void jpeg_exif_reader_read_stream(cls_105b5628 *param_1,int param_2);
uint32_t jpeg_exif_reader_validate_subimages(uint32_t param_1);
uint8_t jpeg_exif_reader_check_subimage0(int param_1);
uint8_t jpeg_exif_reader_check_subimage1(int param_1);
uint8_t jpeg_exif_reader_check_subimage2(int param_1);
uint32_t jpeg_exif_reader_parse_app1(int param_1,int param_2);
int jpeg_exif_reader_walk_ifds(int param_1,int param_2);
uint32_t jpeg_exif_reader_parse_makernote(int param_1,int param_2,uint32_t param_3);
uint32_t jpeg_exif_reader_match_exif_header(int param_1);
uint32_t jpeg_exif_reader_parse_tiff_header(int param_1);

#endif /* JPEG_EXIF_READER_H */
