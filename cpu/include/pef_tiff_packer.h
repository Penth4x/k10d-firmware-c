/* ---------------------------------------------------------------------------
 * pef_tiff_packer.h — PefTiffPacker (cls_105b5d3c, 0x5c bytes: Pentax PEF 3-segment TIFF+preview+RAW output packer), 14 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PEF_TIFF_PACKER_H
#define PEF_TIFF_PACKER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct PefTiffSegment {
  uint32_t file_offset; /* +0x00: output stream offset */
  uint32_t data_ptr;    /* +0x04: source buffer address */
  uint32_t byte_len;    /* +0x08: segment byte length */
} PefTiffSegment;

_Static_assert(sizeof(PefTiffSegment) == 0x0c, "PefTiffSegment size");

typedef struct PefTiffPacker {
  uint32_t field_00;          /* +0x00: base cls_105b6358 */
  void *capture_desc;         /* +0x04: capture image descriptor */
  uint32_t field_08;          /* +0x08 */
  void *photo_info;           /* +0x0c: ExifPhotoInfo * */
  uint32_t field_10;          /* +0x10: photo_info[4] */
  uint32_t out_buf;           /* +0x14: caller output buffer */
  uint32_t out_cap;           /* +0x18: caller output capacity */
  uint32_t vtable;            /* +0x1c: 0x105b5d3c */
  void *builder;              /* +0x20: PefRawExifBuilder * */
  uint32_t stream_vtbl;       /* +0x24: embedded cls_105b68e8 memory stream (0x14 B) */
  uint32_t stream_buf;        /* +0x28: out_buf */
  uint32_t stream_cap;        /* +0x2c: out_cap */
  uint8_t stream_tail[8];     /* +0x30..+0x37 */
  PefTiffSegment segments[3]; /* +0x38..+0x5b: [0]=TIFF+IFDs, [1]=preview JPEG, [2]=RAW data */
} PefTiffPacker;

_Static_assert(sizeof(PefTiffPacker) == 0x5c, "PefTiffPacker size");
_Static_assert(offsetof(PefTiffPacker, out_buf) == 0x14, "out_buf offset");
_Static_assert(offsetof(PefTiffPacker, vtable) == 0x1c, "vtable offset");
_Static_assert(offsetof(PefTiffPacker, builder) == 0x20, "builder offset");
_Static_assert(offsetof(PefTiffPacker, stream_vtbl) == 0x24, "stream_vtbl offset");
_Static_assert(offsetof(PefTiffPacker, segments) == 0x38, "segments offset");

void pef_tiff_segment_new(PefTiffSegment *self);
void pef_tiff_segment_delete(PefTiffSegment *self, uint flags);
PefTiffPacker *pef_tiff_packer_new(PefTiffPacker *self);
void pef_tiff_packer_delete(PefTiffPacker *self, uint flags);
uint32_t pef_tiff_packer_set_buffer(PefTiffPacker *self, uint32_t *buf_pair);
uint32_t pef_tiff_packer_init_header(void);
uint32_t pef_tiff_packer_noop(uint32_t param_1);
uint32_t pef_tiff_packer_pack_capture(PefTiffPacker *self, int *capture_desc);
uint32_t pef_tiff_packer_pack_reencode_noop(void);
uint32_t pef_tiff_packer_get_hdr_size(PefTiffPacker *self);
PefTiffSegment *pef_tiff_packer_get_segment(PefTiffPacker *self, int index);
uint32_t pef_tiff_packer_get_seg_count(void);
bool pef_tiff_packer_build_capture(PefTiffPacker *self);
void pef_tiff_packer_copy_segments(PefTiffPacker *self);

#endif /* PEF_TIFF_PACKER_H */
