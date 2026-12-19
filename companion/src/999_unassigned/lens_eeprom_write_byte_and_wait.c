/* @k10d lens_eeprom_write_byte_and_wait @ 0x000f2782
 * name: verified (ROM-verified: write_byte_if_changed + if written, wait_wip_clear)
 * purpose:
 *   Writes a byte to the lens EEPROM if it has changed, then waits for WIP (write-in-progress)
 *   to clear. Returns true if a write was performed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

bool lens_eeprom_write_byte_and_wait(uint32_t param_x0, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = lens_eeprom_write_byte_if_changed(param_x0, param_x1);
  if (iVar1 != 0) {
    lens_eeprom_wait_wip_clear();
  }
  return iVar1 != 0;
}

