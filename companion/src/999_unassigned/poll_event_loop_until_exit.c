/* @k10d poll_event_loop_until_exit @ 0x000ebe76
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Continuously polls status flags and calls handlers until an exit condition is met.
 * summary:
 *   The function runs an infinite loop that waits for a bit in DAT_000000cf to be set.
 *   Inside the loop, it calls dispatch_key_event and checks various status bits in
 *   DAT_00000001, DAT_0003c038, and DAT_0003c000. If specific conditions are met, it calls
 *   handle_status_flag_transition, clears bits in DAT_00000002 and DAT_0003c330, and
 *   returns. It also tracks a counter in _DAT_0003c1e8 and calls FUN_000eca86 if the
 *   counter exceeds 0x800.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void poll_event_loop_until_exit(void)

{
  byte bVar1;
  int iVar2;
  signed char cVar3;
  
  cVar3 = '\0';
  do {
    bVar1 = IO8(0xcf);
    while ((bVar1 & 4) == 0) {
      if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
         (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
        bVar1 = IO8(0x4f);
        IO8(0x4f) = bVar1 & 0xfb;
        update_status_flags_and_counters_000de274(1000);
      }
      bVar1 = IO8(0xcf);
    }
    bVar1 = IO8(0xcf);
    IO8(0xcf) = bVar1 & 0xfb;
    if (IO16(0x3c1e8) != 0xffff) {
      IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
    }
    dispatch_key_event(0x70,(uint32_t)&DAT_0003c12d);
    if ((IO8(0x3c038) & 0x20) == 0) {
      bVar1 = IO8(0x1);
      if (((bVar1 & 4) != 0) ||
         ((((bVar1 = IO8(0x1), (bVar1 & 2) != 0 && (bVar1 = IO8(0x1), (bVar1 & 1) != 0)) &&
           ((IO8(0x3c330) & 0x20) == 0)) || (iVar2 = check_and_set_flag_if_conditions_met(), iVar2 == 1)))) {
        handle_status_flag_transition();
        bVar1 = IO8(0x2);
        IO8(0x2) = bVar1 & 0xfd;
        IO8(0x3c330) = IO8(0x3c330) & 0xdf;
        return;
      }
    }
    else {
      bVar1 = IO8(0x1);
      if ((((bVar1 & 4) != 0) || (iVar2 = check_and_set_flag_if_conditions_met(), iVar2 == 1)) || ((IO8(0x3c000) & 4) != 0))
      {
        handle_status_flag_transition();
        bVar1 = IO8(0x2);
        IO8(0x2) = bVar1 & 0xfd;
        IO8(0x3c330) = IO8(0x3c330) & 0xdf;
        return;
      }
    }
    if (0x800 < IO16(0x3c1e8)) {
      iVar2 = FUN_000eca86();
      if (iVar2 == 1) {
        cVar3 = cVar3 + '\x01';
        if (cVar3 == '\n') {
          handle_status_flag_transition();
          bVar1 = IO8(0x2);
          IO8(0x2) = bVar1 & 0xfd;
          IO8(0x3c330) = IO8(0x3c330) & 0xdf;
          return;
        }
      }
      else {
        cVar3 = '\0';
      }
    }
  } while( true );
}
