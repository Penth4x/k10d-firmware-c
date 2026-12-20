/* ---------------------------------------------------------------------------
 * pef_exif_ifd_tag_filler.h — PefExifIfdTagFiller (cls_105b5cbc, 0x30 bytes: PEF ExifIFD tag filler incl. 0xA302 CFAPattern), 7 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PEF_EXIF_IFD_TAG_FILLER_H
#define PEF_EXIF_IFD_TAG_FILLER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct PefExifIfdTagFiller {
  void *img_desc;       /* +0x00: base cls_105b6174 image descriptor */
  uint32_t vtable;      /* +0x04: 0x105b5cbc */
  uint8_t base_body[0x28]; /* +0x08..+0x2f */
} PefExifIfdTagFiller;

_Static_assert(sizeof(PefExifIfdTagFiller) == 0x30, "PefExifIfdTagFiller size");
_Static_assert(offsetof(PefExifIfdTagFiller, vtable) == 0x04, "vtable offset");

PefExifIfdTagFiller *pef_exif_ifd_tag_filler_new(PefExifIfdTagFiller *self);
void pef_exif_ifd_tag_filler_delete(PefExifIfdTagFiller *self, uint flags);
uint32_t pef_exif_ifd_tag_filler_prepare(PefExifIfdTagFiller *self);
uint32_t pef_exif_ifd_tag_filler_reset(uint32_t param_1);
uint32_t pef_exif_ifd_tag_filler_bind_images(void);
uint32_t pef_exif_ifd_tag_filler_on_tag(PefExifIfdTagFiller *self, short *tag);
void pef_exif_ifd_tag_filler_set_cfa_pattern(PefExifIfdTagFiller *self, void *tag);

#endif /* PEF_EXIF_IFD_TAG_FILLER_H */
