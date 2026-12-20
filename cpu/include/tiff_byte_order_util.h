/* ---------------------------------------------------------------------------
 * tiff_byte_order_util.h — TiffByteOrderUtil (0x01 bytes: singleton matching TIFF "MM"/"II" markers & TIFF tag type sizes), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef TIFF_BYTE_ORDER_UTIL_H
#define TIFF_BYTE_ORDER_UTIL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct TiffByteOrderUtil {
  uint8_t dummy; /* +0x00: empty C++ singleton class (1 byte) */
} TiffByteOrderUtil;

_Static_assert(sizeof(TiffByteOrderUtil) == 0x01, "TiffByteOrderUtil size");

TiffByteOrderUtil *tiff_byte_order_util_get_instance(void);
uint32_t tiff_byte_order_util_type_size(TiffByteOrderUtil *self, uint32_t tiff_type);
uint32_t tiff_byte_order_util_decode(TiffByteOrderUtil *self, void *magic2);
void tiff_byte_order_util_new(TiffByteOrderUtil *self);
void tiff_byte_order_util_delete(TiffByteOrderUtil *self, uint flags);

#endif /* TIFF_BYTE_ORDER_UTIL_H */
