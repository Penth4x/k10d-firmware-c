/* ---------------------------------------------------------------------------
 * exif_jpeg_packer.h — ExifJpegPacker (cls_105b5bd0, 0x64 bytes: JPEG SOI+APP1 header & 2-segment output packer), 17 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_JPEG_PACKER_H
#define EXIF_JPEG_PACKER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifJpegSegment {
  uint32_t file_offset; /* +0x00: output stream offset */
  uint32_t data_ptr;    /* +0x04: source buffer address */
  uint32_t byte_len;    /* +0x08: segment byte length */
} ExifJpegSegment;

_Static_assert(sizeof(ExifJpegSegment) == 0x0c, "ExifJpegSegment size");

typedef struct ExifJpegPacker {
  uint32_t field_00;          /* +0x00: base cls_105b6358 */
  void *capture_desc;         /* +0x04: capture image descriptor */
  int reencode_desc;          /* +0x08: re-encode image descriptor */
  void *photo_info;           /* +0x0c: ExifPhotoInfo * */
  uint32_t field_10;          /* +0x10: photo_info[4] */
  uint32_t out_buf;           /* +0x14: caller output buffer */
  uint32_t out_cap;           /* +0x18: caller output capacity */
  uint32_t vtable;            /* +0x1c: 0x105b5bd0 */
  void *capture_builder;      /* +0x20: ExifJpegAdobeRgbBuilder/SrgbBuilder * */
  void *reencode_builder;     /* +0x24: re-encode EXIF builder */
  uint32_t stream_vtbl;       /* +0x28: embedded cls_105b68e8 memory stream (0x14 B) */
  uint32_t stream_buf;        /* +0x2c: out_buf + 0x0c */
  uint32_t stream_cap;        /* +0x30: out_cap - 0x0c */
  uint8_t stream_tail[8];     /* +0x34..+0x3b */
  uint16_t app1_len;          /* +0x3c: APP1 length (excludes 2-byte SOI) */
  uint16_t pad_3e;            /* +0x3e */
  ExifJpegSegment segments[2];/* +0x40..+0x57: [0]=SOI+APP1+IFD+thumb, [1]=main JPEG */
  uint8_t app1_hdr[0x0c];     /* +0x58..+0x63: FF D8 FF E1 <len_be> "Exif\0\0" */
} ExifJpegPacker;

_Static_assert(sizeof(ExifJpegPacker) == 0x64, "ExifJpegPacker size");
_Static_assert(offsetof(ExifJpegPacker, out_buf) == 0x14, "out_buf offset");
_Static_assert(offsetof(ExifJpegPacker, vtable) == 0x1c, "vtable offset");
_Static_assert(offsetof(ExifJpegPacker, capture_builder) == 0x20, "capture_builder offset");
_Static_assert(offsetof(ExifJpegPacker, stream_vtbl) == 0x28, "stream_vtbl offset");
_Static_assert(offsetof(ExifJpegPacker, app1_len) == 0x3c, "app1_len offset");
_Static_assert(offsetof(ExifJpegPacker, segments) == 0x40, "segments offset");
_Static_assert(offsetof(ExifJpegPacker, app1_hdr) == 0x58, "app1_hdr offset");

void exif_jpeg_segment_new(ExifJpegSegment *self);
void exif_jpeg_segment_delete(ExifJpegSegment *self, uint flags);
ExifJpegPacker *exif_jpeg_packer_new(ExifJpegPacker *self);
void exif_jpeg_packer_delete(ExifJpegPacker *self, uint flags);
uint32_t exif_jpeg_packer_set_buffer(ExifJpegPacker *self, int *buf_pair);
uint32_t exif_jpeg_packer_init_app1_hdr(ExifJpegPacker *self);
uint32_t exif_jpeg_packer_noop(uint32_t param_1);
uint32_t exif_jpeg_packer_pack_capture(ExifJpegPacker *self, int *capture_desc);
uint32_t exif_jpeg_packer_pack_reencode(ExifJpegPacker *self, int reencode_desc);
int exif_jpeg_packer_get_hdr_size(ExifJpegPacker *self);
ExifJpegSegment *exif_jpeg_packer_get_segment(ExifJpegPacker *self, int index);
uint32_t exif_jpeg_packer_get_seg_count(void);
uint32_t exif_jpeg_packer_build_capture(ExifJpegPacker *self);
void exif_jpeg_packer_copy_capture_segs(ExifJpegPacker *self);
uint32_t exif_jpeg_packer_build_reencode(ExifJpegPacker *self);
void exif_jpeg_packer_copy_reencode_segs(ExifJpegPacker *self);
uint32_t exif_jpeg_packer_write_app1_hdr(ExifJpegPacker *self, uint app1_len);

#endif /* EXIF_JPEG_PACKER_H */
