/* ---------------------------------------------------------------------------
 * tiff_ifd_walker.h — TiffIfdWalker (0x01 bytes: recursive TIFF IFD tree walker & cleanup + min helper), 8 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#ifndef TIFF_IFD_WALKER_H
#define TIFF_IFD_WALKER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct TiffIfdWalker {
  uint8_t stop_next_ifd; /* +0x00: nonzero suppresses chaining to next-IFD offset */
} TiffIfdWalker;

_Static_assert(sizeof(TiffIfdWalker) == 0x01, "TiffIfdWalker size");

void tiff_ifd_walker_new(TiffIfdWalker *self);
void tiff_ifd_walker_delete(TiffIfdWalker *self, uint flags);
int tiff_ifd_walker_walk_ifd(TiffIfdWalker *self, int *param_2, int param_3, int *param_4, int *param_5);
void tiff_ifd_walker_free_tree(TiffIfdWalker *self, int root_node);
int tiff_ifd_walker_walk_sub_ifds(TiffIfdWalker *self, uint16_t *param_2, int *param_3, int *param_4);
uint32_t tiff_ifd_walker_is_valid_count(TiffIfdWalker *self, int count);
void tiff_ifd_walker_destroy_node(TiffIfdWalker *self, int *node_ptr);
uint exif_reader_min_u32(uint a, uint b);

#endif /* TIFF_IFD_WALKER_H */
