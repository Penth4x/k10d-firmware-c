/* @k10d body_eeprom_editor_get_instance @ 0x10489d88
 * name: verified (ROM-verified: cls_105b3998 URA3 Body EEPROM Hex Editor controller, get-or-create singleton at 0x80048d44)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Get-or-create singleton instance of cls_105b3998 (URA3 Body EEPROM Hex Editor controller) at 0x80048d44.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t body_eeprom_editor_get_instance(void)

{
  if (iRam80048d44 == 0) {
    iRam80048d44 = 1;
    body_eeprom_editor_new((cls_105b3998 *)0x80048cbc/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010400/*SDRAM*/);
  }
  return 0x80048cbc/*SDRAM*/;
}
