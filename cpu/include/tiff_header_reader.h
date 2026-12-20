/* ---------------------------------------------------------------------------
 * tiff_header_reader.h — TiffHeaderReader (0x01 bytes: derives TiffIfdWalker; validates 0x002A TIFF magic & walks IFD0), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef TIFF_HEADER_READER_H
#define TIFF_HEADER_READER_H

#include "frv_intrinsics.h"
#include "structs.h"

int tiff_header_reader_new(void *param_1);
void tiff_header_reader_delete(void *param_1,uint param_2);
int tiff_header_reader_read_ifd0(char *param_1,int *param_2,uint32_t param_3);
void tiff_header_reader_free_tree(void *param_1,uint32_t param_2);
bool tiff_header_reader_match_magic(void *param_1,int *param_2);

#endif /* TIFF_HEADER_READER_H */
