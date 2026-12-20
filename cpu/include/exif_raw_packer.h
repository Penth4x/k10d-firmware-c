#ifndef K10D_EXIF_RAW_PACKER_H
#define K10D_EXIF_RAW_PACKER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b6358 * exif_raw_packer_new(cls_105b6858 *param_1);
void exif_raw_packer_delete(cls_105b6858 *param_1,uint param_2);
uint32_t exif_raw_packer_is_ready(void);
uint32_t exif_raw_packer_is_valid(void);
uint32_t exif_raw_packer_reset(uint32_t param_1);
void exif_raw_packer_pack(uint32_t param_1,uint32_t *param_2);

#endif /* K10D_EXIF_RAW_PACKER_H */
