/* @k10d poll_status_and_clear_flags @ 0x000d0e62
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status function in a loop while specific global flags are set, clearing them
 *   upon a zero return.
 * summary:
 *   The function checks two global flags (DAT_0003ce06 and DAT_0003ce62) before entering a
 *   loop. It repeatedly calls poll_event_and_dispatch_000cbe84 and
 *   update_state_flag_and_dispatch_000db35a, manipulating bits in DAT_000000d1 and
 *   DAT_000000f6. If update_state_flag_and_dispatch_000db35a returns 0, it calls
 *   FUN_000d0eea and clears bit 1 of DAT_0003ce62. The loop exits if the initial flags
 *   change or if poll_event_and_dispatch_000cbe84 returns non-zero.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint8_t poll_status_and_clear_flags(uint32_t param_1)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  
  uVar2 = 0;
  if (((IO8(0x3ce06) & 1) == 0) && ((IO8(0x3ce62) & 7) != 0)) {
    while (iVar3 = poll_event_and_dispatch_000cbe84(param_1,1), uVar2 = IO8(0x3ce10), iVar3 == 0) {
      __set_il(0x14);
      bVar1 = IO8(0xd1);
      IO8(0xd1) = bVar1 & 0xfe;
      bVar1 = IO8(0xf6);
      IO8(0xf6) = bVar1 & 0x7f;
      iVar3 = update_state_flag_and_dispatch_000db35a();
      if (iVar3 == 0) {
        FUN_000d0eea();
        IO8(0x3ce62) = IO8(0x3ce62) & 0xfd;
        IO8(0x3ce10) = (undefined1)param_1;
      }
      __set_il(0x15);
      bVar1 = IO8(0xd1);
      IO8(0xd1) = bVar1 | 1;
      bVar1 = IO8(0xf6);
      IO8(0xf6) = bVar1 | 0x80;
      if (IO8(0x3ce64) == '\0') {
        IO8(0x3ce64) = IO8(0x3c19a);
      }
      if ((IO8(0x3ce06) & 1) != 0) {
        return 0;
      }
      if ((IO8(0x3ce62) & 7) == 0) {
        return 0;
      }
    }
  }
  return uVar2;
}
