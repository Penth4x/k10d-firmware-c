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
void fat_drive_desc_new(void *param_1)

{
  uint8_t *bytes;

  if ((param_1 != (void *)0x0) ||
     (param_1 = heap_alloc((void *)6), param_1 != (void *)0x0)) {
    bytes = (uint8_t *)param_1;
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
void fat_drive_desc_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d fat_drive_desc_is_valid @ 0x1047e5ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t fat_drive_desc_is_valid(char *param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((((*param_1 != '\0') && (uVar1 = 0, param_1[1] != '\0')) && (param_1[3] != '\0')) &&
     ((param_1[2] == '\0' && (param_1[5] == '\0')))) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d fat_drive_desc_is_ready @ 0x1047e61c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t fat_drive_desc_is_ready(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = fat_drive_desc_is_valid((char *)(uint32_t)param_1);
  if ((iVar1 != 0) && (*(char *)(param_1 + 4) == '\0')) {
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
uint32_t fat_drive_desc_is_present(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((*(char *)(param_1 + 1) != '\0') && (*(char *)(param_1 + 4) == '\0')) &&
     (*(char *)(param_1 + 5) == '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d fat_drive_desc_clear @ 0x1047e660
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_drive_desc_clear(uint8_t *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  return;
}

/* @k10d fat_drive_desc_reset @ 0x1047e67a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 170_settings_manager (address-natural: after fat_drive_desc_clear 0x1047e660)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_drive_desc_reset(uint8_t *param_1)

{
  *param_1 = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[5] = 0;
  return;
}
