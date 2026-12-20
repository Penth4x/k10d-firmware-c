/* ---------------------------------------------------------------------------
 * pef_tiff_packer.h — PefTiffPacker (cls_105b5d3c, 0x5c bytes: Pentax PEF 3-segment TIFF+preview+RAW output packer), 14 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PEF_TIFF_PACKER_H
#define PEF_TIFF_PACKER_H

#include "frv_intrinsics.h"
#include "structs.h"

void pef_tiff_segment_new(uint32_t *param_1);
void pef_tiff_segment_delete(int param_1,uint param_2);
cls_105b6358 * pef_tiff_packer_new(cls_105b5d3c *param_1);
void pef_tiff_packer_delete(cls_105b5d3c *param_1,uint param_2);
uint32_t pef_tiff_packer_set_buffer(cls_105b5d3c *param_1,uint32_t *param_2);
uint32_t pef_tiff_packer_init_header(void);
uint32_t pef_tiff_packer_noop(uint32_t param_1);
uint32_t pef_tiff_packer_pack_capture(cls_105b5d3c *param_1,int *param_2);
uint32_t pef_tiff_packer_pack_reencode_noop(void);
uint32_t pef_tiff_packer_get_hdr_size(int param_1);
int pef_tiff_packer_get_segment(int param_1,int param_2);
uint32_t pef_tiff_packer_get_seg_count(void);
bool pef_tiff_packer_build_capture(int param_1);
void pef_tiff_packer_copy_segments(int param_1);

#endif /* PEF_TIFF_PACKER_H */
