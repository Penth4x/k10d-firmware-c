/* @k10d retry_two_times_and_return_status @ 0x000e17b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Attempts an operation up to two times, setting a failure flag if both attempts fail,
 *   and returns a status byte.
 * summary:
 *   The function stores param_1 into DAT_0003c121 and clears bits in bRam00000000. It
 *   enters a loop that runs at most twice, calling update_state_and_wait_flag(param_1) and
 *   checking DAT_0003c122 for a non-zero result. If the loop exhausts its retries (sVar2 ==
 *   0), it sets bit 3 of DAT_0003c123; otherwise it clears it. Finally, it adjusts
 *   DAT_0003c122 based on param_1 and the result of poll_status_flag_and_set_ready before
 *   returning it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

signed char retry_two_times_and_return_status(uint param_1)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  
  IO8(0x3c121) = (undefined1)param_1;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 2;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  sVar3 = 2;
  do {
    IO8(0x420) = 0;
    bVar1 = IO8(0x400);
    IO8(0x400) = bVar1 & 0xfb;
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xfd;
    busy_wait_on_mode_flag(0x50);
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 2;
    IO8(0x420) = 2;
    IO8(0x3c122) = '\0';
    update_state_and_wait_flag(param_1);
    sVar3 = sVar3 + -1;
    if (IO8(0x3c122) == '\0') break;
  } while (sVar3 != 0);
  if (sVar3 == 0) {
    IO8(0x3c123) = IO8(0x3c123) | 8;
  }
  else {
    IO8(0x3c123) = IO8(0x3c123) & 0xf7;
  }
  if (param_1 < 0xf0) {
    iVar2 = poll_status_flag_and_set_ready();
    if (iVar2 != 0) {
      if ((IO8(0x3c122) == '\x04') && ((param_1 == 0x6d || (param_1 == 0xef)))) {
        IO8(0x3c122) = '\a';
      }
      IO8(0x3c122) = IO8(0x3c122) + '0';
    }
  }
  else if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + '0';
  }
  return IO8(0x3c122);
}
