/* ---------------------------------------------------------------------------
 * mbr_sector.h — MbrSector (4-byte holder of a 512-byte master boot record buffer), 7 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef MBR_SECTOR_H
#define MBR_SECTOR_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct MbrSector {
  uint8_t *buf;  /* +0x00: 512-byte master boot record buffer */
} MbrSector;

_Static_assert(offsetof(MbrSector, buf) == 0x00, "MbrSector.buf");
_Static_assert(sizeof(MbrSector)        == 0x04, "MbrSector size");

void mbr_sector_new(MbrSector *self, uint8_t *buf);
void mbr_sector_delete(MbrSector *self, uint flags);
void mbr_sector_set_boot_code(MbrSector *self,int src);
uint32_t mbr_sector_set_partition(MbrSector *self,uint idx,int entry);
void mbr_sector_set_signature(MbrSector *self);
uint32_t mbr_sector_has_signature(MbrSector *self);
uint32_t mbr_sector_find_partition(MbrSector *self,char *entry_out);

#endif /* MBR_SECTOR_H */
