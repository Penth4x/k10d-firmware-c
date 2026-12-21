/* ---------------------------------------------------------------------------
 * fat_drive_desc.c — FatDriveDesc (6-byte drive descriptor), 7 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_drive_desc.h"

/* @k10d fat_drive_desc_new @ 0x1047e5a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_drive_desc_new(FatDriveDesc *self)

{
  uint8_t *bytes;

  if ((self != NULL) ||
     (self = (FatDriveDesc *)heap_alloc((void *)sizeof(FatDriveDesc)), self != NULL)) {
    bytes = self->b;
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
    bytes[3] = 0;
    bytes[4] = 0;
    bytes[5] = 0;
  }
  return;
}

/* @k10d fat_drive_desc_delete @ 0x1047e5d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_drive_desc_delete(FatDriveDesc *self, uint flags)

{
  if ((self != NULL) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d fat_drive_desc_is_valid @ 0x1047e5ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t fat_drive_desc_is_valid(FatDriveDesc *self)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((((self->b[0] != '\0') && (uVar1 = 0, self->b[1] != '\0')) && (self->b[3] != '\0')) &&
     ((self->b[2] == '\0' && (self->b[5] == '\0')))) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d fat_drive_desc_is_ready @ 0x1047e61c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t fat_drive_desc_is_ready(FatDriveDesc *self)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = fat_drive_desc_is_valid(self);
  if ((iVar1 != 0) && (self->b[4] == '\0')) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d fat_drive_desc_is_present @ 0x1047e63e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 170_settings_manager (address-natural: after fat_drive_desc_is_ready 0x1047e61c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t fat_drive_desc_is_present(FatDriveDesc *self)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((self->b[1] != '\0') && (self->b[4] == '\0')) &&
     (self->b[5] == '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d fat_drive_desc_clear @ 0x1047e660
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_drive_desc_clear(FatDriveDesc *self)

{
  self->b[0] = 0;
  self->b[1] = 0;
  self->b[2] = 0;
  self->b[3] = 0;
  self->b[4] = 0;
  self->b[5] = 0;
  return;
}

/* @k10d fat_drive_desc_reset @ 0x1047e67a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 170_settings_manager (address-natural: after fat_drive_desc_clear 0x1047e660)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_drive_desc_reset(FatDriveDesc *self)

{
  self->b[0] = 0;
  self->b[2] = 0;
  self->b[3] = 0;
  self->b[5] = 0;
  return;
}
