/* @k10d process_camera_state_update @ 0x000eb706
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates camera state flags and dispatches to specific handler functions based on
 *   current mode and status bits.
 * summary:
 *   The function checks global state flags (DAT_0003c396, DAT_0003f3e1) and waits for
 *   specific bits in DAT_0000004f. It sets bit 3 of DAT_0003c1ed and clears _DAT_0003c1e8.
 *   Depending on the value of DAT_0003c564, it branches into two main paths, calling
 *   various unverified functions (e.g., poll_flag_and_delay,
 *   process_status_flag_transition) and managing timeout-like delays via
 *   update_status_flags_and_counters_000de274. It also handles specific conditions related
 *   to DAT_0003c493 and DAT_0003c214 to trigger further state changes or calls.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_camera_state_update(void)

{
  bool bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = false;
  if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
    bVar2 = IO8(0x4f);
    while ((bVar2 & 4) == 0) {
      bVar2 = IO8(0x4f);
    }
    bVar2 = IO8(0x4f);
    IO8(0x4f) = bVar2 & 0xfb;
    update_status_flags_and_counters_000de274(1000);
  }
  FUN_000eb9a4();
  BITS8(0x3c1ed).b3 = 1;
  IO16(0x3c1e8) = 0;
  if (IO8(0x3c564) < 0x81) {
    poll_flag_and_delay();
    copy_global_and_call_helper();
    if ((BITS8(0x3c58b).b3 == 0)) {
      FUN_000ed8b8();
    }
    if (((IO8(0x3c214) & 8) != 0) && ((BITS8(0x3f3e1).b1 != 0))) {
      bVar2 = IO8(0x1);
      while (((bVar2 & 2) != 0 && (bVar2 = IO8(0x1), (bVar2 & 4) == 0))) {
        FUN_000d5642(10);
        bVar2 = IO8(0x1);
        if ((bVar2 & 8) == 0) {
          BITS8(0x3c030).b3 = 0;
          FUN_000d5fbe();
          FUN_000d5642(10);
          bVar2 = IO8(0x1);
          while ((bVar2 & 8) == 0) {
            bVar2 = IO8(0x1);
          }
        }
        bVar2 = IO8(0x1);
      }
    }
    check_state_and_call_subroutine();
    if ((BITS8(0x3c181).b6 == 0)) {
      if ((IO8(0x3c493) == '\x15') || ((IO8(0x3c493) == '\t' && ((BITS8(0x3c588).b5 == 0))))) {
        if ((BITS8(0x3c589).b6 == 0)) {
          FUN_000ec718();
        }
      }
      else if ((((IO8(0x3c493) == '\0') && ((BITS8(0x3c588).b5 == 0))) &&
               ((BITS8(0x3c588).b6 == 0))) || ((IO8(0x3c492) == '\0' || (IO8(0x3c492) == '\f'))))
      {
        FUN_000ec986();
      }
    }
    if ((IO8(0x3c214) & 2) == 0) {
      process_status_flag_transition();
      write_masked_field_and_call_two_routines(6,IO8(0x3c007) | 1);
      bVar2 = IO8(0xcf);
      while ((bVar2 & 4) == 0) {
        if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
           (bVar2 = IO8(0x4f), (bVar2 & 4) != 0)) {
          bVar2 = IO8(0x4f);
          IO8(0x4f) = bVar2 & 0xfb;
          update_status_flags_and_counters_000de274(1000);
        }
        bVar2 = IO8(0xcf);
      }
      bVar2 = IO8(0xcf);
      IO8(0xcf) = bVar2 & 0xfb;
      FUN_000ed66c();
      if ((BITS8(0x3c4de).b0 == 0)) {
        wait_for_condition_with_timeout();
      }
      else {
        if (IO8(0x3c060) == '\x03') {
          write_masked_field_and_call_two_routines(0xf,1);
        }
        else {
          write_masked_field_and_call_two_routines(0xf,7);
        }
        branch_on_two_flag_bits();
      }
    }
    else {
      FUN_000ed620();
      bVar2 = IO8(0x2);
      IO8(0x2) = bVar2 & 0xfd;
    }
  }
  else {
    bVar2 = IO8(0xcf);
    while ((bVar2 & 4) == 0) {
      if (((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
          (bVar2 = IO8(0x4f), (bVar2 & 4) != 0)) && (!bVar1)) {
        uVar3 = IO16(0xca);
        if (uVar3 < 800) {
          bVar2 = IO8(0x4f);
          IO8(0x4f) = bVar2 & 0xfb;
          bVar1 = true;
        }
        else {
          bVar2 = IO8(0x4f);
          IO8(0x4f) = bVar2 & 0xfb;
          update_status_flags_and_counters_000de274(1000);
        }
      }
      bVar2 = IO8(0xcf);
    }
    if (((IO8(0x3c214) & 8) != 0) && ((BITS8(0x3f3e1).b1 != 0))) {
      bVar2 = IO8(0x1);
      while (((bVar2 & 2) != 0 && (bVar2 = IO8(0x1), (bVar2 & 4) == 0))) {
        FUN_000d5642(10);
        bVar2 = IO8(0x1);
        if ((bVar2 & 8) == 0) {
          BITS8(0x3c030).b3 = 0;
          FUN_000d5fbe();
          FUN_000d5642(10);
          bVar2 = IO8(0x1);
          while ((bVar2 & 8) == 0) {
            bVar2 = IO8(0x1);
          }
        }
        bVar2 = IO8(0x1);
      }
    }
    BITS8(0x2).b1 = 0;
    if (bVar1) {
      bVar2 = IO8(0x4f);
      IO8(0x4f) = bVar2 & 0xfb;
      set_three_byte_flags_000ecde4();
      update_status_flags_and_counters_000de274(1000);
    }
  }
  return;
}
