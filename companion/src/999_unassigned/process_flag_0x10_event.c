/* @k10d process_flag_0x10_event @ 0x000e37a8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Handles a state transition triggered by bit 4 of DAT_0003c038, updating related status
 *   flags and calling helper routines.
 * summary:
 *   The function checks if bit 4 (0x10) of DAT_0003c038 is set. If so, it modifies
 *   DAT_00000501 and DAT_00000401, calls write_masked_field_and_call_two_routines and
 *   call_d5678_with_0x14, and potentially enters a loop that calls forward_byte_with_flag
 *   with values from a table at 0xfc5e0. It updates bits in DAT_0003c030 and DAT_0003c038
 *   based on the state of _DAT_00000001 and other flags. Finally, it restores the original
 *   values of DAT_00000501 and DAT_00000401 and calls
 *   write_masked_field_and_call_two_routines again.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_flag_0x10_event(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  iVar5 = 1;
  uVar6 = 0;
  if ((IO8(0x3c038) & 0x10) != 0) {
    uVar2 = IO8(0x401);
    uVar3 = IO8(0x501);
    bVar1 = IO8(0x501);
    IO8(0x501) = bVar1 | 4;
    bVar1 = IO8(0x401);
    IO8(0x401) = bVar1 & 0xfb;
    bVar1 = IO8(0x501);
    IO8(0x501) = bVar1 | 2;
    bVar1 = IO8(0x401);
    IO8(0x401) = bVar1 & 0xfd;
    write_masked_field_and_call_two_routines(6,0xf);
    call_d5678_with_0x14();
    call_d5678_with_0x14();
    FUN_000e2fc2(0);
    if (IO8(0x3c3ee) == '\n') {
      iVar4 = set_flag_and_call_helper_000db7a8();
      if (iVar4 != 0) {
        call_d5642_with_100();
      }
      if (((IO8(0x3c038) & 0x10) != 0) && (bVar1 = IO8(0x1), (bVar1 & 4) == 0)) {
        bVar1 = IO8(0x1);
        while ((bVar1 & 2) != 0) {
          forward_byte_with_flag(*(ushort *)(((uint8_t *)&DAT_000fc5e0) + iVar5 * 2) & 0x7fff);
          iVar5 = iVar5 + 1;
          if (iVar5 == 0xc) {
            iVar5 = 1;
          }
          FUN_000d5642(1);
          uVar7 = uVar6 + 1;
          uVar6 = uVar7 & 0xffff;
          if ((uVar7 & 0x7f) == 0x7f) {
            FUN_000e2fc2(0);
            if (((IO8(0x3c000) & 0x80) != 0) || (bVar1 = IO8(0x1), (bVar1 & 2) == 0)) {
              bVar1 = IO8(0x1);
              if ((bVar1 & 3) >> 1 == 0) {
                IO8(0x3c030) = IO8(0x3c030) & 0xfd;
              }
              else {
                IO8(0x3c030) = IO8(0x3c030) | 2;
              }
              FUN_000d5fbe();
            }
            bVar1 = IO8(0x1);
            if ((bVar1 & 4) != 0) {
              IO8(0x3c41d) = IO8(0x3c41d) & 0xfe;
              IO8(0x3c038) = IO8(0x3c038) & 0xef;
            }
            if ((IO8(0x3c41d) & 1) == 0) {
              IO8(0x3c038) = IO8(0x3c038) & 0xef;
            }
          }
          if (((IO8(0x3c038) & 0x10) == 0) || (bVar1 = IO8(0x1), (bVar1 & 4) != 0)) break;
          bVar1 = IO8(0x1);
        }
      }
      IO8(0x3c41d) = IO8(0x3c41d) & 0xfe;
      IO8(0x3c038) = IO8(0x3c038) & 0xef;
      clear_state_flags_and_notify();
      write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a) & 2);
    }
    else {
      IO8(0x3c038) = IO8(0x3c038) & 0xef;
      clear_state_flags_and_notify();
      write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a) & 2);
    }
    IO8(0x501) = uVar3;
    IO8(0x401) = uVar2;
    bVar1 = IO8(0x1);
    if ((bVar1 & 7) >> 2 == 0) {
      IO8(0x3c030) = IO8(0x3c030) & 0xfb;
    }
    else {
      IO8(0x3c030) = IO8(0x3c030) | 4;
    }
    bVar1 = IO8(0x1);
    if ((bVar1 & 3) >> 1 == 0) {
      IO8(0x3c030) = IO8(0x3c030) & 0xfd;
    }
    else {
      IO8(0x3c030) = IO8(0x3c030) | 2;
    }
    write_masked_field_and_call_two_routines(6,0);
  }
  return;
}
