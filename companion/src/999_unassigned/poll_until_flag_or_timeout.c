/* @k10d poll_until_flag_or_timeout @ 0x000dba96
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls a status flag via a helper function up to 8000 times, returning success if the
 *   flag is set.
 * summary:
 *   Checks a bit in DAT_0003c036; if clear, initializes DAT_0003c198 and loops calling
 *   update_state_flag_and_dispatch_000db35a and FUN_000d5642(1) up to 8000 times. Exits
 *   early if bit 2 of DAT_0003c198 is set, returning 0 (failure) in that case, or 1
 *   (success) if the loop completes. Also clears bits 0-1 of DAT_0000000b and sets specific
 *   values in DAT_0000013a-c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t poll_until_flag_or_timeout(void)

{
  byte bVar1;
  ushort uVar2;
  undefined4 uVar3;
  
  uVar3 = 1;
  uVar2 = 0;
  if ((IO8(0x3c036) & 1) == 0) {
    IO8(0x3c198) = 0;
    do {
      update_state_flag_and_dispatch_000db35a();
      if ((IO8(0x3c198) & 4) != 0) {
        uVar3 = 0;
        break;
      }
      FUN_000d5642(1);
      uVar2 = uVar2 + 1;
    } while (uVar2 < 8000);
    bVar1 = IO8(0xb);
    IO8(0xb) = bVar1 & 0xfe;
    bVar1 = IO8(0xb);
    IO8(0xb) = bVar1 & 0xfd;
    IO16(0x13e) = 0x200;
    bVar1 = IO16(0x13e);
    IO16(0x13e) = bVar1 & 0x7f;
    IO16(0x13a) = 0x3c0;
    IO16(0x13c) = 0x2f;
  }
  return uVar3;
}
