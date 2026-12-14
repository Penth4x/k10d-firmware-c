/* @k10d configure_state_and_dispatch @ 0x000da79e
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Updates global state flags and dispatches to conditional subroutines based on status
 *   bits.
 * summary:
 *   The function clears DAT_00000420 and manipulates the bRam00000000 flag byte
 *   (clearing/setting bits 0x40 and 0x08). It calls busy_wait_on_mode_flag(0x7e) and
 *   performs writes via write_masked_field_and_call_two_routines and update_ram_byte_bits.
 *   It initializes DAT_0003c217 to 0 and sets DAT_0003c216 from DAT_0003c180 through
 *   DAT_0003c184, calling write_two_nibble_values or
 *   shift_and_call_two_routines/initialize_state_block based on conditions involving
 *   DAT_0003c396, DAT_0003f3e1, and DAT_0003c1ed. It concludes by calling
 *   set_flag_bits_and_clear_counters.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void configure_state_and_dispatch(void)

{
  byte bVar1;
  ushort uVar2;
  undefined4 uStack_18;
  uStack_18 = companion_read_ps();
  __DI();
  IO8(0x420) = 0;
  call_e31d6_with_masked_dat();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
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
  IO8(0x0) = bVar1 | 8;
  IO8(0x3c217) = 0;
  if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) && ((IO8(0x3c1ed) & 0x80) != 0)
     ) {
    toggle_bit_18_in_dat_00000061();
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    set_two_byte_state_pair_000ecd6c();
    initialize_state_block(IO32(0x3c27c));
  }
  else {
    wait_for_two_flags_and_clear_bit();
  }
  IO8(0x3c216) = IO8(0x3c180);
  write_two_nibble_values();
  IO8(0x3c216) = IO8(0x3c181);
  if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) && ((IO8(0x3c1ed) & 0x80) != 0)
     ) {
    shift_and_call_two_routines();
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    set_two_byte_state_pair_000ecd6c();
    initialize_state_block(IO32(0x3c27c));
  }
  else {
    write_two_nibble_values();
  }
  IO8(0x3c216) = IO8(0x3c182);
  write_two_nibble_values();
  IO8(0x3c216) = IO8(0x3c183);
  if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) && ((IO8(0x3c1ed) & 0x80) != 0)
     ) {
    shift_and_call_two_routines();
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    set_two_byte_state_pair_000ecd6c();
    initialize_state_block(IO32(0x3c27c));
  }
  else {
    write_two_nibble_values();
  }
  if ((IO8(0x3c589) & 1) != 0) {
    IO8(0x3c216) = IO8(0x3c184);
    write_two_nibble_values();
  }
  set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_18);
  return;
}
