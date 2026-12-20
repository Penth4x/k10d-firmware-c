/* ---------------------------------------------------------------------------
 * raw_tiff_reader.h — RawTiffReader (vtable 0x105b5694 @+0x10, 0x58 bytes: derives ExifImageReaderBase; reads PEF/DNG TIFF & 4 sub-images), 17 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#ifndef RAW_TIFF_READER_H
#define RAW_TIFF_READER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_image_reader_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct RawTiffReader {
  ExifImageReaderBase base;                    /* +0x00..+0x13: vtable @+0x10 = 0x105b5694 */
  cls_105d677c        tiff_io;                 /* +0x14..+0x3b: TIFF stream adapter (0x28 B) */
  uint32_t            ifd_walker;              /* +0x3c..+0x3f: embedded IFD walker wrapper */
  void               *tag_parser;              /* +0x40: TiffIfdTagParser * */
  void               *makernote_codec_hdr;     /* +0x44: MakerNote codec (active_subimage != -1) */
  void               *makernote_codec_full;    /* +0x48: MakerNote codec (active_subimage == -1) */
  void               *makernote_visitor;       /* +0x4c: ExifMakernoteVisitor * */
  void               *makernote_extra_visitor; /* +0x50: optional extra visitor if record->tail[0] */
  int                 active_subimage;         /* +0x54: requested subimage index (-1/-2=hdr, 0..3) */
} RawTiffReader;

_Static_assert(offsetof(RawTiffReader, base) == 0x00, "RawTiffReader.base");
_Static_assert(offsetof(RawTiffReader, tiff_io) == 0x14, "RawTiffReader.tiff_io");
_Static_assert(offsetof(RawTiffReader, ifd_walker) == 0x3c, "RawTiffReader.ifd_walker");
_Static_assert(offsetof(RawTiffReader, tag_parser) == 0x40, "RawTiffReader.tag_parser");
_Static_assert(offsetof(RawTiffReader, makernote_codec_hdr) == 0x44, "RawTiffReader.makernote_codec_hdr");
_Static_assert(offsetof(RawTiffReader, makernote_codec_full) == 0x48, "RawTiffReader.makernote_codec_full");
_Static_assert(offsetof(RawTiffReader, makernote_visitor) == 0x4c, "RawTiffReader.makernote_visitor");
_Static_assert(offsetof(RawTiffReader, makernote_extra_visitor) == 0x50, "RawTiffReader.makernote_extra_visitor");
_Static_assert(offsetof(RawTiffReader, active_subimage) == 0x54, "RawTiffReader.active_subimage");
_Static_assert(sizeof(RawTiffReader) == 0x58, "RawTiffReader size");

RawTiffReader *raw_tiff_reader_new(RawTiffReader *self);
void raw_tiff_reader_delete(RawTiffReader *self, uint flags);
uint32_t raw_tiff_reader_reset_state(RawTiffReader *self);
uint32_t raw_tiff_reader_stub_true(void);
uint32_t raw_tiff_reader_stub_noop(uint32_t param_1);
uint raw_tiff_reader_read_image(RawTiffReader *self, ExifImageRecord *record);
int raw_tiff_reader_parse_header(RawTiffReader *self, ExifImageRecord *record);
void raw_tiff_reader_read_stream(RawTiffReader *self, int parse_ctx);
uint32_t raw_tiff_reader_validate_subimages(RawTiffReader *self);
uint8_t raw_tiff_reader_check_subimage0(RawTiffReader *self);
uint8_t raw_tiff_reader_check_subimage1(RawTiffReader *self);
uint8_t raw_tiff_reader_check_subimage2(RawTiffReader *self);
uint8_t raw_tiff_reader_check_subimage3(RawTiffReader *self);
uint32_t raw_tiff_reader_parse_tiff(RawTiffReader *self, int parse_ctx);
int raw_tiff_reader_walk_ifds(RawTiffReader *self, int parse_ctx);
uint32_t raw_tiff_reader_parse_makernote(RawTiffReader *self, int parse_ctx, uint32_t ifd_root);
uint32_t raw_tiff_reader_parse_tiff_header(RawTiffReader *self);

#endif /* RAW_TIFF_READER_H */
