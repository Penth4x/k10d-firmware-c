/* @k10d update_status_word_bits_10440498 @ 0x10440498
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a value to an object field and sets specific bits in two dereferenced
 *   status/control words.
 * summary:
 *   The function stores param_2 into the object at offset 0x30. It then modifies two 16-bit
 *   values pointed to by pointers at offsets 0x20 and 0x28, setting bits 0x200, 1, and
 *   0x80, and copying specific bit ranges from param_2 into the target words. No callees
 *   are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void update_status_word_bits_10440498(void *spi_desc, int mode)

{
  *(ushort *)((int)spi_desc + 0x30) = (ushort)mode;

  /* keep bit 2, force bit 9 (0x200) in the status word */
  **(ushort **)((int)spi_desc + 0x20) = **(ushort **)((int)spi_desc + 0x20) & 4 | 0x200;

  /* copy bits 13-15 from mode into the status word */
  **(ushort **)((int)spi_desc + 0x20) = **(ushort **)((int)spi_desc + 0x20) | (ushort)mode & 0xe000;

  /* set bit 0 unless mode is exactly 0xa000 */
  if (mode != 0xa000) {
    **(ushort **)((int)spi_desc + 0x20) = **(ushort **)((int)spi_desc + 0x20) | 1;
  }

  /* copy bits 0-3 from mode into the status byte */
  **(byte **)((int)spi_desc + 0x28) = **(byte **)((int)spi_desc + 0x28) | (byte)mode & 0xf;

  /* force bit 7 (0x80) in the status byte */
  **(byte **)((int)spi_desc + 0x28) = **(byte **)((int)spi_desc + 0x28) | 0x80;
}
