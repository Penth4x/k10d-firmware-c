/* ---------------------------------------------------------------------------
 * jpeg_exif_reader.h — JpegExifReader (vtable 0x105b5628 @+0x10, 0x54 bytes: derives ExifImageReaderBase; reads JPEG APP1 Exif\0\0 & sub-images), 17 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#ifndef JPEG_EXIF_READER_H
#define JPEG_EXIF_READER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_image_reader_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct JpegExifReader {
  ExifImageReaderBase base;                 /* +0x00..+0x13: vtable @+0x10 = 0x105b5628 */
  void               *tag_parser;           /* +0x14: ExifTagParser * */
  void               *makernote_codec_full; /* +0x18: MakerNote codec (active_subimage == -1) */
  void               *makernote_codec_hdr;  /* +0x1c: MakerNote codec (active_subimage != -1) */
  void               *makernote_visitor;    /* +0x20: ExifMakernoteVisitor * */
  cls_105d677c        tiff_io;              /* +0x24..+0x4b: TIFF stream adapter (0x28 B) */
  uint32_t            ifd_walker;           /* +0x4c..+0x4f: embedded IFD walker wrapper */
  int                 active_subimage;      /* +0x50: requested subimage index (-1/-2=hdr, 0..2) */
} JpegExifReader;

_Static_assert(offsetof(JpegExifReader, base) == 0x00, "JpegExifReader.base");
_Static_assert(offsetof(JpegExifReader, tag_parser) == 0x14, "JpegExifReader.tag_parser");
_Static_assert(offsetof(JpegExifReader, makernote_codec_full) == 0x18, "JpegExifReader.makernote_codec_full");
_Static_assert(offsetof(JpegExifReader, makernote_codec_hdr) == 0x1c, "JpegExifReader.makernote_codec_hdr");
_Static_assert(offsetof(JpegExifReader, makernote_visitor) == 0x20, "JpegExifReader.makernote_visitor");
_Static_assert(offsetof(JpegExifReader, tiff_io) == 0x24, "JpegExifReader.tiff_io");
_Static_assert(offsetof(JpegExifReader, ifd_walker) == 0x4c, "JpegExifReader.ifd_walker");
_Static_assert(offsetof(JpegExifReader, active_subimage) == 0x50, "JpegExifReader.active_subimage");
_Static_assert(sizeof(JpegExifReader) == 0x54, "JpegExifReader size");

JpegExifReader *jpeg_exif_reader_new(JpegExifReader *self);
void jpeg_exif_reader_delete(JpegExifReader *self, uint flags);
uint32_t jpeg_exif_reader_reset_state(JpegExifReader *self);
uint32_t jpeg_exif_reader_stub_true(void);
uint32_t jpeg_exif_reader_stub_noop(uint32_t param_1);
uint jpeg_exif_reader_read_image(JpegExifReader *self, ExifImageRecord *record);
int jpeg_exif_reader_parse_header(JpegExifReader *self, ExifImageRecord *record);
void jpeg_exif_reader_read_stream(JpegExifReader *self, int parse_ctx);
uint32_t jpeg_exif_reader_validate_subimages(JpegExifReader *self);
uint8_t jpeg_exif_reader_check_subimage0(JpegExifReader *self);
uint8_t jpeg_exif_reader_check_subimage1(JpegExifReader *self);
uint8_t jpeg_exif_reader_check_subimage2(JpegExifReader *self);
uint32_t jpeg_exif_reader_parse_app1(JpegExifReader *self, int parse_ctx);
int jpeg_exif_reader_walk_ifds(JpegExifReader *self, int parse_ctx);
uint32_t jpeg_exif_reader_parse_makernote(JpegExifReader *self, int parse_ctx, uint32_t ifd_root);
uint32_t jpeg_exif_reader_match_exif_header(JpegExifReader *self);
uint32_t jpeg_exif_reader_parse_tiff_header(JpegExifReader *self);

#endif /* JPEG_EXIF_READER_H */
