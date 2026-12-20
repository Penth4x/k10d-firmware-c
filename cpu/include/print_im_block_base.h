/* ---------------------------------------------------------------------------
 * print_im_block_base.h — PrintImBlockBase (cls_105b5d94, 0x04 bytes: abstract PrintIM 0300 ROM block interface), 2 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PRINT_IM_BLOCK_BASE_H
#define PRINT_IM_BLOCK_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct PrintImBlockBase {
  uint32_t vtable; /* +0x00: 0x105b5d94 */
} PrintImBlockBase;

_Static_assert(sizeof(PrintImBlockBase) == 0x04, "PrintImBlockBase size");

void print_im_block_base_new(PrintImBlockBase *self);
void print_im_block_base_delete(PrintImBlockBase *self, uint flags);

#endif /* PRINT_IM_BLOCK_BASE_H */
