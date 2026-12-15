/* @k10d copy_rodata_to_sram_10008114 @ 0x10008114
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Copies a 5000-byte block from ROM to SDRAM.
 * summary:
 *   Performs a byte-wise loop copying 0x137e bytes from the read-only data section at
 *   0x10008387 to the SDRAM location at 0x8000067b. This is a standard initialization
 *   routine for loading kernel data structures or lookup tables into writable memory. No
 *   other functions are called.
 * Written by hand: copies the WHOLE RAM update flasher (cpu/src/000_ram_flasher, section FLASHER) from
 *   _ROM_FLASHER to RAM 0x80000448, FLASHER_MAX bytes (its flash slot at 0x10000200). Stock copied its own
 *   flasher in two pieces (0x234 + 0x137E bytes); after either routine every flasher routine is in RAM.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
extern const uint8_t ROM_FLASHER[];   /* linker: ROM image of the FLASHER transfer section */
#define FLASHER_RUN 0x80000448u
#define FLASHER_MAX 0x15B4u               /* stock's flasher span 0x80000448..0x800019FB: its font + strings follow at 0x800019FC (copy_0x28c3_bytes_to_low_memory) */

void copy_rodata_to_sram_10008114(void)
{
  unsigned int n = FLASHER_MAX;
  do {
    n--;
    ((volatile uint8_t *)FLASHER_RUN)[n] = ROM_FLASHER[n];
  } while (n != 0);
}
