/* ---------------------------------------------------------------------------
 * mbr_part.h — MbrPart (16-byte MBR partition table entry), 6 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef MBR_PART_H
#define MBR_PART_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct MbrPart {
  uint8_t boot_flag;        /* +0x00: 0x80 = active */
  uint8_t chs_start[3];     /* +0x01 */
  uint8_t part_type;        /* +0x04 */
  uint8_t chs_end[3];       /* +0x05 */
  uint8_t lba_start[4];     /* +0x08: little-endian */
  uint8_t sector_count[4];  /* +0x0c: little-endian */
} MbrPart;

_Static_assert(offsetof(MbrPart, part_type)    == 0x04, "MbrPart.part_type");
_Static_assert(offsetof(MbrPart, lba_start)    == 0x08, "MbrPart.lba_start");
_Static_assert(offsetof(MbrPart, sector_count) == 0x0c, "MbrPart.sector_count");
_Static_assert(sizeof(MbrPart)                 == 0x10, "MbrPart size");

void mbr_part_new(MbrPart *self);
void mbr_part_delete(MbrPart *self, uint flags);
void mbr_part_init(MbrPart *self,int bootable,uint8_t part_type,uint heads,ushort sec_per_trk, int lba_start,int sector_count);
void mbr_part_put_le32(MbrPart *self,uint8_t *dst,uint32_t value);
uint32_t mbr_part_get_le32(MbrPart *self,uint8_t *src);
void mbr_part_encode_chs(MbrPart *self,uint8_t *chs,uint heads,uint sec_per_trk,uint lba);

#endif /* MBR_PART_H */
