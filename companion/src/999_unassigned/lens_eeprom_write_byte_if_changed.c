/* @k10d lens_eeprom_write_byte_if_changed @ 0x000f279a
 * Read-before-write optimization: if current == val, return 0 (no write needed).
 * Otherwise, write val to addr and return the result of write_byte_raw.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

uint32_t lens_eeprom_write_byte_if_changed(uint32_t addr, int val)

{
  int current;
  uint32_t result;

  /* Read current value at addr */
  current = lens_eeprom_read_byte(addr);

  if (current == val) {
    /* No change needed */
    result = 0;
  } else {
    /* Write new value */
    result = lens_eeprom_write_byte_raw(addr, val);
  }

  return result;
}

