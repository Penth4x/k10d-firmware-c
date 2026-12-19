/* @k10d lens_eeprom_cmd_0x68_write @ 0x000d68fc
 * CPUCOM 0x68 handler: write lens EEPROM data.
 * Writes bytes from source buffer into destination structure at offset 4.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

void lens_eeprom_cmd_0x68_write(void)

{
  uint i;
  int src_off;

  /* Write bytes from source buffer at offset 4 */
  i = 0;
  if (IO16(CPUCOM_LENS_LEN_REG) != 0) {
    src_off = 4;
    do {
      lens_eeprom_write_byte_and_wait(IO32(CPUCOM_LENS_ADDR_REG) + i & 0xffff, (&DAT_0003c284)[src_off]);
      i++;
      src_off++;
    } while (i < IO16(CPUCOM_LENS_LEN_REG));
  }

  set_ram_flags_and_counters();
}

