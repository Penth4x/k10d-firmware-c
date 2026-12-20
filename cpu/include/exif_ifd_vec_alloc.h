#ifndef K10D_EXIF_IFD_VEC_ALLOC_H
#define K10D_EXIF_IFD_VEC_ALLOC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105a5c3c * exif_ifd_vec_alloc_new(cls_105b6a10 *param_1);
void exif_ifd_vec_alloc_delete(cls_105b6a10 *param_1,uint param_2);
void exif_ifd_vec_alloc_alloc(uint32_t param_1,int param_2);
void exif_ifd_vec_alloc_free(uint32_t param_1,void *param_2);
uint exif_ifd_vec_alloc_min(uint param_1,uint param_2);
uint exif_ifd_vec_alloc_max(uint param_1,uint param_2);

#endif /* K10D_EXIF_IFD_VEC_ALLOC_H */
