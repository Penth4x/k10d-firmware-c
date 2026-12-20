/* ---------------------------------------------------------------------------
 * fat_dirent_pos.h — FatDirentPos (4-byte directory position record), 2 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_DIRENT_POS_H
#define FAT_DIRENT_POS_H

#include "frv_intrinsics.h"
#include "structs.h"

void fat_dirent_pos_new(uint16_t *param_1);
void fat_dirent_pos_delete(void *param_1,uint param_2);

#endif /* FAT_DIRENT_POS_H */
