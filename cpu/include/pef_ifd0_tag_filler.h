/* ---------------------------------------------------------------------------
 * pef_ifd0_tag_filler.h — PefIfd0TagFiller (cls_105b5c6c, 0x64 bytes: PEF IFD0/IFD1/IFD2 tag value filler incl. 0x0103 Compression), 8 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PEF_IFD0_TAG_FILLER_H
#define PEF_IFD0_TAG_FILLER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct PefIfd0TagFiller {
  void *img_desc;       /* +0x00: base cls_105d6c2c image descriptor */
  uint32_t vtable;      /* +0x04: 0x105b5c6c */
  uint8_t base_body[0x50]; /* +0x08..+0x57 */
  uint32_t preview_img; /* +0x58: subimage[3] preview JPEG */
  uint32_t thumb_img;   /* +0x5c: subimage[0] thumbnail */
  uint32_t raw_img;     /* +0x60: subimage[2] RAW sensor data */
} PefIfd0TagFiller;

_Static_assert(sizeof(PefIfd0TagFiller) == 0x64, "PefIfd0TagFiller size");
_Static_assert(offsetof(PefIfd0TagFiller, vtable) == 0x04, "vtable offset");
_Static_assert(offsetof(PefIfd0TagFiller, preview_img) == 0x58, "preview_img offset");
_Static_assert(offsetof(PefIfd0TagFiller, raw_img) == 0x60, "raw_img offset");

PefIfd0TagFiller *pef_ifd0_tag_filler_new(PefIfd0TagFiller *self);
void pef_ifd0_tag_filler_delete(PefIfd0TagFiller *self, uint flags);
uint32_t pef_ifd0_tag_filler_fill_tag(PefIfd0TagFiller *self, uint32_t tag, int ifd_group, int ifd_index);
uint32_t pef_ifd0_tag_filler_prepare(PefIfd0TagFiller *self);
void pef_ifd0_tag_filler_reset(PefIfd0TagFiller *self);
uint32_t pef_ifd0_tag_filler_bind_images(PefIfd0TagFiller *self);
uint32_t pef_ifd0_tag_filler_on_tag(PefIfd0TagFiller *self, ushort *tag, uint *subimg, uint32_t ifd_index);
void pef_ifd0_tag_filler_set_compression(PefIfd0TagFiller *self, int tag_ptr, int subimg_ptr);

#endif /* PEF_IFD0_TAG_FILLER_H */
