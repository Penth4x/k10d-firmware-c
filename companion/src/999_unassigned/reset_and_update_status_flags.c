/* @k10d reset_and_update_status_flags @ 0x000da8fa
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Clears a block of status bytes, manipulates a RAM control bit, and conditionally
 *   updates flags from a shared status word.
 * summary:
 *   The function zeroes several DAT_0003c1xx and DAT_00000420 globals. It clears and sets
 *   bit 6 (0x40) of bRam00000000 around calls to toggle_ram0_bit1_with_calls. It repeatedly
 *   calls rotate_low_nibble_of_dat_0003c217_000dad9a and
 *   rotate_low_nibble_of_dat_0003c217_000dadbc, copying the result from DAT_0003c217 into
 *   the cleared status bytes. A conditional block checks bits in DAT_0003c396,
 *   DAT_0003f3e1, and DAT_0003c1ed to decide whether to call
 *   set_two_byte_state_pair_000ecd6c and initialize_state_block or just
 *   rotate_low_nibble_of_dat_0003c217_000dad9a. Finally, it sets bits in DAT_0003c588 and
 *   DAT_0003c589 if specific conditions on the copied status bytes are met.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reset_and_update_status_flags(void)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  undefined4 uStack_18;
  
  IO8(0x3c18d) = 0;
  IO8(0x3c18e) = 0;
  IO8(0x3c18f) = 0;
  IO8(0x3c190) = 0;
  IO8(0x3c191) = 0;
  uStack_18 = companion_read_ps();
  __DI();
  IO8(0x420) = 0;
  call_e31d6_with_masked_dat();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  toggle_ram0_bit1_with_calls();
  toggle_ram0_bit1_with_calls();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  busy_wait_on_mode_flag(0x7e);
  write_masked_field_and_call_two_routines(0x1c,IO8(0x3c00d) & 0x7f | 0x80);
  write_masked_field_and_call_two_routines(0xf,0x18);
  update_ram_byte_bits(0x1f);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  write_initial_state_to_dat_block();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) && ((IO8(0x3c1ed) & 0x80) != 0)
     ) {
    rotate_low_nibble_of_dat_0003c217_000dadbc();
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    set_two_byte_state_pair_000ecd6c();
    initialize_state_block(IO32(0x3c27c));
  }
  else {
    rotate_low_nibble_of_dat_0003c217_000dad9a();
  }
  IO8(0x3c18d) = IO8(0x3c217);
  rotate_low_nibble_of_dat_0003c217_000dad9a();
  IO8(0x3c18e) = IO8(0x3c217);
  rotate_low_nibble_of_dat_0003c217_000dad9a();
  IO8(0x3c18f) = IO8(0x3c217);
  if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) && ((IO8(0x3c1ed) & 0x80) != 0)
     ) {
    rotate_low_nibble_of_dat_0003c217_000dadbc();
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    set_two_byte_state_pair_000ecd6c();
    initialize_state_block(IO32(0x3c27c));
  }
  else {
    rotate_low_nibble_of_dat_0003c217_000dad9a();
  }
  IO8(0x3c190) = IO8(0x3c217);
  if (((IO8(0x3c18d) & 0x3e) == 0) &&
     ((((iVar3 = (int)(uint)IO8(0x3c18f) >> 5, iVar3 == 4 || (iVar3 == 1)) || (iVar3 == 5)) &&
      (((IO8(0x3c18f) & 1) == -((int)((uint)IO8(0x3c18e) << 0x1c) >> 0x1f) &&
       (-((int)((uint)IO8(0x3c18f) << 0x1e) >> 0x1f) == -((int)((uint)IO8(0x3c18e) << 0x1d) >> 0x1f)
       )))))) {
    IO8(0x3c589) = IO8(0x3c589) | 1;
    IO8(0x3c588) = IO8(0x3c588) | 8;
    rotate_low_nibble_of_dat_0003c217_000dad9a();
    IO8(0x3c191) = IO8(0x3c217);
    if ((IO8(0x3c217) & 0x80) != 0) {
      rotate_low_nibble_of_dat_0003c217_000dad9a();
      IO8(0x3c192) = IO8(0x3c217);
    }
  }
  set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_18);
  return;
}
