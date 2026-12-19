/* @k10d lens_eeprom_cmd_0x68_write @ 0x000d68fc
 * name: verified (ROM-verified: CPUCOM 0x68 handler, write bytes from 0x3c284[4..])
 * purpose:
 *   CPUCOM 0x68 handler: writes lens EEPROM data. Writes bytes from source buffer
 *   into destination structure at offset 4.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void lens_eeprom_cmd_0x68_write(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (IO16(0x3c328) != 0) {
    iVar2 = 4;
    do {
      lens_eeprom_write_byte_and_wait(IO32(0x3c324) + uVar1 & 0xffff, (&DAT_0003c284)[iVar2]);
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 1;
    } while (uVar1 < IO16(0x3c328));
  }
  set_ram_flags_and_counters();
}

