/* ---------------------------------------------------------------------------
 * print_im_adobergb_block.h — PrintImAdobeRgbBlock (cls_105b5f18, 0x04 bytes: PrintIM 0300 AdobeRGB 0x15e-byte ROM block @0x105b5db4), 4 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PRINT_IM_ADOBERGB_BLOCK_H
#define PRINT_IM_ADOBERGB_BLOCK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "print_im_block_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct PrintImAdobeRgbBlock {
  PrintImBlockBase base; /* +0x00: vtable 0x105b5f18 */
} PrintImAdobeRgbBlock;

_Static_assert(sizeof(PrintImAdobeRgbBlock) == 0x04, "PrintImAdobeRgbBlock size");

PrintImAdobeRgbBlock *print_im_adobergb_block_new(PrintImAdobeRgbBlock *self);
void print_im_adobergb_block_delete(PrintImAdobeRgbBlock *self, uint flags);
uint32_t print_im_adobergb_block_get_size(void);
uint32_t print_im_adobergb_block_get_data(void);

#endif /* PRINT_IM_ADOBERGB_BLOCK_H */
