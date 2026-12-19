/* @k10d cpucom_svc_register_cmds @ 0x10461e1c
 * name: verified (ROM-verified: registers all 9 commands 0x60..0x68 from ROM table 0x105a730e)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Registers all 9 CPUCOM service commands (0x60..0x68) from the ROM table at 0x105a730e.
 *   The table contains [cmd, hdr_len] pairs for each command.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_svc_register_cmds(void *raw_self)

{
  int i;
  
  init_object_with_buffer(raw_self);
  /* Register all 9 CPUCOM service commands (0x60..0x68) from ROM table 0x105a730e */
  for (i = 0; i < 9; i++) {
    cpucom_register_cmd(raw_self, (uint)*(byte *)(i * 2 + 0x105a730e/*ROM*/));
  }
  return;
}

