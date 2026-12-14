/* @k10d process_frame_timing_state @ 0x000e719a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates timing counters and state flags based on a 32000-unit cycle and calls various
 *   subsystem handlers.
 * summary:
 *   The function manipulates several global state flags (DAT_0003c07f, DAT_0003c067,
 *   DAT_0003c1ec) and a counter (_DAT_0003c262) relative to a global value (_DAT_000000d8)
 *   with a 32000 wrap-around. It conditionally executes a loop of 97 iterations calling
 *   update_state_flags_and_status_byte and busy_wait_on_mode_flag, and branches to
 *   different handler functions (clear_bit1_of_dat_0003ce01, FUN_000d5ff0,
 *   run_state_machine_sequence) based on bit flags in DAT_0003c02f, DAT_0003c003, and
 *   DAT_0003ce01. It returns a status code (0, 1, or 2) determined by the results of
 *   update_state_flags_and_dispatch and run_gated_state_loop.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int process_frame_timing_state(void)

{
  ushort uVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  
  iVar4 = 0;
  update_bit7_from_dat_0003c00f();
  clear_state_flags_and_notify();
  IO8(0x3c07f) = IO8(0x3c07f) & 0xbf;
  if (((IO8(0x3c036) & 1) == 0) && (iVar2 = set_flag_and_call_helper_000db7a8(), iVar2 != 0)) {
    uVar3 = 0;
    do {
      uVar1 = IO16(0xd8);
      iVar2 = (uint)uVar1 - (uint)IO16(0x3c262);
      if (iVar2 < 0) {
        iVar2 = iVar2 + 32000;
      }
      update_state_flags_and_status_byte(iVar2 << 2);
      IO16(0x3c262) = IO16(0xd8);
      busy_wait_on_mode_flag(0x3ac);
      IO8(0x3c07f) = IO8(0x3c07f) | 0x40;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x61);
  }
  if ((IO8(0x3ce01) & 1) != 0) {
    clear_bit1_of_dat_0003ce01();
  }
  set_flag_and_call_helper_000d014c();
  if ((IO8(0x3c02f) & 1) == 0) {
    IO8(0x3c067) = IO8(0x3c067) | 0x40;
    if ((IO8(0x3c003) & 0x10) == 0) {
      IO8(0x3c1ec) = IO8(0x3c1ec) & 0xf7;
    }
    else {
      IO8(0x3c1ec) = IO8(0x3c1ec) | 8;
      uVar3 = IO16(0xd8);
      iVar2 = (uint)uVar3 - (uint)IO16(0x3c262);
      if (iVar2 < 0) {
        iVar2 = iVar2 + 32000;
      }
      if ((IO8(0x3c07f) & 0x40) == 0) {
        IO16(0x3c262) = (short)iVar2 * 4 + 0xa0;
      }
      else {
        IO16(0x3c262) = (ushort)(iVar2 << 2);
      }
    }
    iVar2 = update_state_flags_and_dispatch();
    if (iVar2 == 1) {
      iVar4 = 2;
    }
    if ((IO8(0x3ce01) & 2) != 0) {
      clear_bit1_of_dat_0003ce01();
    }
    IO8(0x3c067) = IO8(0x3c067) & 0xbf;
  }
  else {
    iVar4 = 2;
  }
  if (((IO8(0x3c02f) & 1) != 0) || ((IO8(0x3c391) & 2) != 0)) {
    FUN_000d5ff0();
  }
  if (iVar4 == 0) {
    iVar4 = run_gated_state_loop();
    if (iVar4 == 0) {
      FUN_000e0842();
      check_two_flags_and_return_shifted_value();
      if ((IO8(0x3c1ec) & 8) == 0) {
        uVar3 = IO16(0xd8);
        iVar4 = (uint)uVar3 - (uint)IO16(0x3c262);
        if (iVar4 < 0) {
          iVar4 = iVar4 + 32000;
        }
        IO16(0x3c262) = (short)iVar4 * 4 + 100;
      }
      IO8(0x3c02b) = IO8(0x3c02b) | 0x10;
      iVar4 = run_state_machine_sequence();
      IO8(0x3c02b) = IO8(0x3c02b) & 0xef;
      FUN_000e07d8();
    }
    else {
      iVar4 = 2;
    }
  }
  IO8(0x3c1ec) = IO8(0x3c1ec) & 0xf7;
  FUN_000cd8be();
  return iVar4;
}
