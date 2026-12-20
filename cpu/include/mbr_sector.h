/* ---------------------------------------------------------------------------
 * mbr_sector.h — MbrSector (4-byte holder of a 512-byte master boot record buffer), 7 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef MBR_SECTOR_H
#define MBR_SECTOR_H

#include "frv_intrinsics.h"
#include "structs.h"

void mbr_sector_new(uint32_t *dest, void *value);
void mbr_sector_delete(void *param_1,uint param_2);
void mbr_sector_set_boot_code(int *param_1,int param_2);
uint32_t mbr_sector_set_partition(int *param_1,uint param_2,int param_3);
void mbr_sector_set_signature(int *param_1);
uint32_t mbr_sector_has_signature(int *buffer_ptr);
uint32_t mbr_sector_find_partition(int *param_1,char *param_2);

#endif /* MBR_SECTOR_H */
