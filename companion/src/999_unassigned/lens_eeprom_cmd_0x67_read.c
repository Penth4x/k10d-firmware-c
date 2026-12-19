/* @k10d lens_eeprom_cmd_0x67_read @ 0x000d6894
 * name: verified (ROM-verified: CPUCOM 0x67 handler, clamp <=0x42, query cap, read bytes into 0x3c2ca[4..])
 * purpose:
 *   CPUCOM 0x67 handler: reads lens EEPROM data. Clamps length to 0x42, queries cap,
 *   reads bytes from source buffer into destination structure at offset 4.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void lens_eeprom_cmd_0x67_read(void)

{
  undefined1 uVar1;
  uint uVar2;
  int iVar3;
  
  if (0x42 < IO16(0x3c328)) {
    IO16(0x3c328) = 0x42;
  }
  IO16(0x3c2ca) = (undefined2)IO32(0x3c324);
  IO16(0x3c2cc) = IO16(0x3c328);
  lens_eeprom_query_cap();
  wait_if_flag_is_two();
  uVar2 = 0;
  if (IO16(0x3c328) != 0) {
    iVar3 = 4;
    do {
      uVar1 = lens_eeprom_read_byte_raw(IO32(0x3c324) + uVar2 & 0xffff);
      (&DAT_0003c2ca)[iVar3] = uVar1;
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 1;
    } while (uVar2 < IO16(0x3c328));
  }
  set_ram_flags_and_counters();
}

