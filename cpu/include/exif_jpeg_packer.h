/* ---------------------------------------------------------------------------
 * exif_jpeg_packer.h — ExifJpegPacker (cls_105b5bd0, 0x64 bytes: JPEG SOI+APP1 header & 2-segment output packer), 17 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_JPEG_PACKER_H
#define EXIF_JPEG_PACKER_H

#include "frv_intrinsics.h"
#include "structs.h"

void exif_jpeg_segment_new(uint32_t *param_1);
void exif_jpeg_segment_delete(int param_1,uint param_2);
cls_105b5bd0 * exif_jpeg_packer_new(cls_105b5bd0 *param_1);
void exif_jpeg_packer_delete(cls_105b5bd0 *param_1,uint param_2);
uint32_t exif_jpeg_packer_set_buffer(cls_105b5bd0 *param_1,int *param_2);
uint32_t exif_jpeg_packer_init_app1_hdr(int param_1);
uint32_t exif_jpeg_packer_noop(uint32_t param_1);
uint32_t exif_jpeg_packer_pack_capture(cls_105b5bd0 *param_1,int *param_2);
uint32_t exif_jpeg_packer_pack_reencode(cls_105b5bd0 *param_1,int param_2);
int exif_jpeg_packer_get_hdr_size(int param_1);
int exif_jpeg_packer_get_segment(int param_1,int param_2);
uint32_t exif_jpeg_packer_get_seg_count(void);
uint32_t exif_jpeg_packer_build_capture(int param_1);
void exif_jpeg_packer_copy_capture_segs(int param_1);
uint32_t exif_jpeg_packer_build_reencode(int param_1);
void exif_jpeg_packer_copy_reencode_segs(int param_1);
uint32_t exif_jpeg_packer_write_app1_hdr(int param_1,uint param_2);

#endif /* EXIF_JPEG_PACKER_H */
