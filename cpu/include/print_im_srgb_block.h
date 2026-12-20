/* ---------------------------------------------------------------------------
 * print_im_srgb_block.h — PrintImSrgbBlock (cls_105b609c, 0x04 bytes: PrintIM 0300 sRGB 0x15e-byte ROM block @0x105b5f38), 4 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PRINT_IM_SRGB_BLOCK_H
#define PRINT_IM_SRGB_BLOCK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "print_im_block_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct PrintImSrgbBlock {
  PrintImBlockBase base; /* +0x00: vtable 0x105b609c */
} PrintImSrgbBlock;

_Static_assert(sizeof(PrintImSrgbBlock) == 0x04, "PrintImSrgbBlock size");

PrintImSrgbBlock *print_im_srgb_block_new(PrintImSrgbBlock *self);
void print_im_srgb_block_delete(PrintImSrgbBlock *self, uint flags);
uint32_t print_im_srgb_block_get_size(void);
uint32_t print_im_srgb_block_get_data(void);

#endif /* PRINT_IM_SRGB_BLOCK_H */
