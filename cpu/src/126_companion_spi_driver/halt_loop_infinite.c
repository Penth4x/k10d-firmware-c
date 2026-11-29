/* @k10d halt_loop_infinite @ 0x10439594
 * name: earlier (carried from an earlier Ghidra session, not re-verified)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * note: the "halt/infinite loop" name is a decompiler misnomer (B-7). The decompiler collapsed
 *   the companion-SPI init's completion poll into __halt() and dropped the whole body
 *   ("Removing unreachable block 0x10439610"). It actually programs the SPI block at 0x40070000,
 *   issues a start (bit7 of +0x0e), waits for ready (bit7 of +0x0c), then returns.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void halt_loop_infinite(void)

{
  volatile unsigned short *spi_regs = (volatile unsigned short *)0x40070000;

  spi_regs[0x10] = 0x0405;  /* +0x20 */
  spi_regs[0x01] = 0x043a;  /* +0x02 */
  spi_regs[0x02] = 0x0400;  /* +0x04 */
  spi_regs[0x03] = 0x0000;  /* +0x06 */
  spi_regs[0x04] = 0x0000;  /* +0x08 */
  spi_regs[0x05] = 0x0090;  /* +0x0a */
  spi_regs[0x06] = 0x0000;  /* +0x0c */
  *(volatile unsigned int *)(spi_regs + 0x0a) = 0x07ffffff;  /* +0x14, 32-bit store */
  spi_regs[0x0d] = 0x554d;  /* +0x1a */
  spi_regs[0x0e] = 0x554f;  /* +0x1c */
  spi_regs[0x0f] = 0x8888;  /* +0x1e */
  spi_regs[0x11] = 0x8888;  /* +0x22 */
  spi_regs[0x08] = 0x6a80;  /* +0x10 */
  spi_regs[0x07] = 0x0080;  /* +0x0e: assert start bit */

  /* wait for companion-SPI ready: poll bit7 of status register at +0x0c */
  while ((spi_regs[0x06] & 0x0080) != 0x0080)
    ;
}
