/* ---------------------------------------------------------------------------
 * fat_null_formatter.h — FatNullFormatter (vtable 0x105ab540, 0x34 bytes, derives FatFormatter: no-op fallback formatter), 3 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef FAT_NULL_FORMATTER_H
#define FAT_NULL_FORMATTER_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "fat_formatter.h"

typedef struct FatNullFormatter {
  FatFormatter base;  /* +0x00..+0x33 (vtable @+0x30 = 0x105ab540) */
} FatNullFormatter;

_Static_assert(offsetof(FatNullFormatter, base.vtable) == 0x30, "FatNullFormatter.vtable");
_Static_assert(sizeof(FatNullFormatter) == 0x34, "FatNullFormatter size");

FatNullFormatter *fat_null_formatter_new(FatNullFormatter *self);
void fat_null_formatter_delete(FatNullFormatter *self, uint flags);
uint32_t fat_null_formatter_prepare(void);

#endif /* FAT_NULL_FORMATTER_H */
