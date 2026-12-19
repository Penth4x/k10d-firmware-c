/* @k10d lens_eeprom_write_byte_and_wait @ 0x000f2782
 * Write byte to EEPROM if changed, then wait for WIP clear.
 * Returns true if a write was performed.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

bool lens_eeprom_write_byte_and_wait(uint32_t addr, uint32_t val)

{
  int written;

  /* Write only if value has changed (read-before-write optimization) */
  written = lens_eeprom_write_byte_if_changed(addr, val);

  /* Wait for write-in-progress to clear */
  if (written != 0) {
    lens_eeprom_wait_wip_clear();
  }

  return written != 0;
}

