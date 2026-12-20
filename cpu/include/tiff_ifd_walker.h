/* ---------------------------------------------------------------------------
 * tiff_ifd_walker.h — TiffIfdWalker (0x01 bytes: recursive TIFF IFD tree walker & cleanup + min helper), 8 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#ifndef TIFF_IFD_WALKER_H
#define TIFF_IFD_WALKER_H

#include "frv_intrinsics.h"
#include "structs.h"

void tiff_ifd_walker_new(uint8_t *param_1);
void tiff_ifd_walker_delete(void *param_1,uint param_2);
int tiff_ifd_walker_walk_ifd(char *param_1,int *param_2,int param_3,int *param_4,int *param_5);
void tiff_ifd_walker_free_tree(void *param_1,int param_2);
int tiff_ifd_walker_walk_sub_ifds(char *param_1,uint16_t *param_2,int *param_3,int *param_4);
uint32_t tiff_ifd_walker_is_valid_count(void *param_1,int param_2);
void tiff_ifd_walker_destroy_node(void *param_1,int *param_2);
uint exif_reader_min_u32(uint param_1,uint param_2);

#endif /* TIFF_IFD_WALKER_H */
