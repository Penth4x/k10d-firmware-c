/* ---------------------------------------------------------------------------
 * tiff_header_reader.h — TiffHeaderReader (0x01 bytes: derives TiffIfdWalker; validates 0x002A TIFF magic & walks IFD0), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef TIFF_HEADER_READER_H
#define TIFF_HEADER_READER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "tiff_ifd_walker.h"
#include <stddef.h>
#include <stdint.h>

typedef struct TiffHeaderReader {
  TiffIfdWalker walker; /* +0x00: base TiffIfdWalker (1 byte) */
} TiffHeaderReader;

_Static_assert(sizeof(TiffHeaderReader) == 0x01, "TiffHeaderReader size");

TiffHeaderReader *tiff_header_reader_new(TiffHeaderReader *self);
void tiff_header_reader_delete(TiffHeaderReader *self, uint flags);
int tiff_header_reader_read_ifd0(TiffHeaderReader *self, int *stream, uint32_t tag_factory);
void tiff_header_reader_free_tree(TiffHeaderReader *self, uint32_t root_node);
bool tiff_header_reader_match_magic(TiffHeaderReader *self, int *stream);

#endif /* TIFF_HEADER_READER_H */
