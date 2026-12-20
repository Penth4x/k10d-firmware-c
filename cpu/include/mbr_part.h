/* ---------------------------------------------------------------------------
 * mbr_part.h — MbrPart (16-byte MBR partition table entry), 6 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef MBR_PART_H
#define MBR_PART_H

#include "frv_intrinsics.h"
#include "structs.h"

void mbr_part_new(uint8_t *buf);
void mbr_part_delete(void *param_1,uint param_2);
void mbr_part_init(uint8_t *param_1,int param_2,uint8_t param_3,uint param_4,ushort param_5, int param_6,int param_7);
void mbr_part_put_le32(void *param_1,uint8_t *param_2,uint32_t param_3);
uint32_t mbr_part_get_le32(void *param_1,uint8_t *param_2);
void mbr_part_encode_chs(void *param_1,uint8_t *param_2,uint param_3,uint param_4,uint param_5);

#endif /* MBR_PART_H */
