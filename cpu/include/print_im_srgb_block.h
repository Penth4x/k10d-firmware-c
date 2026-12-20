/* ---------------------------------------------------------------------------
 * print_im_srgb_block.h — PrintImSrgbBlock (cls_105b609c, 0x04 bytes: PrintIM 0300 sRGB 0x15e-byte ROM block @0x105b5f38), 4 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PRINT_IM_SRGB_BLOCK_H
#define PRINT_IM_SRGB_BLOCK_H

#include "frv_intrinsics.h"
#include "structs.h"

cls_105b5d94 * print_im_srgb_block_new(cls_105b609c *param_1);
void print_im_srgb_block_delete(cls_105b609c *param_1,uint param_2);
uint32_t print_im_srgb_block_get_size(void);
uint32_t print_im_srgb_block_get_data(void);

#endif /* PRINT_IM_SRGB_BLOCK_H */
