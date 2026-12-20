#ifndef K10D_EXIF_BUILDER_BASE_H
#define K10D_EXIF_BUILDER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifBuilderBase {
    uint32_t flags;       /* +0x00 (init 0) */
    uint32_t ifd0_offset; /* +0x04 (init 8) */
    uint32_t vtable;      /* +0x08 (0x105b68b0) */
} ExifBuilderBase;

_Static_assert(sizeof(ExifBuilderBase) == 0x0c, "ExifBuilderBase size");
_Static_assert(offsetof(ExifBuilderBase, ifd0_offset) == 0x04, "ExifBuilderBase.ifd0_offset");
_Static_assert(offsetof(ExifBuilderBase, vtable) == 0x08, "ExifBuilderBase.vtable");

void exif_builder_base_new(ExifBuilderBase *self);
void exif_builder_base_delete(ExifBuilderBase *self, uint param_2);
uint32_t exif_builder_base_is_ready(void);
uint32_t exif_builder_base_is_valid(void);
uint32_t exif_builder_base_reset(uint32_t param_1);
uint32_t exif_builder_base_get_aux_0(void);
uint32_t exif_builder_base_get_aux_1(void);
uint32_t exif_builder_base_write_tiff_header(ExifBuilderBase *self, int *param_2);

#endif /* K10D_EXIF_BUILDER_BASE_H */
