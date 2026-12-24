/* cpucom_rx_handlers.c - Companion CPUCOM RX Handlers (0x0C9xxx..0x0CAxxx)
 * Consolidated from 34 single-function .c files in companion/src/998_table_handlers/.
 * Factual/evidence-backed names: concrete actions, no domain guessing.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* @k10d FUN_000c95f8 @ 0x000c95f8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write16_3c2ca(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar1 = 4;
  iVar3 = 0;
  do {
    IO16(0x3c2ca + iVar3) =
         (*(byte *)(iVar2 + 0x3c530) & 3) + (ushort)(byte)((volatile byte *)0x3c520)[iVar2] * 4;
    IO16(0x3c2cc + iVar3) =
         (*(byte *)(iVar2 + 0x3c531) & 3) + (ushort)(byte)((volatile byte *)0x3c521)[iVar2] * 4;
    IO16(0x3c2ce + iVar3) =
         (*(byte *)(iVar2 + 0x3c532) & 3) + (ushort)(byte)((volatile byte *)0x3c522)[iVar2] * 4;
    IO16(0x3c2d0 + iVar3) =
         (*(byte *)(iVar2 + 0x3c533) & 3) + (ushort)(byte)((volatile byte *)0x3c523)[iVar2] * 4;
    iVar3 = iVar3 + 8;
    iVar2 = iVar2 + 4;
    iVar1 = iVar1 + -1;
  } while (0 < iVar1);
  return;
}

/* @k10d FUN_000c968a @ 0x000c968a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_copy_dat_3c2ca(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 8;
  do {
    (&DAT_0003c2ca)[iVar1] = *(undefined1 *)(iVar1 + 0x3c420);
    (&DAT_0003c2cb)[iVar1] = *(undefined1 *)(iVar1 + 0x3c421);
    (&DAT_0003c2cc)[iVar1] = *(undefined1 *)(iVar1 + 0x3c422);
    (&DAT_0003c2cd)[iVar1] = *(undefined1 *)(iVar1 + 0x3c423);
    iVar1 = iVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (0 < iVar2);
  return;
}

/* @k10d FUN_000c9ca6 @ 0x000c9ca6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_read_3c284(void)
{
  uint uVar1;
  
  uVar1 = (uint)IO8(0x3c284);
  if (0x3c < uVar1) {
    uVar1 = 0x3d;
  }
  (*(code *)TBL_000fa200[uVar1])();
  return;
}

/* @k10d FUN_000c9cc4 @ 0x000c9cc4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_set_3c41a_b0(void)
{
  IO8(0x3c030) = IO8(0x3c284);
  IO8(0x3c080) = IO8(0x3c285);
  IO8(0x3c000) = IO8(0x3c286);
  IO8(0x3c035) = IO8(0x3c287);
  IO8(0x3c036) = IO8(0x3c288);
  IO8(0x3c037) = IO8(0x3c289);
  IO8(0x3c043) = IO8(0x3c28b);
  IO8(0x3c044) = IO8(0x3c28c);
  BITS8(0x3c41a).b0 = 1;
  update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca652 @ 0x000ca652
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3c9(void)
{
  IO8(0x3c3c9) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000ca80e @ 0x000ca80e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3ec(void)
{
  IO8(0x3c3ec) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000ca81c @ 0x000ca81c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3ed(void)
{
  byte bVar1;
  
  IO8(0x3c3ed) = IO8(0x3c284);
  bVar1 = IO8(0x3c41d) | 0x20;
  if (2 < IO8(0x3c284)) {
    bVar1 = IO8(0x3c41d) & 0xdf;
  }
  IO8(0x3c41d) = bVar1;
  return;
}

/* @k10d FUN_000ca838 @ 0x000ca838
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3ee(void)
{
  byte bVar1;
  
  IO8(0x3c3ee) = IO8(0x3c284);
  if ((0x15 < IO8(0x3c284)) || ((bVar1 = IO8(0x3c41d) | 1, 3 < IO8(0x3c284) && (IO8(0x3c284) < 10)))
     ) {
    bVar1 = IO8(0x3c41d) & 0xfe;
  }
  IO8(0x3c41d) = bVar1;
  return;
}

/* @k10d FUN_000ca862 @ 0x000ca862
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_set_3c41d_b1(void)
{
  BITS8(0x3c41d).b1 = 1;
  IO8(0x3c3ef) = IO8(0x3c284);
  process_state_flags_and_dispatch_000cb0c6();
  if (3 < IO8(0x3c3ef)) {
    IO8(0x3c41d) = IO8(0x3c41d) & 0xfd;
  }
  return;
}

/* @k10d FUN_000ca88c @ 0x000ca88c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c4b0(void)
{
  IO8(0x3c4b0) = IO8(0x3c284);
  IO8(0x3c4b1) = IO8(0x3c285);
  IO8(0x3c4b2) = IO8(0x3c286);
  IO8(0x3c4b3) = IO8(0x3c287);
  IO8(0x3c4b4) = IO8(0x3c288);
  IO8(0x3c4b5) = IO8(0x3c289);
  IO8(0x3c4b6) = IO8(0x3c28a);
  IO8(0x3c4b7) = IO8(0x3c28b);
  IO8(0x3c4b8) = IO8(0x3c28c);
  IO8(0x3c4b9) = IO8(0x3c28d);
  IO8(0x3c4ba) = IO8(0x3c28e);
  IO8(0x3c4bb) = IO8(0x3c28f);
  IO8(0x3c4bc) = IO8(0x3c290);
  IO8(0x3c4bd) = IO8(0x3c291);
  IO8(0x3c4be) = IO8(0x3c292);
  IO8(0x3c4bf) = IO8(0x3c293);
  return;
}

/* @k10d FUN_000ca930 @ 0x000ca930
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3f2(void)
{
  IO8(0x3c3f2) = IO8(0x3c284);
  IO8(0x3c3f0) = IO8(0x3c285);
  IO8(0x3c3f1) = IO8(0x3c286);
  return;
}

/* @k10d FUN_000ca952 @ 0x000ca952
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3f3(void)
{
  IO8(0x3c3f3) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000ca96c @ 0x000ca96c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3f4(void)
{
  IO8(0x3c3f4) = IO8(0x3c284);
  IO8(0x3c3f5) = IO8(0x3c285);
  return;
}

/* @k10d FUN_000ca984 @ 0x000ca984
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3f6(void)
{
  IO8(0x3c3f6) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000ca992 @ 0x000ca992
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3f7(void)
{
  IO8(0x3c3f7) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000ca9a0 @ 0x000ca9a0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3f8(void)
{
  IO8(0x3c3f8) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000ca9ae @ 0x000ca9ae
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3f9(void)
{
  IO8(0x3c3f9) = IO8(0x3c284);
  IO8(0x3c3fa) = IO8(0x3c285);
  return;
}

/* @k10d FUN_000ca9c6 @ 0x000ca9c6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c400(void)
{
  IO8(0x3c400) = IO8(0x3c284);
  IO8(0x3c401) = IO8(0x3c285);
  return;
}

/* @k10d FUN_000ca9de @ 0x000ca9de
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c402(void)
{
  IO8(0x3c402) = IO8(0x3c284);
  IO8(0x3c403) = IO8(0x3c285);
  return;
}

/* @k10d FUN_000ca9f6 @ 0x000ca9f6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3fb(void)
{
  IO8(0x3c3fb) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000caa04 @ 0x000caa04
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3fc(void)
{
  IO8(0x3c3fc) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000caa12 @ 0x000caa12
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3fd(void)
{
  IO8(0x3c3fd) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000caa20 @ 0x000caa20
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3fe(void)
{
  IO8(0x3c3fe) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000caa2e @ 0x000caa2e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c404(void)
{
  IO8(0x3c404) = IO8(0x3c284);
  IO8(0x3c405) = IO8(0x3c285);
  return;
}

/* @k10d FUN_000caa46 @ 0x000caa46
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c406(void)
{
  IO8(0x3c406) = IO8(0x3c284);
  IO8(0x3c407) = IO8(0x3c285);
  return;
}

/* @k10d FUN_000caa5e @ 0x000caa5e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c408(void)
{
  IO8(0x3c408) = IO8(0x3c284);
  IO8(0x3c409) = IO8(0x3c285);
  return;
}

/* @k10d FUN_000caa76 @ 0x000caa76
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_set_3c4dd_b0(void)
{
  IO8(0x3c3ff) = IO8(0x3c284);
  if ((IO8(0x3c284) == '\0') || ((BITS8(0x3c391).b1 == 0))) {
    BITS8(0x3c4dd).b0 = 0;
  }
  else {
    BITS8(0x3c4dd).b0 = 1;
  }
  BITS8(0x3c41d).b3 = 0;
  return;
}

/* @k10d FUN_000caaa4 @ 0x000caaa4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_set_3c41d_b4(void)
{
  BITS8(0x3c41d).b4 = 1;
  IO8(0x3c40a) = (signed char)IO16(0x3c284);
  IO16(0x3f1be) = IO16(0x3f1be) + IO8(0x3c40a);
  check_and_run_two_routines(0x2df,IO16(0x3f1be));
  IO8(0x3c41d) = IO8(0x3c41d) & 0xef;
  return;
}

/* @k10d FUN_000caae2 @ 0x000caae2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c40b(void)
{
  IO8(0x3c40b) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000caaf0 @ 0x000caaf0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c40c(void)
{
  IO8(0x3c40c) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000caafe @ 0x000caafe
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c40d(void)
{
  IO8(0x3c40d) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000cab0c @ 0x000cab0c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c40e(void)
{
  IO8(0x3c40e) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000cab1a @ 0x000cab1a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c40f(void)
{
  IO8(0x3c40f) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000cab28 @ 0x000cab28
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void rx_handler_write_3c3ca(void)
{
  IO8(0x3c3ca) = IO8(0x3c284);
  return;
}
