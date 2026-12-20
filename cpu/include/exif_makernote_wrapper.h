#ifndef K10D_EXIF_MAKERNOTE_WRAPPER_H
#define K10D_EXIF_MAKERNOTE_WRAPPER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b6aa0 * exif_makernote_wrapper_new(cls_105b6aa0 *param_1,uint8_t param_2);
void exif_makernote_wrapper_delete(cls_105b6aa0 *param_1,uint param_2);
uint exif_makernote_wrapper_write(cls_105b6aa0 *param_1,int *param_2,void *param_3);
void exif_makernote_wrapper_set_offset(cls_105b6aa0 *param_1,int param_2);
int exif_makernote_wrapper_get_total_size(cls_105b6aa0 *param_1);

#endif /* K10D_EXIF_MAKERNOTE_WRAPPER_H */
