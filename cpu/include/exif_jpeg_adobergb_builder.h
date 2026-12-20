/* ---------------------------------------------------------------------------
 * exif_jpeg_adobergb_builder.h — ExifJpegAdobeRgbBuilder (cls_105b5b0c, 0x250 bytes: DCF 2.0 AdobeRGB EXIF IFD builder), 13 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_JPEG_ADOBERGB_BUILDER_H
#define EXIF_JPEG_ADOBERGB_BUILDER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifJpegAdobeRgbBuilder {
  uint32_t total_size;          /* +0x00: base cls_105b68b0 total EXIF payload bytes */
  uint32_t tiff_hdr_size;       /* +0x04: TIFF header offset (8) */
  uint32_t vtable;              /* +0x08: 0x105b5b0c */
  uint32_t ifd0_tbl[14];        /* +0x0c: cls_105b6a00 IFD0 table (0x38 B; [10]=off@+0x34, [11]=next@+0x38) */
  uint32_t exif_ifd_tbl[14];    /* +0x44: cls_105b6a00 ExifIFD table (0x38 B; [10]=off@+0x6c) */
  uint32_t interop_ifd_tbl[14]; /* +0x7c: cls_105b6a00 InteropIFD table (0x38 B; [10]=off@+0xa4) */
  uint32_t ifd1_tbl[14];        /* +0xb4: cls_105b6a00 IFD1 thumbnail table (0x38 B; [10]=off@+0xdc) */
  uint32_t mn_hdr_base;         /* +0xec: cls_105b6aa0 MakerNote wrapper (0x10 B) */
  uint32_t mn_ifd_ptr;          /* +0xf0: pointer to makernote_ifd_tbl */
  uint32_t mn_hdr_tail[2];      /* +0xf4: MakerNote wrapper tail */
  uint32_t makernote_tbl[14];   /* +0xfc: cls_105b6a00 Pentax MakerNote IFD table (0x38 B) */
  void *exif_ifd_tag;           /* +0x134: IFD0 0x8769 ExifIFD pointer tag */
  void *interop_ifd_tag;        /* +0x138: ExifIFD 0xA005 InteropIFD pointer tag */
  void *makernote_tag;          /* +0x13c: ExifIFD 0x927C MakerNote tag */
  void *printim_block;          /* +0x140: PrintIM 0300 ROM block provider */
  uint32_t ifd0_filler_base;    /* +0x144: cls_105d6ce0 IFD0 tag filler (0x64 B) */
  uint32_t ifd0_filler_vtbl;    /* +0x148: cls_105d6ce0 vtable */
  uint8_t ifd0_filler_body[0x58]; /* +0x14c..+0x1a3 */
  void *ifd0_printim_slot;      /* +0x1a4: PrintIM block slot inside ifd0_filler */
  uint32_t exif_filler_base;    /* +0x1a8: cls_105d6c88 ExifIFD tag filler (0x34 B) */
  uint32_t exif_filler_vtbl;    /* +0x1ac: cls_105d6c88 vtable */
  uint8_t exif_filler_body[0x2c]; /* +0x1b0..+0x1db */
  uint32_t mn_filler[28];       /* +0x1dc: cls_105b6554 MakerNote tag filler (0x70 B) */
  uint32_t max_app1_size;       /* +0x24c: max APP1 bytes (45000) */
} ExifJpegAdobeRgbBuilder;

_Static_assert(sizeof(ExifJpegAdobeRgbBuilder) == 0x250, "ExifJpegAdobeRgbBuilder size");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, vtable) == 0x08, "vtable offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, ifd0_tbl) == 0x0c, "ifd0_tbl offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, exif_ifd_tbl) == 0x44, "exif_ifd_tbl offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, interop_ifd_tbl) == 0x7c, "interop_ifd_tbl offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, ifd1_tbl) == 0xb4, "ifd1_tbl offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, mn_hdr_base) == 0xec, "mn_hdr_base offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, mn_ifd_ptr) == 0xf0, "mn_ifd_ptr offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, makernote_tbl) == 0xfc, "makernote_tbl offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, exif_ifd_tag) == 0x134, "exif_ifd_tag offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, printim_block) == 0x140, "printim_block offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, ifd0_filler_base) == 0x144, "ifd0_filler_base offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, ifd0_printim_slot) == 0x1a4, "ifd0_printim_slot offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, exif_filler_base) == 0x1a8, "exif_filler_base offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, mn_filler) == 0x1dc, "mn_filler offset");
_Static_assert(offsetof(ExifJpegAdobeRgbBuilder, max_app1_size) == 0x24c, "max_app1_size offset");

ExifJpegAdobeRgbBuilder *exif_jpeg_adobergb_builder_new(ExifJpegAdobeRgbBuilder *self);
void exif_jpeg_adobergb_builder_delete(ExifJpegAdobeRgbBuilder *self, uint flags);
void exif_jpeg_adobergb_builder_init_schema(ExifJpegAdobeRgbBuilder *self);
uint32_t exif_jpeg_adobergb_builder_is_ready(void);
void exif_jpeg_adobergb_builder_reset_ifds(ExifJpegAdobeRgbBuilder *self);
void exif_jpeg_adobergb_builder_emit_exif(ExifJpegAdobeRgbBuilder *self, int *stream, void *img_desc);
void exif_jpeg_adobergb_builder_build_ifd0(ExifJpegAdobeRgbBuilder *self);
void exif_jpeg_adobergb_builder_build_exif_ifd(ExifJpegAdobeRgbBuilder *self);
void exif_jpeg_adobergb_builder_build_interop_ifd(ExifJpegAdobeRgbBuilder *self);
void exif_jpeg_adobergb_builder_build_ifd1(ExifJpegAdobeRgbBuilder *self);
void exif_jpeg_adobergb_builder_build_makernote_ifd(ExifJpegAdobeRgbBuilder *self);
void exif_jpeg_adobergb_builder_layout_offsets(ExifJpegAdobeRgbBuilder *self);
void exif_jpeg_adobergb_builder_set_image_offsets(ExifJpegAdobeRgbBuilder *self, void *img_desc);

#endif /* EXIF_JPEG_ADOBERGB_BUILDER_H */
