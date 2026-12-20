/* ---------------------------------------------------------------------------
 * sd_dir_find.h — SdDirFind (SD directory search cursor & 8.3 wildcard pattern helper), 3 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef SD_DIR_FIND_H
#define SD_DIR_FIND_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct SdDirFind {
  uint32_t flags;        /* +0x00 */
  uint32_t dir_handle;   /* +0x04 */
  uint8_t  pattern[16];  /* +0x08..+0x17: NUL-terminated uppercase 8.3 pattern (12 chars + NUL) */
} SdDirFind;

_Static_assert(offsetof(SdDirFind, dir_handle) == 0x04, "SdDirFind.dir_handle");
_Static_assert(offsetof(SdDirFind, pattern) == 0x08, "SdDirFind.pattern");
_Static_assert(sizeof(SdDirFind) == 0x18, "SdDirFind size");

void sd_dir_find_new(SdDirFind *self);
void sd_dir_find_delete(SdDirFind *self, uint flags);
uint32_t sd_dir_find_set_pattern(SdDirFind *self, char *pattern);

#endif /* SD_DIR_FIND_H */
