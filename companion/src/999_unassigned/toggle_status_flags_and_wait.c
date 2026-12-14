/* @k10d toggle_status_flags_and_wait @ 0x000e84da
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Modifies multiple status flag bytes and waits for a condition bit to clear before
 *   calling helper functions.
 * summary:
 *   The function sets bit 2 of DAT_00000501 and clears bit 2 of DAT_00000401, then clears
 *   specific bits in several DAT_0003cxxx globals. It conditionally calls FUN_000d60cc and
 *   check_and_clear_state_flags_000e6ca2 based on flag states. It then enters a wait loop
 *   polling DAT_0003c066 and DAT_0003c068, eventually calling call_d5678_with_0x14 and
 *   clear_status_flag_bits_000e63c2 before restoring the initial flag values.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Removing unreachable block (ram,0x000e8574) */
/* WARNING: Removing unreachable block (ram,0x000e8578) */
/* WARNING: Removing unreachable block (ram,0x000e857e) */
/* WARNING: Removing unreachable block (ram,0x000e8582) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void toggle_status_flags_and_wait(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  short sVar5;
  
  uVar2 = IO8(0x401);
  uVar3 = IO8(0x501);
  bVar1 = IO8(0x501);
  IO8(0x501) = bVar1 | 4;
  bVar1 = IO8(0x401);
  IO8(0x401) = bVar1 & 0xfb;
  IO8(0x3c068) = -1;
  IO8(0x3c067) = IO8(0x3c067) & 0xef;
  IO8(0x3c1ed) = IO8(0x3c1ed) & 0xfe;
  IO8(0x3c393) = IO8(0x3c393) & 0xfe;
  sVar5 = 3;
  do {
    if ((((IO8(0x3c066) & 2) == 0) && ((IO8(0x3c066) & 1) != 0)) && ((IO8(0x3c395) & 0x20) == 0)) {
      FUN_000d60cc();
      iVar4 = check_and_clear_state_flags_000e6ca2();
      if (iVar4 == 1) {
        FUN_000d5fbe();
      }
    }
    IO8(0x48c) = 6;
    bVar1 = IO8(0x48c);
    while ((bVar1 & 0x80) == 0) {
      if (((IO8(0x3c066) & 1) == 0) || ((IO8(0x3c393) & 1) != 0)) {
        IO8(0x3c068) = '\0';
        break;
      }
      bVar1 = IO8(0x48c);
    }
    bVar1 = IO8(0x48c);
    IO8(0x48c) = bVar1 & 0x7f;
    sVar5 = sVar5 + -1;
    if (IO8(0x3c068) == '\0') goto LAB_000e8586;
  } while (sVar5 != 0);
  if (IO8(0x3c068) == '\0') {
LAB_000e8586:
    call_d5678_with_0x14();
    IO8(0x48c) = 2;
    while ((IO8(0x3c066) & 1) != 0) {
      bVar1 = IO8(0x1);
      if ((bVar1 & 4) == 0) {
        if ((((IO8(0x3c066) & 2) == 0) && ((IO8(0x3c066) & 1) != 0)) && ((IO8(0x3c395) & 0x20) == 0)
           ) {
          FUN_000d60d6();
        }
        IO8(0x3c067) = IO8(0x3c067) | 0x10;
        break;
      }
      bVar1 = IO8(0x48c);
      if ((bVar1 & 0x80) != 0) {
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
        if (((((IO8(0x3c066) & 2) == 0) && ((IO8(0x3c066) & 1) != 0)) &&
            ((IO8(0x3c395) & 0x20) == 0)) && (iVar4 = check_and_clear_state_flags_000e6ca2(), iVar4 == 1)) {
          IO8(0x3c1ed) = IO8(0x3c1ed) | 1;
          FUN_000d5fbe();
        }
      }
    }
  }
  else if ((IO8(0x3c066) & 1) != 0) {
    clear_status_bits_and_dispatch();
  }
  IO8(0x3c1ed) = IO8(0x3c1ed) & 0xfe;
  IO8(0x501) = uVar3;
  IO8(0x401) = uVar2;
  bVar1 = IO8(0x1);
  if ((bVar1 & 7) >> 2 == 0) {
    IO8(0x3c030) = IO8(0x3c030) & 0xfb;
  }
  else {
    IO8(0x3c030) = IO8(0x3c030) | 4;
  }
  clear_status_flag_bits_000e63c2();
  return;
}
