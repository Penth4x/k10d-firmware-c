/* ---------------------------------------------------------------------------
 * exif_packer_base.h — ExifPackerBase (cls_105b6358, 0x20 bytes: abstract EXIF/TIFF multi-segment output packer base), 12 functions
 * --------------------------------------------------------------------------- */
#ifndef EXIF_PACKER_BASE_H
#define EXIF_PACKER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"

cls_105b6358 * exif_packer_base_new(cls_105b6358 *param_1);
void exif_packer_base_delete(int param_1,uint param_2);
uint32_t exif_packer_base_set_buffer(void);
uint32_t exif_packer_base_init_header(void);
uint32_t exif_packer_base_noop(uint32_t param_1);
uint32_t exif_packer_base_pack_capture(void);
uint32_t exif_packer_base_pack_reencode(void);
uint32_t exif_packer_base_get_hdr_size(void);
uint exif_packer_base_write_segments(cls_105d6574 *param_1);
uint32_t exif_packer_base_get_segment(void);
uint32_t exif_packer_base_get_seg_count(void);
void exif_packer_base_zero_out_buf(int param_1);

#endif /* EXIF_PACKER_BASE_H */
