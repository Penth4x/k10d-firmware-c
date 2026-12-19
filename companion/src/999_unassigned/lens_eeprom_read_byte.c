/* @k10d lens_eeprom_read_byte @ 0x000f2714
 * Full lens EEPROM read: query cap, wait for flag, read byte at raw address,
 * finish with RAM flag update.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

uint32_t lens_eeprom_read_byte(uint32_t addr)

{
  uint32_t val;

  /* Query capability (sets LENS_CAP_FLAGS_ADDR for 25C040/25C160 mode) */
  lens_eeprom_query_cap();
  wait_if_flag_is_two();

  /* Read byte at raw address */
  val = lens_eeprom_read_byte_raw(addr);

  set_ram_flags_and_counters();
  return val;
}

