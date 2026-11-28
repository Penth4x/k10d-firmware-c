/* @k10d copy_564_bytes_to_sram @ 0x100080f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_564_bytes_to_sram(void)

{
  /* B-12: sram_dest is uint32_t* (word stride) but original uses stb (byte stride);
   * kept as-is to preserve original behaviour. */
  uint32_t *sram_dest = (uint32_t *)0x80000447;
  uint8_t  *rom_src   = (uint8_t  *)0x10008153;
  int       byte_off;

  /* Copy 564 bytes from ROM 0x10008154 down to SDRAM 0x80000448,
   * iterating from the top of the block toward the bottom. */
  byte_off = 0x234;
  do {
    sram_dest[byte_off] = rom_src[byte_off];
    byte_off--;
  } while (byte_off != 0);
}
