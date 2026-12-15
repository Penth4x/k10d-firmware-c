/* @k10d poll_status_with_retry_000e49a4 @ 0x000e49a4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Polls a status flag via update_state_flag_and_dispatch_000db35a up to four times,
 *   clearing a local bit and calling check_and_run_gated_sequence on success.
 * summary:
 *   The function first checks two flag bits in DAT_0003c036 and DAT_0003c02f, calling
 *   check_state_and_dispatch if both are clear. It then calls
 *   update_state_flag_and_dispatch_000db35a; if non-zero, it writes to DAT_00000401 and
 *   DAT_00000501, calls call_d5678_with_0x14, and enters a retry loop (max 4 iterations)
 *   that re-polls update_state_flag_and_dispatch_000db35a and calls
 *   check_and_run_gated_sequence while certain bits in DAT_0003c022 and DAT_0003c330 are
 *   clear. It clears bit 7 of DAT_0000048c each iteration and resets DAT_00000001,
 *   DAT_00000401, and DAT_00000501 before returning 1 on success or 0 on failure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t poll_status_with_retry_000e49a4(void)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  undefined4 uVar4;
  
  sVar3 = 4;
  uVar4 = 0;
  if (((BITS8(0x3c036).b0 == 0)) && ((BITS8(0x3c02f).b0 == 0))) {
    check_state_and_dispatch();
  }
  iVar2 = update_state_flag_and_dispatch_000db35a();
  if (iVar2 != 0) {
    IO8(0x401) = (IO8(0x3c034) | 0x70) ^ 0xff;
    IO8(0x501) = IO8(0x3c034);
    call_d5678_with_0x14();
    do {
      sVar3 = sVar3 + -1;
      bVar1 = IO8(0x48c);
      while ((bVar1 & 0x80) == 0) {
        iVar2 = update_state_flag_and_dispatch_000db35a();
        if (iVar2 == 0) {
          sVar3 = 0;
          break;
        }
        check_and_run_gated_sequence();
        if (((((BITS8(0x3c022).b6 != 0)) || ((IO8(0x3c330) & 1) != 0)) ||
            ((IO8(0x3c330) & 2) != 0)) ||
           (((IO8(0x3c330) & 4) != 0 || (iVar2 = test_and_clear_bit(), iVar2 != 0)))) {
          uVar4 = 1;
          sVar3 = 0;
          break;
        }
        bVar1 = IO8(0x48c);
      }
      bVar1 = IO8(0x48c);
      IO8(0x48c) = bVar1 & 0x7f;
    } while (sVar3 != 0);
    IO8(0x1) = 0;
    IO8(0x401) = 0x8f;
    IO8(0x501) = 0;
  }
  return uVar4;
}
