/* @k10d initialize_peripheral_register_block @ 0x100f00a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void initialize_peripheral_register_block(void)
{
  byte strap;

  /* Block 1 (0x50000100): offset 9 = 0 */
  DAT_50000109 = 0;

  /* Block 2 (0x50000200): offset 9 = 5 */
  DAT_50000209 = 5;

  /* Block 3 (0x50000300): offset 9 = 4 */
  DAT_50000309 = 4;

  /* Offset 0: all three blocks zeroed */
  DAT_50000100 = 0;
  DAT_50000200 = 0;

  /* Read hardware board-revision strap pins (bits 4-7 of PDR9; DDR9=0x05 -> inputs).
     Stock 0x100f00dc..0x100f0102 checks (strap == 0xf0 || strap == 0x10) before offset 1
     (both branches write identical values 0/0x70/0xf) and again at offset 13 (0x40 vs 0). */
  strap = DAT_50000109 & 0xf0;
  DAT_50000301 = 0xf;
  DAT_50000201 = 0x70;
  DAT_50000101 = 0;

  /* Offset 2 */
  DAT_50000102 = 0;
  DAT_50000202 = 0xef;
  DAT_50000302 = 0xf7;

  /* Offset 3 */
  DAT_50000103 = 0;
  DAT_50000203 = 0xff;
  DAT_50000303 = 0;

  /* Offset 4 */
  DAT_50000104 = 0;
  DAT_50000204 = 0x7f;
  DAT_50000304 = 0;

  /* Offset 5 */
  DAT_50000105 = 0;
  DAT_50000205 = 0xfe;
  DAT_50000305 = 0xec;

  /* Offset 6 */
  DAT_50000106 = 0;
  DAT_50000206 = 0xe0;
  DAT_50000306 = 0x10;

  /* Offset 7 */
  DAT_50000107 = 0;
  DAT_50000207 = 0x1f;

  /* Offset 8 */
  DAT_50000108 = 0;
  DAT_50000208 = 0x7e;
  DAT_50000308 = 0xfe;

  /* Offset 10 (0x0a) */
  DAT_5000010a = 0;
  DAT_5000020a = 0xff;

  /* Offset 11 (0x0b) */
  DAT_5000010b = 0;
  DAT_5000020b = 0xff;

  /* Offset 12 (0x0c) */
  DAT_5000010c = 0;
  DAT_5000020c = 0xf3;

  /* Offset 13 (0x0d): board-revision strap check (stock 0x100f0162..0x100f017a). */
  DAT_5000030c = 0;
  if ((strap == 0xf0) || (strap == 0x10)) {
    DAT_5000010d = 0x40;
  }
  else {
    DAT_5000010d = 0;
  }
  DAT_5000020d = 0xff;

  /* Offset 14 (0x0e) */
  pdr_e = 4;
  ddr_e = 0xff;

  /* Offset 15 (0x0f) */
  DAT_5000010f = 0;
  DAT_5000020f = 1;
}
