/* lens_eeprom_cmd.c — CPUCOM 0x67/0x68 Lens EEPROM command handlers */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

/* @k10d lens_eeprom_cmd_0x67_read @ 0x000d6894
 * CPUCOM 0x67 handler: read lens EEPROM data.
 * Clamps length to 0x42 (66 bytes), queries cap, reads bytes from source buffer
 * into destination structure at offset 4.
 * @end */
void lens_eeprom_cmd_0x67_read(void)

{
  uint i;
  int dst_off;
  byte val;

  /* Clamp transfer length to max chunk size */
  if (IO16(CPUCOM_LENS_LEN_REG) > CPUCOM_LENS_MAX_CHUNK) {
    IO16(CPUCOM_LENS_LEN_REG) = CPUCOM_LENS_MAX_CHUNK;
  }

  /* Set up TX header: [addr(2), len(2)] */
  IO16(CPUCOM_LENS_TX_HDR_ADDR) = (undefined2)IO32(CPUCOM_LENS_ADDR_REG);
  IO16(CPUCOM_LENS_TX_LEN_ADDR) = IO16(CPUCOM_LENS_LEN_REG);

  /* Query EEPROM capability (sets LENS_CAP_FLAGS_ADDR) */
  lens_eeprom_query_cap();
  cc_wait_if_flag_is_two();

  /* Read bytes into destination buffer at offset 4 */
  i = 0;
  if (IO16(CPUCOM_LENS_LEN_REG) != 0) {
    dst_off = 4;
    do {
      val = (byte)lens_eeprom_read_byte_raw(IO32(CPUCOM_LENS_ADDR_REG) + i & 0xffff);
      (&DAT_0003c2ca)[dst_off] = val;
      i++;
      dst_off++;
    } while (i < IO16(CPUCOM_LENS_LEN_REG));
  }

  lens_set_ram_flags_counters();
}

/* @k10d lens_eeprom_cmd_0x68_write @ 0x000d68fc
 * CPUCOM 0x68 handler: write lens EEPROM data.
 * Writes bytes from source buffer into destination structure at offset 4.
 * @end */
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

  lens_set_ram_flags_counters();
}
