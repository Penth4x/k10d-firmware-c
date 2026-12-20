/* ---------------------------------------------------------------------------
 * fat_null_formatter.h — FatNullFormatter (vtable 0x105ab540, 0x34 bytes, derives FatFormatter: no-op fallback formatter), 3 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef FAT_NULL_FORMATTER_H
#define FAT_NULL_FORMATTER_H

#include "frv_intrinsics.h"
#include "structs.h"

int fat_null_formatter_new(cls_105ab540 *param_1);
void fat_null_formatter_delete(cls_105ab540 *param_1,uint param_2);
uint32_t fat_null_formatter_prepare(void);

#endif /* FAT_NULL_FORMATTER_H */
