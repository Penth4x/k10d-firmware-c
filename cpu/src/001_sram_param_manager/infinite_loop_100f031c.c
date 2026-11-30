/* @k10d infinite_loop_100f031c @ 0x100f031c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * note: B-7 misnomer — byte-identical to halt_loop_infinite (0x10439594). The decompiler
 *   collapsed the companion-SPI completion poll into __halt() and dropped the body. It programs
 *   the SPI block at 0x40070000, starts (bit7 of +0x0e), waits for ready (bit7 of +0x0c), returns.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void infinite_loop_100f031c(void)

{
  volatile unsigned short *spi16 = (volatile unsigned short *)0x40070000;
  volatile unsigned int   *spi32 = (volatile unsigned int *)0x40070000;

  spi16[0x10] = 0x405;      /* +0x20 */
  spi16[1]    = 0x43a;      /* +0x02 */
  spi16[2]    = 0x400;      /* +0x04 */
  spi16[3]    = 0;          /* +0x06 */
  spi16[4]    = 0;          /* +0x08 */
  spi16[5]    = 0x90;       /* +0x0a */
  spi16[6]    = 0;          /* +0x0c */
  spi32[5]    = 0x07ffffff; /* +0x14 */
  spi16[0xd]  = 0x554d;     /* +0x1a */
  spi16[0xe]  = 0x554f;     /* +0x1c */
  spi16[0xf]  = 0x8888;     /* +0x1e */
  spi16[0x11] = 0x8888;     /* +0x22 */
  spi16[8]    = 0x6a80;     /* +0x10 */
  spi16[7]    = 0x80;       /* +0x0e */
  while ((spi16[6] & 0x80) != 0x80)
    ; /* wait for companion-SPI ready (bit7 of +0x0c) */
}
