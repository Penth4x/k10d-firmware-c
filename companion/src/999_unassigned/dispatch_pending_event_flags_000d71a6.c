/* @k10d dispatch_pending_event_flags_000d71a6 @ 0x000d71a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Checks two 8-bit flag registers and calls a specific handler for each set bit, clearing
 *   the bit before dispatch.
 * summary:
 *   The function iterates through bits 0-7 of DAT_0003c33b and DAT_0003c33a. For each set
 *   bit, it clears the bit in the register and invokes a corresponding callee function
 *   (e.g., FUN_000d6396 for bit 0 of the first register). Some branches also update state
 *   variables like _DAT_0003c2ca or manipulate stack values before calling the handler. The
 *   pattern is consistent with a software interrupt or event queue dispatcher.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_pending_event_flags_000d71a6(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined4 uVar7;
  
  if ((IO8(0x3c33b) & 1) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xfe;
    FUN_000d6396();
  }
  if ((IO8(0x3c33b) & 2) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xfd;
    call_d5afc_with_0xc1();
  }
  if ((IO8(0x3c33b) & 4) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xfb;
    clear_low_nibble_and_write();
    uVar2 = IO16(0x3c2ca);
    IO16(0x3c2ca) = IO16(0x3c2ca) & 0xff;
    bVar1 = IO8(0x5);
    if ((bVar1 & 0x20) != 0) {
      IO8(0x3c2cb) = (undefined1)uVar2;
      IO16(0x3c2ca) = CONCAT11(2,IO8(0x3c2cb));
    }
    bVar1 = IO8(0x5);
    if ((bVar1 & 0x40) == 0) {
      IO16(0x3c2ca) = IO16(0x3c2ca) | 0x100;
    }
    FUN_000d63b2();
  }
  if ((IO8(0x3c33b) & 8) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xf7;
    IO16(0x3c2ca) = IO16(0x3c404);
    call_subroutine_with_arg_0xc3();
  }
  if ((IO8(0x3c33b) & 0x10) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xef;
    update_low_address_byte_state();
    configure_timer_channels();
    update_two_counter_deltas();
    FUN_000d63ce();
  }
  if ((IO8(0x3c33b) & 0x20) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xdf;
    lens_update_state_machine_flags();
    afs_dispatch_state_transition_3();
    call_d5afc_with_0xc5();
  }
  if ((IO8(0x3c33b) & 0x40) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xbf;
    afs_dispatch_status_and_write_nibbles();
    process_camera_state_flags_000c4a56();
    cc_call_subroutine_with_ten();
    afs_dispatch_mode_transition_sequence();
    cc_call_subroutine_with_ten();
    afs_dispatch_status_and_write_nibbles();
    process_camera_state_flags_000c4a56();
    cc_call_subroutine_with_ten();
    afs_dispatch_mode_transition_sequence();
    FUN_000d63ea();
  }
  if ((IO8(0x3c33b) & 0x80) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0x7f;
    lens_call_four_helpers_seq1();
    FUN_000d63f8();
  }
  if ((IO8(0x3c33a) & 1) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0xfe;
    uVar3 = lens_set_0_b6(IO8(0x3c40b));
    IO16(0x3c2ca) = CONCAT11(uVar3,IO8(0x3c2cb));
    FUN_000d6406();
  }
  if ((IO8(0x3c33a) & 2) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0xfd;
    IO16(0x3c21e) = (ushort)IO8(0x3c40c);
    me_set_79_b7();
    IO16(0x3c2ca) = IO16(0x3c210);
    FUN_000d6414();
  }
  if ((IO8(0x3c33a) & 4) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0xfb;
    uVar7 = companion_read_ps();
    __DI();
    IO16(0x3c2ca) = afs_dispatch_command_by_index(IO8(0x3c40d));
    companion_write_ps(uVar7);
    FUN_000d6422();
  }
  if ((IO8(0x3c33a) & 8) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0xf7;
    FUN_000d73f2();
    call_d5afc_with_0xcb();
  }
  if ((IO8(0x3c33a) & 0x10) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0xef;
    lens_set_6_b6_1();
    process_camera_state_flags_000c4a56();
    IO16(0x3c2ca) = *(ushort *)((uint)IO8(0x3c40f) * 4 + 0x3c500);
    IO16(0x3c2cc) = *(undefined2 *)(((uint)IO8(0x3c40f) * 2 + 1) * 2 + 0x3c500);
    FUN_000d643e();
  }
  if ((IO8(0x3c33a) & 0x80) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0x7f;
    IO16(0x3c2ca) = CONCAT11(IO8(0x3c3ca),IO8(0x3c2cb));
    FUN_000d644c();
  }
  return;
}
