#ifndef K10D_EXIF_BUILDER_BASE_H
#define K10D_EXIF_BUILDER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

void exif_builder_base_new(cls_105b68b0 *param_1);
void exif_builder_base_delete(int param_1,uint param_2);
uint32_t exif_builder_base_is_ready(void);
uint32_t exif_builder_base_is_valid(void);
uint32_t exif_builder_base_reset(uint32_t param_1);
uint32_t exif_builder_base_get_aux_0(void);
uint32_t exif_builder_base_get_aux_1(void);
uint32_t exif_builder_base_write_tiff_header(int param_1,int *param_2);

#endif /* K10D_EXIF_BUILDER_BASE_H */
