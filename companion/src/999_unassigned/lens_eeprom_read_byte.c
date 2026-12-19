/* @k10d lens_eeprom_read_byte @ 0x000f2714
 * name: verified (ROM-verified: full read, query cap + wait + read_byte_raw + finish)
 * purpose:
 *   Full lens EEPROM read: queries cap, waits for flag, reads byte at raw address,
 *   and finishes with RAM flag update.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t lens_eeprom_read_byte(uint32_t param_1)

{
  undefined4 uVar1;
  
  lens_eeprom_query_cap();
  wait_if_flag_is_two();
  uVar1 = lens_eeprom_read_byte_raw(param_1);
  set_ram_flags_and_counters();
  return uVar1;
}

