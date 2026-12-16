/* @k10d init_spi_register_table_15 @ 0x10439414
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_register_bank_0x50000000)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a fixed set of initialization values to memory-mapped registers in the
 *   0x50000000 block.
 * summary:
 *   The function performs a series of direct writes to global variables mapped to the
 *   0x50000000 address range, setting specific values for registers at offsets 0x100-0x10f,
 *   0x200-0x20f, and 0x300-0x30f. It does not call any other functions and returns void.
 *   The specific hardware role of this register block is not identified in the project
 *   brief or pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void init_spi_register_table_15(void)
{
  byte strap;

  /* SPI/CCD timing IC register table: each slot XX has an address byte (0x1XX),
     a data byte (0x2XX), and a control byte (0x3XX). */

  /* slot 0x9 */
  DAT_50000109 = 0;
  DAT_50000209 = 5;
  DAT_50000309 = 4;

  /* slot 0x0 */
  DAT_50000100 = 0;
  DAT_50000200 = 0;
  /* Read hardware board-revision strap pins (bits 4-7 of PDR9; DDR9=0x05 -> inputs),
     matching stock 0x1043944a..0x1043944e. */
  strap = DAT_50000109 & 0xf0;
  DAT_50000301 = 0xf;
  DAT_50000201 = 0x70;
  DAT_50000101 = 0;

  /* slot 0x2 */
  DAT_50000102 = 0;
  DAT_50000202 = 0xef;
  DAT_50000302 = 0xf7;

  /* slot 0x3 */
  DAT_50000103 = 0;
  DAT_50000203 = 0xff;
  DAT_50000303 = 0;

  /* slot 0x4 */
  DAT_50000104 = 0;
  DAT_50000204 = 0x7f;
  DAT_50000304 = 0;

  /* slot 0x5 */
  DAT_50000105 = 0;
  DAT_50000205 = 0xfe;
  DAT_50000305 = 0xec;

  /* slot 0x6 */
  DAT_50000106 = 0;
  DAT_50000206 = 0xe0;
  DAT_50000306 = 0x10;

  /* slot 0x7 */
  DAT_50000107 = 0;
  DAT_50000207 = 0x1f;

  /* slot 0x8 */
  DAT_50000108 = 0;
  DAT_50000208 = 0x7e;
  DAT_50000308 = 0xfe;

  /* slot 0xa */
  DAT_5000010a = 0;
  DAT_5000020a = 0xff;

  /* slot 0xb */
  DAT_5000010b = 0;
  DAT_5000020b = 0xff;

  /* slot 0xc */
  DAT_5000010c = 0;
  DAT_5000020c = 0xf3;
  DAT_5000030c = 0;

  /* slot 0xd: board-revision strap check (stock 0x104394d0..0x104394e8). */
  if ((strap == 0xf0) || (strap == 0x10)) {
    DAT_5000010d = 0x40;
  }
  else {
    DAT_5000010d = 0;
  }
  DAT_5000020d = 0xff;

  /* slot 0xe */
  pdr_e = 4;
  ddr_e = 0xff;

  /* slot 0xf */
  DAT_5000010f = 0;
  DAT_5000020f = 1;
}
