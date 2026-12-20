/* ---------------------------------------------------------------------------
 * pef_raw_exif_builder.h — PefRawExifBuilder (cls_105b5c34, 0x240 bytes: Pentax PEF/RAW TIFF+EXIF IFD builder), 13 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PEF_RAW_EXIF_BUILDER_H
#define PEF_RAW_EXIF_BUILDER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct PefRawExifBuilder {
  uint32_t total_size;          /* +0x00: base cls_105b68b0 total TIFF+IFD bytes */
  uint32_t tiff_hdr_size;       /* +0x04: TIFF header offset (8) */
  uint32_t vtable;              /* +0x08: 0x105b5c34 */
  uint32_t ifd0_tbl[14];        /* +0x0c: IFD0 RAW image table (0x38 B; [10]=off@+0x34, [11]=next@+0x38) */
  uint32_t exif_ifd_tbl[14];    /* +0x44: ExifIFD table (0x38 B; [10]=off@+0x6c) */
  uint32_t ifd1_tbl[14];        /* +0x7c: IFD1 preview JPEG table (0x38 B; [10]=off@+0xa4, [11]=next@+0xa8) */
  uint32_t ifd2_tbl[14];        /* +0xb4: IFD2 thumbnail table (0x38 B; [10]=off@+0xdc) */
  uint32_t mn_hdr_base;         /* +0xec: cls_105b6aa0 MakerNote wrapper (0x10 B) */
  uint32_t mn_ifd_ptr;          /* +0xf0: pointer to makernote_tbl */
  uint32_t mn_hdr_tail[2];      /* +0xf4 */
  uint32_t makernote_tbl[14];   /* +0xfc: Pentax MakerNote IFD table (0x38 B) */
  void *exif_ifd_tag;           /* +0x134: IFD0 0x8769 ExifIFD pointer tag */
  void *makernote_tag;          /* +0x138: ExifIFD 0x927C MakerNote tag */
  uint32_t ifd0_filler_base;    /* +0x13c: PefIfd0TagFiller (0x64 B) */
  uint32_t ifd0_filler_vtbl;    /* +0x140: PefIfd0TagFiller vtable */
  uint8_t ifd0_filler_body[0x5c];/* +0x144..+0x19f */
  uint32_t exif_filler_base;    /* +0x1a0: PefExifIfdTagFiller (0x30 B) */
  uint32_t exif_filler_vtbl;    /* +0x1a4: PefExifIfdTagFiller vtable */
  uint8_t exif_filler_body[0x28];/* +0x1a8..+0x1cf */
  uint32_t mn_filler[28];       /* +0x1d0: cls_105b6554 MakerNote tag filler (0x70 B) */
} PefRawExifBuilder;

_Static_assert(sizeof(PefRawExifBuilder) == 0x240, "PefRawExifBuilder size");
_Static_assert(offsetof(PefRawExifBuilder, vtable) == 0x08, "vtable offset");
_Static_assert(offsetof(PefRawExifBuilder, ifd0_tbl) == 0x0c, "ifd0_tbl offset");
_Static_assert(offsetof(PefRawExifBuilder, exif_ifd_tbl) == 0x44, "exif_ifd_tbl offset");
_Static_assert(offsetof(PefRawExifBuilder, ifd1_tbl) == 0x7c, "ifd1_tbl offset");
_Static_assert(offsetof(PefRawExifBuilder, ifd2_tbl) == 0xb4, "ifd2_tbl offset");
_Static_assert(offsetof(PefRawExifBuilder, mn_hdr_base) == 0xec, "mn_hdr_base offset");
_Static_assert(offsetof(PefRawExifBuilder, makernote_tbl) == 0xfc, "makernote_tbl offset");
_Static_assert(offsetof(PefRawExifBuilder, ifd0_filler_base) == 0x13c, "ifd0_filler_base offset");
_Static_assert(offsetof(PefRawExifBuilder, exif_filler_base) == 0x1a0, "exif_filler_base offset");
_Static_assert(offsetof(PefRawExifBuilder, mn_filler) == 0x1d0, "mn_filler offset");

PefRawExifBuilder *pef_raw_exif_builder_new(PefRawExifBuilder *self);
void pef_raw_exif_builder_delete(PefRawExifBuilder *self, uint flags);
void pef_raw_exif_builder_init_schema(PefRawExifBuilder *self);
uint32_t pef_raw_exif_builder_is_ready(void);
void pef_raw_exif_builder_reset_ifds(PefRawExifBuilder *self);
void pef_raw_exif_builder_emit_tiff(PefRawExifBuilder *self, int *stream, void *img_desc);
void pef_raw_exif_builder_build_ifd0(PefRawExifBuilder *self);
void pef_raw_exif_builder_build_exif_ifd(PefRawExifBuilder *self);
void pef_raw_exif_builder_build_ifd1(PefRawExifBuilder *self);
void pef_raw_exif_builder_build_ifd2(PefRawExifBuilder *self);
void pef_raw_exif_builder_build_makernote_ifd(PefRawExifBuilder *self);
void pef_raw_exif_builder_layout_offsets(PefRawExifBuilder *self);
void pef_raw_exif_builder_set_image_offsets(PefRawExifBuilder *self, void *img_desc);

#endif /* PEF_RAW_EXIF_BUILDER_H */
