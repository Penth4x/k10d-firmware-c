#ifndef K10D_EXIF_IFD_VEC_ALLOC_H
#define K10D_EXIF_IFD_VEC_ALLOC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "ptr_vec.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifIfdVecAlloc {
    uint32_t vtable; /* +0x00 (0x105b6a10, derives PtrVecAllocator cls_105a5c3c) */
} ExifIfdVecAlloc;

_Static_assert(sizeof(ExifIfdVecAlloc) == 0x04, "ExifIfdVecAlloc size");

ExifIfdVecAlloc *exif_ifd_vec_alloc_new(ExifIfdVecAlloc *self);
void exif_ifd_vec_alloc_delete(ExifIfdVecAlloc *self, uint param_2);
void exif_ifd_vec_alloc_alloc(ExifIfdVecAlloc *self, int param_2);
void exif_ifd_vec_alloc_free(ExifIfdVecAlloc *self, void *param_2);
uint exif_ifd_vec_alloc_min(uint param_1, uint param_2);
uint exif_ifd_vec_alloc_max(uint param_1, uint param_2);

#endif /* K10D_EXIF_IFD_VEC_ALLOC_H */
