/* ---------------------------------------------------------------------------
 * exif_jpeg_adobergb_builder.h — ExifJpegAdobeRgbBuilder (cls_105b5b0c, 0x250 bytes: DCF 2.0 AdobeRGB EXIF IFD builder), 13 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_JPEG_ADOBERGB_BUILDER_H
#define EXIF_JPEG_ADOBERGB_BUILDER_H

#include "frv_intrinsics.h"
#include "structs.h"

int exif_jpeg_adobergb_builder_new(cls_105b5b0c *param_1);
void exif_jpeg_adobergb_builder_delete(cls_105b5b0c *param_1,uint param_2);
void exif_jpeg_adobergb_builder_init_schema(cls_105b5b0c *param_1);
uint32_t exif_jpeg_adobergb_builder_is_ready(void);
void exif_jpeg_adobergb_builder_reset_ifds(cls_105b5b0c *param_1);
void exif_jpeg_adobergb_builder_emit_exif(cls_105b5b0c *param_1,int *param_2,void *param_3);
void exif_jpeg_adobergb_builder_build_ifd0(int param_1);
void exif_jpeg_adobergb_builder_build_exif_ifd(int param_1);
void exif_jpeg_adobergb_builder_build_interop_ifd(int param_1);
void exif_jpeg_adobergb_builder_build_ifd1(int param_1);
void exif_jpeg_adobergb_builder_build_makernote_ifd(int param_1);
void exif_jpeg_adobergb_builder_layout_offsets(cls_105b5b0c *_self_p1);
void exif_jpeg_adobergb_builder_set_image_offsets(cls_105b5b0c *_self_p1,void *param_2);

#endif /* EXIF_JPEG_ADOBERGB_BUILDER_H */
