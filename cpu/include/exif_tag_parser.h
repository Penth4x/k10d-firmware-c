/* ---------------------------------------------------------------------------
 * exif_tag_parser.h — ExifTagParser (vtable 0x105b55fc @+0x04, 0x18 bytes: EXIF IFD0/IFD1/ExifIFD/InteropIFD tag parser), 11 functions (Unit 202)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_TAG_PARSER_H
#define EXIF_TAG_PARSER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_photo_info.h"
#include "ae_settings_calc_driver.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifTagParser {
  ExifImageRecord *record;     /* +0x00: base cls_105b9734 target record */
  uint32_t         vtable;     /* +0x04: 0x105b55fc */
  ExifPhotoInfo   *photo_info; /* +0x08: &record->photo_info (+0xf4) */
  ExifSubImage    *sub2;       /* +0x0c: &record->sub_images[2] */
  ExifSubImage    *sub0;       /* +0x10: &record->sub_images[0] */
  ExifTagValueDecoder tag_helper; /* +0x14..+0x17: tag value decoder helper */
} ExifTagParser;

_Static_assert(offsetof(ExifTagParser, record) == 0x00, "ExifTagParser.record");
_Static_assert(offsetof(ExifTagParser, vtable) == 0x04, "ExifTagParser.vtable");
_Static_assert(offsetof(ExifTagParser, photo_info) == 0x08, "ExifTagParser.photo_info");
_Static_assert(offsetof(ExifTagParser, sub2) == 0x0c, "ExifTagParser.sub2");
_Static_assert(offsetof(ExifTagParser, sub0) == 0x10, "ExifTagParser.sub0");
_Static_assert(offsetof(ExifTagParser, tag_helper) == 0x14, "ExifTagParser.tag_helper");
_Static_assert(sizeof(ExifTagParser) == 0x18, "ExifTagParser size");

ExifTagParser *exif_tag_parser_new(ExifTagParser *self);
void exif_tag_parser_delete(ExifTagParser *self, uint flags);
bool exif_tag_parser_bind_record(ExifTagParser *self);
uint32_t exif_tag_parser_on_tag(ExifTagParser *self, uint32_t tag, int ifd_group, uint32_t ifd_idx);
uint32_t exif_tag_parser_is_sub_ifd_tag(ExifTagParser *self, int tag_id);
uint32_t exif_tag_parser_on_ifd0_ifd1_tag(ExifTagParser *self, uint32_t tag, int ifd_idx);
uint32_t exif_tag_parser_on_ifd0_tag(ExifTagParser *self, short *tag);
uint32_t exif_tag_parser_on_ifd1_tag(ExifTagParser *self, short *tag);
uint32_t exif_tag_parser_on_exif_ifd_tag(ExifTagParser *self, ushort *tag, int ifd_idx);
uint32_t exif_tag_parser_on_interop_tag(ExifTagParser *self, short *tag, int ifd_idx);
void exif_tag_parser_parse_interop_index(ExifTagParser *self, uint32_t tag);

#endif /* EXIF_TAG_PARSER_H */
