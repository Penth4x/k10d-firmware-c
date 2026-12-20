/* ---------------------------------------------------------------------------
 * pef_raw_exif_builder.h — PefRawExifBuilder (cls_105b5c34, 0x240 bytes: Pentax PEF/RAW TIFF+EXIF IFD builder), 13 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PEF_RAW_EXIF_BUILDER_H
#define PEF_RAW_EXIF_BUILDER_H

#include "frv_intrinsics.h"
#include "structs.h"

int pef_raw_exif_builder_new(cls_105b5c34 *param_1);
void pef_raw_exif_builder_delete(cls_105b5c34 *param_1,uint param_2);
void pef_raw_exif_builder_init_schema(cls_105b5c34 *param_1);
uint32_t pef_raw_exif_builder_is_ready(void);
void pef_raw_exif_builder_reset_ifds(cls_105b5c34 *param_1);
void pef_raw_exif_builder_emit_tiff(cls_105b5c34 *param_1,int *param_2,void *param_3);
void pef_raw_exif_builder_build_ifd0(int param_1);
void pef_raw_exif_builder_build_exif_ifd(int param_1);
void pef_raw_exif_builder_build_ifd1(int param_1);
void pef_raw_exif_builder_build_ifd2(int param_1);
void pef_raw_exif_builder_build_makernote_ifd(int param_1);
void pef_raw_exif_builder_layout_offsets(cls_105b5c34 *_self_p1);
void pef_raw_exif_builder_set_image_offsets(cls_105b5c34 *_self_p1,void *param_2);

#endif /* PEF_RAW_EXIF_BUILDER_H */
