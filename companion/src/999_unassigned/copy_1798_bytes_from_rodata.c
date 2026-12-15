/* @k10d copy_1798_bytes_from_rodata @ 0x000d55ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies 1798 bytes from a source region at offset 0xf8273 to a destination region at
 *   offset 0x3ebff.
 * summary:
 *   The function performs a byte-wise backward copy of 0x706 (1798) bytes. It reads from
 *   addresses starting at 0xf8273 and writes to addresses starting at 0x3ebff, decrementing
 *   both pointers until the counter reaches zero. No other side effects or callees are
 *   present.
 * Written by hand: copies our flasher image (ram_flasher.h) the way stock copies its 0x706 bytes from
 * 0xf8274 to 0x3ec00 -- a byte loop, last byte first.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"
#include "bits8.h"

void copy_1798_bytes_from_rodata(void)
{
  unsigned int n = FLASHER_MAX;
  do {
    n--;
    ((volatile unsigned char *)FLASHER_RUN)[n] = ((const unsigned char *)FLASHER_LOAD)[n];
  } while (n != 0);
}
