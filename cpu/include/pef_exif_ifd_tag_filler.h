/* ---------------------------------------------------------------------------
 * pef_exif_ifd_tag_filler.h — PefExifIfdTagFiller (cls_105b5cbc, 0x30 bytes: PEF ExifIFD tag filler incl. 0xA302 CFAPattern), 7 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PEF_EXIF_IFD_TAG_FILLER_H
#define PEF_EXIF_IFD_TAG_FILLER_H

#include "frv_intrinsics.h"
#include "structs.h"

cls_105b6174 * pef_exif_ifd_tag_filler_new(cls_105b5cbc *param_1);
void pef_exif_ifd_tag_filler_delete(cls_105b5cbc *param_1,uint param_2);
uint32_t pef_exif_ifd_tag_filler_prepare(cls_105b5cbc *param_1);
uint32_t pef_exif_ifd_tag_filler_reset(uint32_t param_1);
uint32_t pef_exif_ifd_tag_filler_bind_images(void);
uint32_t pef_exif_ifd_tag_filler_on_tag(cls_105b5cbc *param_1,short *param_2);
void pef_exif_ifd_tag_filler_set_cfa_pattern(uint32_t param_1,void *param_2);

#endif /* PEF_EXIF_IFD_TAG_FILLER_H */
