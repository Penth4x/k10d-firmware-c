/* ---------------------------------------------------------------------------
 * pef_ifd0_tag_filler.h — PefIfd0TagFiller (cls_105b5c6c, 0x64 bytes: PEF IFD0/IFD1/IFD2 tag value filler incl. 0x0103 Compression), 8 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PEF_IFD0_TAG_FILLER_H
#define PEF_IFD0_TAG_FILLER_H

#include "frv_intrinsics.h"
#include "structs.h"

cls_105b5c6c * pef_ifd0_tag_filler_new(cls_105b5c6c *param_1);
void pef_ifd0_tag_filler_delete(cls_105b5c6c *param_1,uint param_2);
uint32_t pef_ifd0_tag_filler_fill_tag(cls_105b5c6c *param_1,uint32_t param_2,int param_3,int param_4);
uint32_t pef_ifd0_tag_filler_prepare(cls_105b5c6c *param_1);
void pef_ifd0_tag_filler_reset(int param_1);
uint32_t pef_ifd0_tag_filler_bind_images(cls_105b5c6c *param_1);
uint32_t pef_ifd0_tag_filler_on_tag(cls_105b5c6c *param_1,ushort *param_2,uint *param_3,uint32_t param_4);
void pef_ifd0_tag_filler_set_compression(uint32_t param_1,int param_2,int param_3);

#endif /* PEF_IFD0_TAG_FILLER_H */
