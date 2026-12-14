/* @k10d process_camera_state_flags_000da058 @ 0x000da058
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates internal state variables and conditionally calls subsystem handlers based on
 *   flag bits in DAT_0003c396 and DAT_0003f3e1.
 * summary:
 *   The function clears bit 1 of DAT_0003c184 and copies several bytes from
 *   DAT_0003c564-0x0003c566 and DAT_0003c48a into DAT_0003c6f8-0x0003c6fc. It then checks a
 *   combination of flags in DAT_0003c396, DAT_0003f3e1, and DAT_0003c193 to conditionally
 *   call set_two_byte_state_pair_000ecd6c and initialize_state_block. Later, it checks
 *   DAT_0003c036 and DAT_0003c493 to potentially clear bit 6 of DAT_00000006 and call
 *   FUN_000db280. Finally, it sets bit 7 of DAT_0003c588, calls clear_dat_0003c180_block
 *   and FUN_000c209e, clears bit 7, and conditionally calls busy_wait_on_mode_flag,
 *   FUN_000dabc8, and either process_key_event or build_control_word_and_wait based on
 *   DAT_0003c492.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_camera_state_flags_000da058(void)

{
  byte bVar1;
  ushort uVar2;
  bool bVar3;
  
  bVar3 = false;
  IO8(0x3c184) = IO8(0x3c184) & 0xfe;
  IO8(0x3c6f8) = IO8(0x3c564);
  IO8(0x3c6f9) = IO8(0x3c565);
  IO8(0x3c6fa) = IO8(0x3c566);
  IO8(0x3c6fb) = IO8(0x3c48a);
  IO8(0x3c6fc) = (undefined1)((int)(uint)IO16(0x3c5a0) >> 2);
  if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) && ((IO8(0x3c193) & 1) != 0)) {
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c268) = (uint)uVar2 << 2;
    set_two_byte_state_pair_000ecd6c();
    initialize_state_block(IO32(0x3c268));
  }
  dispatch_mode_transition_sequence();
  if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) && ((IO8(0x3c193) & 1) != 0)) {
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    set_three_byte_flags_000ecde4();
    set_two_byte_state_pair_000ecd6c();
    initialize_state_block(IO32(0x3c27c));
  }
  if (((IO8(0x3c036) & 1) == 0) && ((IO8(0x3c493) == '\t' || (IO8(0x3c493) == '\x15')))) {
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 & 0xbf;
    FUN_000db280();
    if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      IO8(0xd7) = 0x13;
      uVar2 = IO16(0xd4);
      IO32(0x3c27c) = (uint)uVar2 << 2;
      set_two_byte_state_pair_000ecd6c();
      initialize_state_block(IO32(0x3c27c));
    }
    clamp_and_load_table_value();
    if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      IO8(0xd7) = 0x13;
      uVar2 = IO16(0xd4);
      IO32(0x3c27c) = (uint)uVar2 << 2;
      set_two_byte_state_pair_000ecd6c();
      set_three_byte_flags_000ecde4();
      initialize_state_block(IO32(0x3c27c));
      IO16(0x3c1e8) = 0;
      do {
        bVar1 = IO8(0x4f);
        if ((bVar1 & 4) != 0) {
          bVar1 = IO8(0x4f);
          IO8(0x4f) = bVar1 & 0xfb;
          if (IO16(0x3c1e8) == 0xe) {
            set_two_byte_state_pair_000ecd6c();
          }
          initialize_state_block(1000);
          IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
        }
      } while (IO16(0x3c1e8) < 0xf);
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
    }
    else {
      FUN_000d5642(0xf);
    }
  }
  IO8(0x3c588) = IO8(0x3c588) | 0x80;
  clear_dat_0003c180_block();
  FUN_000c209e();
  IO8(0x3c588) = IO8(0x3c588) & 0x7f;
  if ((((IO8(0x3c589) & 1) != 0) && ((IO8(0x3c58b) & 2) != 0)) && ((IO8(0x3c58b) & 8) == 0)) {
    bVar3 = true;
    busy_wait_on_mode_flag(200);
    FUN_000dabc8();
    if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      IO8(0xd7) = 0x13;
      uVar2 = IO16(0xd4);
      IO32(0x3c27c) = (uint)uVar2 << 2;
      set_two_byte_state_pair_000ecd6c();
      initialize_state_block(IO32(0x3c27c));
    }
    busy_wait_on_mode_flag(1000);
    if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      IO8(0xd7) = 0x13;
      uVar2 = IO16(0xd4);
      IO32(0x3c27c) = (uint)uVar2 << 2;
      set_two_byte_state_pair_000ecd6c();
      initialize_state_block(IO32(0x3c27c));
    }
    switch(IO8(0x3c492)) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
      process_key_event();
      break;
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xf:
    case 0x16:
      build_control_word_and_wait();
    }
  }
  if ((!bVar3) && ((IO8(0x3c4de) & 0x10) != 0)) {
    dispatch_on_byte_value();
  }
  set_flag_bits_and_clear_counters();
  return;
}
