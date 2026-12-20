/* ---------------------------------------------------------------------------
 * tiff_byte_order_util.h — TiffByteOrderUtil (singleton matching TIFF "MM"/"II" byte-order markers @0x105b5ad6/d8), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef TIFF_BYTE_ORDER_UTIL_H
#define TIFF_BYTE_ORDER_UTIL_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t tiff_byte_order_util_get_instance(void);
uint32_t tiff_byte_order_util_type_size(uint32_t param_1,uint32_t param_2);
uint32_t tiff_byte_order_util_decode(uint32_t param_1,void *param_2);
void tiff_byte_order_util_new(int buffer_ptr);
void tiff_byte_order_util_delete(int param_1,uint param_2);

#endif /* TIFF_BYTE_ORDER_UTIL_H */
