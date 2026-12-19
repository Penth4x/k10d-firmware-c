/* @k10d lens_eeprom_wait_wip_clear @ 0x000f2856
 * name: verified (ROM-verified: poll RDSR bit 0 WIP until clear)
 * purpose:
 *   Polls the lens EEPROM status register (RDSR) until bit 0 (WIP - write in progress) is clear.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void lens_eeprom_wait_wip_clear(void)

{
  uint uVar1;
  
  uVar1 = lens_eeprom_read_status_reg();
  while ((uVar1 & 1) != 0) {
    uVar1 = lens_eeprom_read_status_reg();
  }
}

