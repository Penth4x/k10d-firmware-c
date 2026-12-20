/* ---------------------------------------------------------------------------
 * sd_dir_find.h — SdDirFind (0x0c-byte SD directory search cursor & 8.3 wildcard pattern helper), 3 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef SD_DIR_FIND_H
#define SD_DIR_FIND_H

#include "frv_intrinsics.h"
#include "structs.h"

void sd_dir_find_new(uint32_t *param_1);
void sd_dir_find_delete(void *param_1,uint param_2);
uint32_t sd_dir_find_set_pattern(void *param_1,char *param_2);

#endif /* SD_DIR_FIND_H */
