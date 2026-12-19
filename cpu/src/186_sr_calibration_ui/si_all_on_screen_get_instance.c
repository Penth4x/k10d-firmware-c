/* @k10d si_all_on_screen_get_instance @ 0x1048a800
 * name: verified (ROM-verified: cls_105b3a84, SI_ALL_ON Superimpose Screen singleton)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Returns the singleton instance of cls_105b3a84 (SI_ALL_ON Superimpose Screen).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t si_all_on_screen_get_instance(void)

{
  if (_DAT_80048db4/*SDRAM*/ == 0) {
    _DAT_80048db4/*SDRAM*/ = 1;
     si_all_on_screen_new((cls_105b3a84 *)0x80048d48/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010414/*SDRAM*/);
  }
  return 0x80048d48/*SDRAM*/;
}
