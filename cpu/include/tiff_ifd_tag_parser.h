/* ---------------------------------------------------------------------------
 * tiff_ifd_tag_parser.h — TiffIfdTagParser (vtable 0x105b5668 @+0x04, 0x1c bytes: TIFF/RAW IFD0/IFD1/SubIFD/ExifIFD tag parser), 10 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#ifndef TIFF_IFD_TAG_PARSER_H
#define TIFF_IFD_TAG_PARSER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_photo_info.h"
#include "ae_settings_calc_driver.h"
#include <stddef.h>
#include <stdint.h>

typedef struct TiffIfdTagParser {
  ExifImageRecord *record;     /* +0x00: base cls_105b9734 target record */
  uint32_t         vtable;     /* +0x04: 0x105b5668 */
  ExifPhotoInfo   *photo_info; /* +0x08: &record->photo_info (+0xf4) */
  ExifSubImage    *sub2;       /* +0x0c: &record->sub_images[2] */
  ExifSubImage    *sub0;       /* +0x10: &record->sub_images[0] */
  ExifSubImage    *sub3;       /* +0x14: &record->sub_images[3] */
  ExifTagValueDecoder tag_helper; /* +0x18..+0x1b: tag value decoder helper */
} TiffIfdTagParser;

_Static_assert(offsetof(TiffIfdTagParser, record) == 0x00, "TiffIfdTagParser.record");
_Static_assert(offsetof(TiffIfdTagParser, vtable) == 0x04, "TiffIfdTagParser.vtable");
_Static_assert(offsetof(TiffIfdTagParser, photo_info) == 0x08, "TiffIfdTagParser.photo_info");
_Static_assert(offsetof(TiffIfdTagParser, sub2) == 0x0c, "TiffIfdTagParser.sub2");
_Static_assert(offsetof(TiffIfdTagParser, sub0) == 0x10, "TiffIfdTagParser.sub0");
_Static_assert(offsetof(TiffIfdTagParser, sub3) == 0x14, "TiffIfdTagParser.sub3");
_Static_assert(offsetof(TiffIfdTagParser, tag_helper) == 0x18, "TiffIfdTagParser.tag_helper");
_Static_assert(sizeof(TiffIfdTagParser) == 0x1c, "TiffIfdTagParser size");

TiffIfdTagParser *tiff_ifd_tag_parser_new(TiffIfdTagParser *self);
void tiff_ifd_tag_parser_delete(TiffIfdTagParser *self, uint flags);
bool tiff_ifd_tag_parser_bind_record(TiffIfdTagParser *self);
uint32_t tiff_ifd_tag_parser_on_tag(TiffIfdTagParser *self, ushort *tag, int ifd_group, int ifd_idx);
bool tiff_ifd_tag_parser_is_sub_ifd_tag(TiffIfdTagParser *self, int tag_id);
uint32_t tiff_ifd_tag_parser_on_main_ifd_tag(TiffIfdTagParser *self, void *tag, int ifd_idx);
uint32_t tiff_ifd_tag_parser_on_ifd0_tag(TiffIfdTagParser *self, ushort *tag);
uint32_t tiff_ifd_tag_parser_on_ifd1_tag(TiffIfdTagParser *self, short *tag);
uint32_t tiff_ifd_tag_parser_on_ifd2_tag(TiffIfdTagParser *self, short *tag);
uint32_t tiff_ifd_tag_parser_on_exif_ifd_tag(TiffIfdTagParser *self, ushort *tag, int ifd_idx);

#endif /* TIFF_IFD_TAG_PARSER_H */
