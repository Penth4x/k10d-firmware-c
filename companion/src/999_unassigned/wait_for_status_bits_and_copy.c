/* @k10d wait_for_status_bits_and_copy @ 0x000d0690
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears bit 1 of DAT_00000002, waits for bits 3 and 4 of DAT_00000070, copies 4 bytes
 *   from DAT_00000071 to DAT_0003cf00, and sets bit 3 of DAT_00000002.
 * summary:
 *   The function manipulates the global DAT_00000002 (clears bit 1, sets bit 3) and
 *   DAT_00000070 (checks bits 3 and 4 in a loop). It calls busy_wait_on_mode_flag with
 *   arguments 2 and 8, likely to trigger or wait for hardware events. It copies 4 bytes
 *   from the DAT_00000071 region into the DAT_0003cf00 buffer and returns a pointer to that
 *   buffer. The role of DAT_00000002 and DAT_00000070 is not determinable from the
 *   pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t wait_for_status_bits_and_copy(void)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uStack_18;
  uStack_18 = companion_read_ps();
  __DI();
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xf7;
  busy_wait_on_mode_flag(2);
  IO8(0x77) = 0;
  IO16(0x74) = (ushort)IO8(0x3f490);
  IO8(0x73) = 0xb2;
  IO8(0x72) = 0x13;
  IO8(0x70) = 4;
  IO8(0x77) = 2;
  IO8(0x71) = 0xff;
  iVar3 = 0;
  do {
    if (iVar3 < 3) {
      bVar1 = IO8(0x70);
      while ((bVar1 & 8) == 0) {
        bVar1 = IO8(0x70);
      }
      IO8(0x71) = 0xff;
    }
    bVar1 = IO8(0x70);
    while ((bVar1 & 0x10) == 0) {
      bVar1 = IO8(0x70);
    }
    iVar4 = iVar3 + 1;
    uVar2 = IO8(0x71);
    ((uint8_t *)&DAT_0003cf00)[iVar3] = uVar2;
    iVar3 = iVar4;
  } while (iVar4 < 4);
  busy_wait_on_mode_flag(8);
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 8;
  companion_write_ps(uStack_18);
  return IO32(0x3cf00);
}
