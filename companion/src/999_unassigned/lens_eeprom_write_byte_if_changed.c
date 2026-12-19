/* @k10d lens_eeprom_write_byte_if_changed @ 0x000f279a
 * name: verified (ROM-verified: read-before-write skip, if current == val return 0 else write_byte_raw)
 * purpose:
 *   Read-before-write optimization: reads the current byte at param_1. If it already equals
 *   param_2, returns 0 (no write needed). Otherwise, writes param_2 to param_1 and returns
 *   the result of write_byte_raw.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t lens_eeprom_write_byte_if_changed(uint32_t param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = lens_eeprom_read_byte(param_1);
  if (iVar1 == param_2) {
    uVar2 = 0;
  }
  else {
    uVar2 = lens_eeprom_write_byte_raw(param_1,param_2);
  }
  return uVar2;
}

