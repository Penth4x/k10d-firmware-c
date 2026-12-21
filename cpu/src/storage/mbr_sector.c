/* ---------------------------------------------------------------------------
 * mbr_sector.c — MbrSector (4-byte holder of a 512-byte master boot record buffer), 7 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mbr_part.h"
#include "mbr_sector.h"

/* @k10d mbr_sector_new @ 0x1047f396
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void mbr_sector_new(MbrSector *self, uint8_t *buf)

{
  if ((self != NULL) ||
     (self = (MbrSector *)heap_alloc((void *)sizeof(MbrSector)), self != NULL)) {
    self->buf = buf;
  }
  return;
}

/* @k10d mbr_sector_delete @ 0x1047f3b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void mbr_sector_delete(MbrSector *self, uint flags)

{
  if ((self != NULL) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d mbr_sector_set_boot_code @ 0x1047f3ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void mbr_sector_set_boot_code(MbrSector *self,int src)

{
  int iVar1;
  int iVar2;
  
  if (src == 0) {
    fill_byte_array(self->buf,0,0x1be);
  }
  else {
    iVar1 = (int)(uintptr_t)self->buf;
    iVar2 = 0x1be;
    do {
      iVar2 = iVar2 + -1;
      *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + src);
    } while (iVar2 != 0);
  }
  return;
}

/* @k10d mbr_sector_set_partition @ 0x1047f3fa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 112 bytes)
 * unit: 170_settings_manager (address-natural: after mbr_sector_set_boot_code 0x1047f3ce)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t mbr_sector_set_partition(MbrSector *self,uint idx,int entry)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  uVar1 = 0;
  if ((-1 < (int)idx) && (idx < 4)) {
    iVar4 = idx * 0x10 + 0x1be;
    if (entry == 0) {
      puVar2 = self->buf + iVar4;
      *puVar2 = 0;
      puVar2[1] = 0;
      puVar2[2] = 0;
      puVar2[3] = 0;
      puVar2[4] = 0;
      puVar2[5] = 0;
      puVar2[6] = 0;
      puVar2[7] = 0;
      puVar2[8] = 0;
      puVar2[9] = 0;
      puVar2[10] = 0;
      puVar2[0xb] = 0;
      puVar2[0xc] = 0;
      puVar2[0xd] = 0;
      puVar2[0xe] = 0;
      puVar2[0xf] = 0;
      uVar1 = 1;
    }
    else {
      iVar3 = (int)(uintptr_t)self->buf;
      iVar5 = 0x10;
      do {
        iVar5 = iVar5 + -1;
        *(uint8_t *)(iVar5 + iVar3 + iVar4) = *(uint8_t *)(iVar5 + entry);
      } while (iVar5 != 0);
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d mbr_sector_set_signature @ 0x1047f46a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 170_settings_manager (address-natural: after mbr_sector_set_boot_code 0x1047f3ce)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void mbr_sector_set_signature(MbrSector *self)

{
  int iVar1;
  
  iVar1 = (int)(uintptr_t)self->buf;
  *(uint8_t *)(iVar1 + 0x1fe) = 0x55;
  *(uint8_t *)(iVar1 + 0x1ff) = 0xaa;
  return;
}

/* @k10d mbr_sector_has_signature @ 0x1047f494
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t mbr_sector_has_signature(MbrSector *self)

{
  uint32_t match;
  int buf;

  buf = (int)(uintptr_t)self->buf;
  match = 0;
  if ((*(char *)(buf + 0x1fe) == DAT_105aaf38/*ROM*/) &&
      (*(char *)(buf + 0x1ff) == DAT_105aaf39/*ROM*/)) {
    match = 1;
  }
  return match;
}

/* @k10d mbr_sector_find_partition @ 0x1047f4c4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies 16-byte chunks from a source buffer and checks for a 0x80 or 0x00 terminator
 *   byte.
 * summary:
 *   The function reads a pointer from param_1 via mbr_sector_has_signature. It then
 *   iterates four times, copying 16 bytes from the source address into param_2. After each
 *   copy, it checks if the first byte of param_2 is 0x80 or 0x00. If a terminator is found,
 *   it calls mbr_part_get_le32 with the buffer and a pointer 8 bytes ahead;
 *   if that call returns non-zero, the function returns 1. Otherwise, it returns 0.
 * @end */
uint32_t mbr_sector_find_partition(MbrSector *self,char *entry_out)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  iVar3 = mbr_sector_has_signature(self);
  if (iVar3 != 0) {
    uVar4 = 0;
    iVar3 = 0x1be;
    do {
      iVar5 = 0x10;
      iVar2 = (int)(uintptr_t)self->buf;
      do {
        iVar5 = iVar5 + -1;
        entry_out[iVar5] = *(char *)(iVar5 + iVar2 + iVar3);
      } while (iVar5 != 0);
      bVar1 = false;
      if ((*entry_out == 0x80) || (*entry_out == '\0')) {
        bVar1 = true;
      }
      if ((bVar1) && (iVar2 = mbr_part_get_le32((MbrPart *)(uintptr_t)(entry_out), entry_out + 8), iVar2 != 0)) {
        return 1;
      }
      uVar4 = uVar4 + 1;
      iVar3 = iVar3 + 0x10;
    } while (uVar4 < 4);
  }
  return 0;
}
