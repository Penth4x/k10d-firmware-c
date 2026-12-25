/* adc_flash_sr_ops_2.c - Companion ADC/Flash/SR Part 2 (0xd9ace..0xdac3e)
 * Consolidated from 25 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (afs_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d store_four_bytes_to_dat_block @ 0x000d9ace
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes four byte parameters to a specific DAT memory region, optionally swapping with
 *   existing ae_values first.
 * summary:
 *   The function takes four byte parameters and a short selector. If the selector is 2, it
 *   swaps the incoming bytes with the current ae_values at DAT_0003c6e0 through DAT_0003c6eb.
 *   It then writes the four bytes to the same DAT addresses. No other side effects or MMIO
 *   operations are visible.
 * @end */
void __attribute__((noinline, noipa)) afs_store_four_bytes_to_dat_block(uint8_t param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4,
                 short param_5)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  uVar1 = param_3;
  uVar2 = param_2;
  uVar3 = param_1;
  uVar4 = param_4;
  if (param_5 == 2) {
    uVar1 = IO8(0x3c6e0);
    IO8(0x3c6e1) = param_3;
    uVar2 = IO8(0x3c6e2);
    IO8(0x3c6e3) = param_2;
    uVar3 = IO8(0x3c6e6);
    IO8(0x3c6e7) = param_1;
    uVar4 = IO8(0x3c6ea);
    IO8(0x3c6eb) = param_4;
  }
  IO8(0x3c6ea) = uVar4;
  IO8(0x3c6e6) = uVar3;
  IO8(0x3c6e2) = uVar2;
  IO8(0x3c6e0) = uVar1;
  return;
}

/* @k10d clamp_and_load_table_value @ 0x000d9c74
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clamps a value from compute_clamped_offset_value_000d8a3a to the range [1, 0x60] and
 *   loads a 16-bit entry from a table into _DAT_0003c6ee.
 * summary:
 *   Sets DAT_0003c19f to 1, calls afs_compute_clamped_offset_value(1), and adjusts the
 *   result by adding 0x5e if it is >= 2. The result is clamped to [1, 0x60]. It then
 *   indexes a table at &DAT_000fbf8e using the clamped value to load a 16-bit value into
 *   _DAT_0003c6ee. Finally, it sets DAT_0000013a to 0xc0, DAT_0000013c to 0x2f, and clears
 *   DAT_0003c19f.
 * @end */
void __attribute__((noinline, noipa)) afs_clamp_and_load_table_value(void)

{
  IO8(0x3c19f) = 1;
  IO16(0x3c6f0) = afs_compute_clamped_offset_value(1);
  if ((short)(IO16(0x3c6f0) + 0x60) < 2) {
    IO16(0x3c6f0) = 0;
  }
  else {
    IO16(0x3c6f0) = IO16(0x3c6f0) + 0x5e;
  }
  if (IO16(0x3c6f0) < 1) {
    IO16(0x3c6f0) = 0;
  }
  if (0x5f < IO16(0x3c6f0)) {
    IO16(0x3c6f0) = 0x60;
  }
  IO16(0x13a) = 0x3c0;
  IO16(0x13c) = 0x2f;
  IO16(0x3c6ee) = *(const ushort *)(0xfbf8e + IO16(0x3c6f0) * 2);
  IO8(0x3c19f) = 0;
  return;
}

/* @k10d compute_offset_from_state_flags @ 0x000d9cec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calculates a value for DAT_0003c6f2 by adding a small constant to DAT_0003c56b based on
 *   several state flags.
 * summary:
 *   The function initializes DAT_0003c6f2 to DAT_0003c56b and then conditionally adds 6, 8,
 *   or 12 depending on the ae_values of DAT_0003c19f, DAT_0003c493, DAT_0003c492, and bit 7 of
 *   DAT_0003c181. It also uses param_1 to select between adding 6 or 12 in one branch. No
 *   external functions are called.
 * @end */
void __attribute__((noinline, noipa)) afs_compute_offset_from_state_flags(int param_1)

{
  IO8(0x3c6f2) = IO8(0x3c56b);
  if (IO8(0x3c19f) == '\x01') {
    if (IO8(0x3c493) == '\t') {
      if (IO8(0x3c492) != 0xff) {
        IO8(0x3c6f2) = IO8(0x3c56b) + '\f';
      }
    }
    else if (IO8(0x3c493) == '\x15') {
      if ((BITS8(0x3c181).b7 == 0)) {
        if (((IO8(0x3c492) == '\x02') || (IO8(0x3c492) == '\x04')) || (IO8(0x3c492) == '\x06')) {
          IO8(0x3c6f2) = IO8(0x3c56b) + '\b';
        }
      }
      else {
        IO8(0x3c6f2) = IO8(0x3c56b) + '\f';
      }
    }
  }
  else if (IO8(0x3c492) == '\x04') {
    if ((BITS8(0x3c036).b0 == 0)) {
      if ((BITS8(0x3c181).b7 == 0)) {
        IO8(0x3c6f2) = IO8(0x3c56b) + '\b';
      }
      else {
        IO8(0x3c6f2) = IO8(0x3c56b) + '\x06';
      }
    }
  }
  else if (IO8(0x3c492) == '\x05') {
    if (param_1 == 1) {
      IO8(0x3c6f2) = IO8(0x3c56b) + '\f';
    }
    else {
      IO8(0x3c6f2) = IO8(0x3c56b) + '\x06';
    }
  }
  return;
}

/* @k10d compute_signed_half_sum @ 0x000d9d8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes param_2 plus half of param_1 (with sign handling) and passes the result to a
 *   callee.
 * summary:
 *   The function takes the absolute value of param_1, shifts it right by 1, and re-applies
 *   the sign of param_2 to this half-value. It then calls divide_two_integers with the sum
 *   of param_2 and this signed half-value as the first argument, and the original param_1
 *   as the second argument. The role of divide_two_integers is unknown, so the specific
 *   application of this calculation cannot be determined.
 * @end */
uint32_t __attribute__((noinline, noipa)) afs_compute_signed_half_sum(uint param_1,int param_2)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = param_1;
  if ((int)param_1 < 0) {
    uVar1 = -param_1;
  }
  uVar1 = uVar1 >> 1;
  if (param_2 < 0) {
    uVar1 = -uVar1;
  }
  uVar2 = divide_two_integers(param_2 + uVar1,param_1);
  return uVar2;
}

/* @k10d FUN_000d9e2c @ 0x000d9e2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_status_and_write_nibbles(void)

{
  BITS8(0x3c589).b0 = 0;
  BITS8(0x3c588).b3 = 0;
  afs_read_ps_and_dispatch_on_flag();
  if ((BITS8(0x3c193).b0 == 0)) {
    IO8(0x3c18d) = 0;
    IO8(0x3c18e) = 0;
    IO8(0x3c18f) = 0;
    IO8(0x3c190) = 0;
    IO8(0x3c191) = 0;
    IO8(0x420) = 0;
    write_nibble_to_ram_region(4);
    if ((BITS8(0x3c004).b1 == 0)) {
      IO16(0x3c57a) = 0;
    }
    else {
      afs_wait_for_flag_and_set_bits();
    }
  }
  else {
    cc_busy_wait_on_mode_flag(0x1b2);
    afs_reset_and_update_status_flags();
  }
  afs_set_flag_bits_and_clear_counters();
  return;
}

/* @k10d dispatch_mode_transition_sequence @ 0x000d9eb4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Executes a state-dependent sequence of calls gated by flag bits and a mode switch.
 * summary:
 *   The function checks flag DAT_0003c193 and then branches on DAT_0003c589. It calls
 *   busy_wait_on_mode_flag with various constants (0x1b2, 0x15e, 1000) and FUN_000dab84
 *   based on the value of DAT_0003c492 (cases 6, 0xd, 0x16 vs 7, 0xe, 0x13, 0x14). It also
 *   conditionally calls me_write_d7 and initialize_state_block when
 *   specific bits in DAT_0003c396, DAT_0003f3e1, and DAT_0003c1ed are set. The function
 *   concludes by calling set_flag_bits_and_clear_counters.
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_mode_transition_sequence(void)

{
  ushort uVar1;
  
  afs_read_ps_and_dispatch_on_flag();
  if ((BITS8(0x3c193).b0 != 0)) {
    cc_busy_wait_on_mode_flag(0x1b2);
    afs_configure_state_and_dispatch();
    if ((BITS8(0x3c589).b0 != 0)) {
      cc_busy_wait_on_mode_flag(0x15e);
      if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
         ((IO8(0x3c1ed) & 0x80) != 0)) {
        IO8(0xd7) = 0x13;
        uVar1 = IO16(0xd4);
        IO32(0x3c27c) = (uint)uVar1 << 2;
        me_write_d7();
        afs_initialize_state_block(IO32(0x3c27c));
      }
      switch(IO8(0x3c492)) {
      case 6:
      case 0xd:
      case 0x16:
        afs_init_state_and_write_nibbles_2();
        if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
           ((IO8(0x3c1ed) & 0x80) != 0)) {
          IO8(0xd7) = 0x13;
          uVar1 = IO16(0xd4);
          IO32(0x3c27c) = (uint)uVar1 << 2;
          me_write_d7();
          afs_initialize_state_block(IO32(0x3c27c));
        }
        break;
      case 7:
      case 0xe:
      case 0x13:
      case 0x14:
        afs_init_state_and_write_nibbles_2();
        if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
           ((IO8(0x3c1ed) & 0x80) != 0)) {
          IO8(0xd7) = 0x13;
          uVar1 = IO16(0xd4);
          IO32(0x3c27c) = (uint)uVar1 << 2;
          me_write_d7();
          afs_initialize_state_block(IO32(0x3c27c));
        }
        cc_busy_wait_on_mode_flag(1000);
        if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
           ((IO8(0x3c1ed) & 0x80) != 0)) {
          IO8(0xd7) = 0x13;
          uVar1 = IO16(0xd4);
          IO32(0x3c27c) = (uint)uVar1 << 2;
          me_write_d7();
          afs_initialize_state_block(IO32(0x3c27c));
        }
        afs_exchange_ps_bytes();
      }
      cc_busy_wait_on_mode_flag(0x15e);
      afs_init_state_and_write_nibbles_5();
    }
  }
  afs_set_flag_bits_and_clear_counters();
  return;
}

/* @k10d dispatch_sequential_subroutines @ 0x000d9ffe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls a sequence of six subroutines, with some gated by bit 0 of two flag bytes.
 * summary:
 *   The function unconditionally calls FUN_000da752 and set_flag_bits_and_clear_counters.
 *   It conditionally calls busy_wait_on_mode_flag with arguments 0xfa, 0x1b2, and 0x15e, as
 *   well as configure_state_and_dispatch, FUN_000dab66, and FUN_000dac6a, based on the
 *   state of DAT_0003c193 and DAT_0003c589. No memory writes or MMIO operations are visible
 *   in this function itself.
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_sequential_subroutines(void)

{
  if ((BITS8(0x3c193).b0 != 0)) {
    cc_busy_wait_on_mode_flag(0xfa);
  }
  afs_read_ps_and_dispatch_on_flag();
  if ((BITS8(0x3c193).b0 != 0)) {
    cc_busy_wait_on_mode_flag(0x1b2);
    afs_configure_state_and_dispatch();
    if ((BITS8(0x3c589).b0 != 0)) {
      cc_busy_wait_on_mode_flag(0x15e);
      afs_init_state_and_exchange_ps();
      cc_busy_wait_on_mode_flag(0x15e);
      afs_init_state_and_write_nibbles_5();
    }
  }
  afs_set_flag_bits_and_clear_counters();
  return;
}

/* @k10d process_camera_state_flags_000da058 @ 0x000da058
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates internal state variables and conditionally calls subsystem handlers based on
 *   flag bits in DAT_0003c396 and DAT_0003f3e1.
 * summary:
 *   The function clears bit 1 of DAT_0003c184 and copies several bytes from
 *   DAT_0003c564-0x0003c566 and DAT_0003c48a into DAT_0003c6f8-0x0003c6fc. It then checks a
 *   combination of flags in DAT_0003c396, DAT_0003f3e1, and DAT_0003c193 to conditionally
 *   call me_write_d7 and initialize_state_block. Later, it checks
 *   DAT_0003c036 and DAT_0003c493 to potentially clear bit 6 of DAT_00000006 and call
 *   FUN_000db280. Finally, it sets bit 7 of DAT_0003c588, calls ae_clear_dat_0003c180_block
 *   and ae_assemble_and_dispatch_status, clears bit 7, and conditionally calls busy_wait_on_mode_flag,
 *   FUN_000dabc8, and either process_key_event or build_control_word_and_wait based on
 *   DAT_0003c492.
 * @end */
void __attribute__((noinline, noipa)) afs_process_camera_state_flags(void)

{
  byte bVar1;
  ushort uVar2;
  bool bVar3;
  
  bVar3 = false;
  BITS8(0x3c184).b0 = 0;
  IO8(0x3c6f8) = IO8(0x3c564);
  IO8(0x3c6f9) = IO8(0x3c565);
  IO8(0x3c6fa) = IO8(0x3c566);
  IO8(0x3c6fb) = IO8(0x3c48a);
  IO8(0x3c6fc) = (undefined1)((int)(uint)IO16(0x3c5a0) >> 2);
  if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) && ((BITS8(0x3c193).b0 != 0))) {
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c268) = (uint)uVar2 << 2;
    me_write_d7();
    afs_initialize_state_block(IO32(0x3c268));
  }
  afs_dispatch_mode_transition_sequence();
  if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) && ((BITS8(0x3c193).b0 != 0))) {
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    me_write_4e_2();
    me_write_d7();
    afs_initialize_state_block(IO32(0x3c27c));
  }
  if (((BITS8(0x3c036).b0 == 0)) && ((IO8(0x3c493) == '\t' || (IO8(0x3c493) == '\x15')))) {
    BITS8(0x6).b6 = 0;
    afs_configure_regs_and_transform_blocks();
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      IO8(0xd7) = 0x13;
      uVar2 = IO16(0xd4);
      IO32(0x3c27c) = (uint)uVar2 << 2;
      me_write_d7();
      afs_initialize_state_block(IO32(0x3c27c));
    }
    afs_clamp_and_load_table_value();
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      IO8(0xd7) = 0x13;
      uVar2 = IO16(0xd4);
      IO32(0x3c27c) = (uint)uVar2 << 2;
      me_write_d7();
      me_write_4e_2();
      afs_initialize_state_block(IO32(0x3c27c));
      IO16(0x3c1e8) = 0;
      do {
        bVar1 = IO8(0x4f);
        if ((bVar1 & 4) != 0) {
          bVar1 = IO8(0x4f);
          IO8(0x4f) = bVar1 & 0xfb;
          if (IO16(0x3c1e8) == 0xe) {
            me_write_d7();
          }
          afs_initialize_state_block(1000);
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
      cc_wait_for_mode_flag_and_toggle(0xf);
    }
  }
  BITS8(0x3c588).b7 = 1;
  ae_clear_dat_0003c180_block();
  ae_assemble_and_dispatch_status();
  IO8(0x3c588) = IO8(0x3c588) & 0x7f;
  if ((((BITS8(0x3c589).b0 != 0)) && ((BITS8(0x3c58b).b1 != 0))) && ((BITS8(0x3c58b).b3 == 0))) {
    bVar3 = true;
    cc_busy_wait_on_mode_flag(200);
    afs_init_state_and_write_nibbles_3();
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      IO8(0xd7) = 0x13;
      uVar2 = IO16(0xd4);
      IO32(0x3c27c) = (uint)uVar2 << 2;
      me_write_d7();
      afs_initialize_state_block(IO32(0x3c27c));
    }
    cc_busy_wait_on_mode_flag(1000);
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      IO8(0xd7) = 0x13;
      uVar2 = IO16(0xd4);
      IO32(0x3c27c) = (uint)uVar2 << 2;
      me_write_d7();
      afs_initialize_state_block(IO32(0x3c27c));
    }
    switch(IO8(0x3c492)) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
      afs_process_key_event();
      break;
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xf:
    case 0x16:
      afs_build_control_word_and_wait();
    }
  }
  if ((!bVar3) && ((BITS8(0x3c4de).b4 != 0))) {
    afs_dispatch_on_byte_value();
  }
  afs_set_flag_bits_and_clear_counters();
  return;
}

/* @k10d dispatch_mode_transition_000da2c4 @ 0x000da2c4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks state flags and dispatches to mode-specific handlers based on a mode index.
 * summary:
 *   The function evaluates a combination of flags in DAT_0003c589 and DAT_0003c58b. If the
 *   conditions are met, it switches on DAT_0003c492 to call FUN_000dabe6 for specific mode
 *   ae_values. For a subset of modes, it performs a sequence of operations involving
 *   me_write_4e_2, update_status_flags_and_counters_000de274, and a polling
 *   loop on DAT_0000004f. It concludes by calling set_flag_bits_and_clear_counters
 *   unconditionally.
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_mode_transition_2(void)

{
  bool bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = false;
  if ((((BITS8(0x3c589).b0 != 0)) && ((BITS8(0x3c58b).b1 != 0))) && ((BITS8(0x3c58b).b3 == 0))) {
    switch(IO8(0x3c492)) {
    case 4:
    case 5:
    case 6:
    case 0x10:
      afs_switch_dispatch_and_write_nibbles();
      break;
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xf:
    case 0x16:
      bVar1 = true;
      afs_switch_dispatch_and_write_nibbles();
      if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
        IO8(0xdb) = 0x11;
        uVar3 = IO16(0xd8);
        IO32(0x3c270) = (uint)uVar3;
        me_write_4e_2();
        afs_update_status_flags_and_counters(IO32(0x3c270));
        bVar2 = IO8(0x4f);
        while ((bVar2 & 4) == 0) {
          bVar2 = IO8(0x4f);
        }
        BITS8(0x4f).b2 = 0;
        afs_update_status_flags_and_counters(1000);
        afs_exchange_ps_bytes();
        IO16(0x3c1e8) = 0;
        do {
          bVar2 = IO8(0x4f);
          if ((bVar2 & 4) != 0) {
            IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
            bVar2 = IO8(0x4f);
            IO8(0x4f) = bVar2 & 0xfb;
            afs_update_status_flags_and_counters(1000);
          }
        } while (IO16(0x3c1e8) < 10);
      }
      else {
        cc_busy_wait_on_mode_flag(1000);
        afs_exchange_ps_bytes();
        cc_wait_for_mode_flag_and_toggle(10);
      }
    }
  }
  if ((!bVar1) && ((BITS8(0x3c4de).b4 != 0))) {
    afs_check_flag_and_build_status_word();
  }
  afs_set_flag_bits_and_clear_counters();
  return;
}

/* @k10d dispatch_event_by_code_000da3b8 @ 0x000da3b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Routes execution to one of three handlers based on byte ae_values in DAT_0003c492 and
 *   DAT_0003c493.
 * summary:
 *   The function checks specific bit flags in DAT_0003c589 and DAT_0003c58b to determine
 *   which branch to take. It compares byte ae_values at DAT_0003c492 and DAT_0003c493 against
 *   constants like 0x0a, 0x0d, 0x06, 0x16, 0x10, 0x04, and 0x05. Depending on the match, it
 *   calls ae_compute_clamped_index, initialize_interrupt_context, or FUN_000dab0e,
 *   and always calls set_flag_bits_and_clear_counters at the end.
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_event_by_code(void)

{
  if ((((BITS8(0x3c589).b0 == 0)) || ((BITS8(0x3c58b).b1 == 0))) || ((BITS8(0x3c58b).b3 != 0))) {
    if (IO8(0x3c493) == '\n') {
      IO16(0x3c19c) = ae_compute_clamped_index();
    }
    else if ((((BITS8(0x3c193).b0 != 0)) && ((BITS8(0x3c58b).b1 != 0))) && ((BITS8(0x3c58b).b3 == 0)))
    {
      afs_initialize_interrupt_context();
    }
  }
  else if (((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\x06')) || (IO8(0x3c492) == '\x16')) {
    IO16(0x3c19c) = ae_compute_clamped_index();
  }
  else if (IO8(0x3c492) != '\x10') {
    if ((IO8(0x3c492) == '\x04') || (IO8(0x3c492) == '\x05')) {
      afs_exchange_ps_bytes();
    }
    else {
      afs_initialize_interrupt_context();
    }
  }
  afs_set_flag_bits_and_clear_counters();
  return;
}

/* @k10d FUN_000da444 @ 0x000da444
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_init_state_and_write_nibbles(void)

{
  IO8(0x3c185) = IO8(0x3c185) & 0xf | 0xb0;
  afs_initialize_system_state();
  IO8(0x3c216) = IO8(0x3c185);
  afs_write_two_nibble_values();
  afs_set_flag_bits_and_clear_counters();
  cc_busy_wait_on_mode_flag(1000);
  afs_exchange_ps_bytes();
  afs_set_flag_bits_and_clear_counters();
  return;
}

/* @k10d clear_state_flags_and_dispatch @ 0x000da48a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears specific bits in state variables based on mode checks and calls a sequence of
 *   handler functions.
 * summary:
 *   The function modifies DAT_0003c58b and DAT_0003c181 by clearing bits 6 and 7
 *   respectively, conditional on the value of DAT_0003c492. It calls
 *   ae_update_status_flag_bits_a, ae_assemble_status_and_set_flags, and FUN_000da752 unconditionally. If
 *   DAT_0003c193 bit 0 is set, it calls busy_wait_on_mode_flag with arguments 0x1ae and
 *   0x15e, along with configure_state_and_dispatch and FUN_000dac3e. It finishes by calling
 *   set_flag_bits_and_clear_counters.
 * @end */
void __attribute__((noinline, noipa)) afs_clear_state_flags_and_dispatch(void)

{
  bool bVar1;
  
  IO8(0x3c58b) = IO8(0x3c58b) & 0xbd;
  ae_update_status_flag_bits_a();
  ae_assemble_status_and_set_flags();
  if (IO8(0x3c492) != '\x02') {
    bVar1 = false;
    if ((IO8(0x3c492) == '\x04') && ((IO8(0x3c181) & 0x40) != 0)) {
      bVar1 = true;
    }
    if (!bVar1) {
      IO8(0x3c181) = IO8(0x3c181) & 0xbf;
    }
  }
  if ((IO8(0x3c492) != '\x03') && (IO8(0x3c492) != '\x05')) {
    bVar1 = false;
    if ((IO8(0x3c492) == '\x04') && ((IO8(0x3c181) & 0x80) != 0)) {
      bVar1 = true;
    }
    if (!bVar1) {
      IO8(0x3c181) = IO8(0x3c181) & 0x7f;
    }
  }
  afs_read_ps_and_dispatch_on_flag();
  if ((BITS8(0x3c193).b0 != 0)) {
    cc_busy_wait_on_mode_flag(0x1ae);
    afs_configure_state_and_dispatch();
    if ((BITS8(0x3c589).b0 != 0)) {
      cc_busy_wait_on_mode_flag(0x15e);
      afs_init_state_and_write_nibbles_4();
    }
  }
  afs_set_flag_bits_and_clear_counters();
  return;
}

/* @k10d process_key_event @ 0x000da51a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Handles a key input event by reading a value from a lookup table and updating state
 *   flags.
 * summary:
 *   The function checks a status flag in DAT_0003c4de. If clear, it initializes state. If
 *   set, it uses DAT_0003c493 to index into a table at 0x000fc1ac, retrieves a short value,
 *   and calls busy_wait_on_mode_flag with an offset. It then waits on a timer/counter
 *   (DAT_00000052), calls write_32_shorts_via_mmio to process data into stack buffers, and
 *   finally calls compute_16_sample_histograms with the results. The logic suggests
 *   handling a specific input or state transition based on the value in DAT_0003c493.
 * @end */
void __attribute__((noinline, noipa)) afs_process_key_event(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  /* stock frame offsets 0x21c..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    undefined4 uStack_21c;
    undefined1 auStack_218[256];
    undefined1 auStack_118[256];
  } frame_;
  frame_.uStack_21c = companion_read_ps();
  __DI();
  uVar5 = 0;
  if ((BITS8(0x3c4de).b4 == 0)) {
    afs_toggle_ram_bit_and_dispatch();
    IO16(0x50) = 0xffff;
    IO16(0x56) = 0x803;
  }
  else {
    if (IO8(0x3c493) == '\b') {
      iVar4 = 0;
    }
    else if (IO8(0x3c493) == '\t') {
      iVar4 = 1;
    }
    else {
      iVar4 = 2;
    }
    sVar1 = *(const short *)(0xfc1ac + (uint)IO8(0x3c49e) * 2 + iVar4 * 8);
    afs_set_ram_flags_and_update_bits();
    cc_busy_wait_on_mode_flag(sVar1 + -0xbe);
    bVar2 = IO8(0x0);
    IO8(0x0) = bVar2 & 0xbf;
    afs_toggle_ram_bit_and_dispatch();
    IO16(0x50) = 0xffff;
    IO16(0x56) = 0x803;
    afs_set_ram_flags_and_update_bits();
  }
  uVar3 = IO16(0x52);
  while (0xff69 < uVar3) {
    uVar3 = IO16(0x52);
  }
  cc_write_32_shorts_via_mmio((int)frame_.auStack_218);
  if ((((IO8(0x3c492) == '\x03') || (IO8(0x3c492) == '\x05')) || (IO8(0x3c493) == '\b')) ||
     (IO8(0x3c493) == '\n')) {
    uVar3 = IO16(0x52);
    while (0xfcad < uVar3) {
      uVar3 = IO16(0x52);
    }
    cc_write_32_shorts_via_mmio((int)frame_.auStack_118);
    uVar5 = 1;
  }
  bVar2 = IO8(0x57);
  IO8(0x57) = bVar2 & 0xfd;
  companion_write_ps(frame_.uStack_21c);
  afs_compute_16_sample_histograms((int)frame_.auStack_218,(int)frame_.auStack_118,uVar5);
  cc_poll_and_average_status_bytes();
  return;
}

/* @k10d build_control_word_and_wait @ 0x000da638
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Decodes a 16-bit lookup-table entry into a control word, performs busy-wait loops, and
 *   calls helper functions on two stack buffers.
 * summary:
 *   The function selects a 16-bit value from one of three lookup tables (DAT_000fc1b4,
 *   DAT_000fc1ac, DAT_000fc1bc) based on the value of DAT_0003c492 and an index derived
 *   from DAT_0003c190. It decodes bits of this value into a control word stored at [puVar4
 *   - 4], sets DAT_00000050 to 0xff and DAT_00000056 to 3, and performs busy-wait loops
 *   dependent on the decoded value. It then calls write_32_shorts_via_mmio on the stack
 *   buffers and compute_16_sample_histograms with the buffers and a flag, finally calling
 *   poll_and_average_status_bytes.
 * @end */
void __attribute__((noinline, noipa)) afs_build_control_word_and_wait(void)

{
  ushort uVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar8;
  /* stock frame offsets 0x214..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    undefined1 auStack_214[256];
    undefined1 auStack_114[256];
  } frame_;
  uVar5 = 0;
  iVar3 = (int)(uint)IO8(0x3c190) >> 6;
  if ((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\x16')) {
    uVar4 = (uint)*(const ushort *)(0xfc1bc + iVar3 * 2);
  }
  else if (((IO8(0x3c492) == '\v') || (IO8(0x3c492) == '\f')) || (IO8(0x3c492) == '\x0f')) {
    uVar4 = (uint)*(const ushort *)(0xfc1ac + iVar3 * 2);
  }
  else {
    uVar4 = (uint)*(const ushort *)(0xfc1b4 + iVar3 * 2);
  }
  uVar4 = uVar4 / 2;
  afs_exchange_ps_bytes();
  uVar8 = companion_read_ps();
  __DI();
  IO16(0x50) = 0xffff;
  IO16(0x56) = 0x803;
  uVar1 = IO16(0x52);
  if (0xff05 - uVar4 < (uint)uVar1) {
    do {
      uVar1 = IO16(0x52);
    } while (0xff05 - uVar4 < (uint)uVar1);
  }
  cc_write_32_shorts_via_mmio((int)frame_.auStack_214);
  if (((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\v')) ||
     ((IO8(0x3c492) == '\f' || ((IO8(0x3c492) == '\x0f' || (IO8(0x3c492) == '\x16')))))) {
    uVar1 = IO16(0x52);
    if (0xfc49 - uVar4 < (uint)uVar1) {
      do {
        uVar1 = IO16(0x52);
      } while (0xfc49 - uVar4 < (uint)uVar1);
    }
    cc_write_32_shorts_via_mmio((int)frame_.auStack_114);
    uVar5 = 1;
  }
  bVar2 = IO8(0x57);
  IO8(0x57) = bVar2 & 0xfd;
  companion_write_ps(uVar8);
  afs_compute_16_sample_histograms((int)frame_.auStack_214,(int)frame_.auStack_114,uVar5);
  cc_poll_and_average_status_bytes();
  return;
}

/* @k10d FUN_000da752 @ 0x000da752
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_read_ps_and_dispatch_on_flag(void)

{
  byte bVar1;
  undefined4 uStack_c;
  uStack_c = companion_read_ps();
  __DI();
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0x77;
  write_masked_field_and_call_two_routines(0xb,2);
  cc_busy_wait_on_mode_flag(0x55);
  write_nibble_to_ram_region(4);
  IO8(0x3c193) = IO8(0x3c193) & 0xfe;
  if ((BITS8(0x3c004).b2 == 0)) {
    IO8(0x3c193) = IO8(0x3c193) | 1;
    afs_call_e31d6_with_masked_dat();
  }
  companion_write_ps(uStack_c);
  return;
}

/* @k10d configure_state_and_dispatch @ 0x000da79e
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Updates global state flags and dispatches to conditional subroutines based on status
 *   bits.
 * summary:
 *   The function clears DAT_00000420 and manipulates the bRam00000000 flag byte
 *   (clearing/setting bits 0x40 and 0x08). It calls cc_busy_wait_on_mode_flag(0x7e) and
 *   performs writes via write_masked_field_and_call_two_routines and update_ram_byte_bits.
 *   It initializes DAT_0003c217 to 0 and sets DAT_0003c216 from DAT_0003c180 through
 *   DAT_0003c184, calling write_two_nibble_values or
 *   shift_and_call_two_routines/initialize_state_block based on conditions involving
 *   DAT_0003c396, DAT_0003f3e1, and DAT_0003c1ed. It concludes by calling
 *   set_flag_bits_and_clear_counters.
 * @end */
void __attribute__((noinline, noipa)) afs_configure_state_and_dispatch(void)

{
  byte bVar1;
  ushort uVar2;
  undefined4 uStack_18;
  uStack_18 = companion_read_ps();
  __DI();
  IO8(0x420) = 0;
  afs_call_e31d6_with_masked_dat();
  BITS8(0x0).b6 = 0;
  afs_toggle_ram0_bit1_with_calls();
  BITS8(0x0).b6 = 1;
  cc_busy_wait_on_mode_flag(0x7e);
  write_masked_field_and_call_two_routines(0x1c,IO8(0x3c00d) & 0x7f | 0x80);
  write_masked_field_and_call_two_routines(0xf,0x18);
  update_ram_byte_bits(0x1f);
  BITS8(0x0).b6 = 0;
  afs_write_initial_state_to_dat_block();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 8;
  IO8(0x3c217) = 0;
  if ((((BITS8(0x3c396).b4 == 0)) && ((IO8(0x3f3e1) & 0x40) == 0)) && ((IO8(0x3c1ed) & 0x80) != 0)
     ) {
    afs_toggle_bit_18_in_dat_00000061();
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    me_write_d7();
    afs_initialize_state_block(IO32(0x3c27c));
  }
  else {
    afs_wait_for_two_flags_and_clear_bit();
  }
  IO8(0x3c216) = IO8(0x3c180);
  afs_write_two_nibble_values();
  IO8(0x3c216) = IO8(0x3c181);
  if ((((BITS8(0x3c396).b4 == 0)) && ((IO8(0x3f3e1) & 0x40) == 0)) && ((IO8(0x3c1ed) & 0x80) != 0)
     ) {
    afs_shift_and_call_two_routines();
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    me_write_d7();
    afs_initialize_state_block(IO32(0x3c27c));
  }
  else {
    afs_write_two_nibble_values();
  }
  IO8(0x3c216) = IO8(0x3c182);
  afs_write_two_nibble_values();
  IO8(0x3c216) = IO8(0x3c183);
  if ((((BITS8(0x3c396).b4 == 0)) && ((IO8(0x3f3e1) & 0x40) == 0)) && ((IO8(0x3c1ed) & 0x80) != 0)
     ) {
    afs_shift_and_call_two_routines();
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    me_write_d7();
    afs_initialize_state_block(IO32(0x3c27c));
  }
  else {
    afs_write_two_nibble_values();
  }
  if ((BITS8(0x3c589).b0 != 0)) {
    IO8(0x3c216) = IO8(0x3c184);
    afs_write_two_nibble_values();
  }
  afs_set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_18);
  return;
}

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
 *   me_write_d7 and initialize_state_block or just
 *   rotate_low_nibble_of_dat_0003c217_000dad9a. Finally, it sets bits in DAT_0003c588 and
 *   DAT_0003c589 if specific conditions on the copied status bytes are met.
 * @end */
void __attribute__((noinline, noipa)) afs_reset_and_update_status_flags(void)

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
  afs_call_e31d6_with_masked_dat();
  BITS8(0x0).b6 = 0;
  afs_toggle_ram0_bit1_with_calls();
  afs_toggle_ram0_bit1_with_calls();
  BITS8(0x0).b6 = 1;
  cc_busy_wait_on_mode_flag(0x7e);
  write_masked_field_and_call_two_routines(0x1c,IO8(0x3c00d) & 0x7f | 0x80);
  write_masked_field_and_call_two_routines(0xf,0x18);
  update_ram_byte_bits(0x1f);
  BITS8(0x0).b6 = 0;
  afs_write_initial_state_to_dat_block();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) && ((BITS8(0x3c1ed).b7 != 0))
     ) {
    afs_rotate_low_nibble_of_dat_0003c217_1();
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    me_write_d7();
    afs_initialize_state_block(IO32(0x3c27c));
  }
  else {
    afs_rotate_low_nibble_of_dat_0003c217();
  }
  IO8(0x3c18d) = IO8(0x3c217);
  afs_rotate_low_nibble_of_dat_0003c217();
  IO8(0x3c18e) = IO8(0x3c217);
  afs_rotate_low_nibble_of_dat_0003c217();
  IO8(0x3c18f) = IO8(0x3c217);
  if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) && ((BITS8(0x3c1ed).b7 != 0))
     ) {
    afs_rotate_low_nibble_of_dat_0003c217_1();
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c27c) = (uint)uVar2 << 2;
    me_write_d7();
    afs_initialize_state_block(IO32(0x3c27c));
  }
  else {
    afs_rotate_low_nibble_of_dat_0003c217();
  }
  IO8(0x3c190) = IO8(0x3c217);
  if (((IO8(0x3c18d) & 0x3e) == 0) &&
     ((((iVar3 = (int)(uint)IO8(0x3c18f) >> 5, iVar3 == 4 || (iVar3 == 1)) || (iVar3 == 5)) &&
      (((IO8(0x3c18f) & 1) == -((int)((uint)IO8(0x3c18e) << 0x1c) >> 0x1f) &&
       (-((int)((uint)IO8(0x3c18f) << 0x1e) >> 0x1f) == -((int)((uint)IO8(0x3c18e) << 0x1d) >> 0x1f)
       )))))) {
    BITS8(0x3c589).b0 = 1;
    BITS8(0x3c588).b3 = 1;
    afs_rotate_low_nibble_of_dat_0003c217();
    IO8(0x3c191) = IO8(0x3c217);
    if ((IO8(0x3c217) & 0x80) != 0) {
      afs_rotate_low_nibble_of_dat_0003c217();
      IO8(0x3c192) = IO8(0x3c217);
    }
  }
  afs_set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_18);
  return;
}

/* @k10d initialize_interrupt_context @ 0x000daa9a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets up interrupt flags and status registers by clearing a global, calling an init
 *   routine, and manipulating bitmasks in memory.
 * summary:
 *   The function calls set_low_seven_bits_of_0x400 and update_ram_byte_bits(0xb), then
 *   clears DAT_00000062. It checks bit 6 of DAT_0003c181 to determine whether to set or
 *   clear bits 0-2 in bRam00000000 and DAT_0003c00c. It constructs a 32-bit value from
 *   processor status flags (PS, VF, CF) and local variables, stores it on the stack, clears
 *   bit 6 of bRam00000000, calls toggle_ram0_bit1_with_calls three times, and finally sets
 *   bit 6 of bRam00000000.
 * @end */
void __attribute__((noinline, noipa)) afs_initialize_interrupt_context(void)

{
  byte bVar1;
  undefined4 uVar4;
  
  afs_set_low_seven_bits_of_0x400();
  IO8(0x62) = 0;
  update_ram_byte_bits(0xb);
  BITS8(0x0).b0 = 1;
  BITS8(0x0).b1 = 1;
  BITS8(0x0).b2 = 1;
  if ((BITS8(0x3c181).b6 == 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xf7;
    IO8(0x3c00c) = IO8(0x3c00c) & 0xf7 | 7;
  }
  else {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 8;
    IO8(0x3c00c) = IO8(0x3c00c) | 0xf;
  }
  uVar4 = companion_read_ps();
  __DI();
  BITS8(0x0).b6 = 0;
  afs_toggle_ram0_bit1_with_calls();
  afs_toggle_ram0_bit1_with_calls();
  afs_toggle_ram0_bit1_with_calls();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  companion_write_ps(uVar4);
  return;
}

/* @k10d FUN_000dab0e @ 0x000dab0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_exchange_ps_bytes(void)

{
  undefined4 uStack_8;
  uStack_8 = companion_read_ps();
  __DI();
  afs_toggle_ram_bit_and_dispatch();
  companion_write_ps(uStack_8);
  return;
}

/* @k10d FUN_000dab1c @ 0x000dab1c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_toggle_ram_bit_and_dispatch(void)

{
  byte bVar1;
  
  if ((IO8(0x3c492) == '\x04') && ((BITS8(0x3c181).b6 != 0))) {
    update_ram_byte_bits(0xb);
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 8;
    BITS8(0x3c00c).b3 = 1;
  }
  IO8(0x420) = 0;
  afs_call_e31d6_with_masked_dat();
  BITS8(0x0).b6 = 0;
  afs_toggle_ram0_bit1_with_calls();
  afs_toggle_ram0_bit1_with_calls();
  afs_toggle_ram0_bit1_with_calls();
  afs_toggle_ram0_bit1_with_calls();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}

/* @k10d FUN_000dab66 @ 0x000dab66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_init_state_and_exchange_ps(void)

{
  undefined4 uStack_8;
  uStack_8 = companion_read_ps();
  __DI();
  afs_initialize_system_state();
  IO8(0x3c216) = IO8(0x3c185);
  afs_write_two_nibble_values();
  afs_set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_8);
  return;
}

/* @k10d FUN_000dab84 @ 0x000dab84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_init_state_and_write_nibbles_2(void)

{
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  afs_initialize_system_state();
  IO8(0x3c216) = IO8(0x3c185);
  afs_write_two_nibble_values();
  if (((IO8(0x3c492) == '\x06') || (IO8(0x3c492) == '\r')) || (IO8(0x3c492) == '\x16')) {
    IO8(0x3c216) = IO8(0x3c187);
    afs_write_two_nibble_values();
  }
  afs_set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_10);
  return;
}

/* @k10d FUN_000dabc8 @ 0x000dabc8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_init_state_and_write_nibbles_3(void)

{
  undefined4 uStack_8;
  uStack_8 = companion_read_ps();
  __DI();
  afs_initialize_system_state();
  IO8(0x3c216) = IO8(0x3c185);
  afs_write_two_nibble_values();
  afs_set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_8);
  return;
}

/* @k10d FUN_000dabe6 @ 0x000dabe6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_switch_dispatch_and_write_nibbles(void)

{
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  afs_initialize_system_state();
  IO8(0x3c216) = IO8(0x3c185);
  afs_write_two_nibble_values();
  switch(IO8(0x3c492)) {
  case 4:
  case 6:
  case 0x10:
    IO8(0x3c216) = IO8(0x3c189);
    afs_write_two_nibble_values();
    break;
  case 5:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xf:
  case 0x16:
    IO8(0x3c216) = IO8(0x3c189);
    afs_write_two_nibble_values();
    IO8(0x3c216) = IO8(0x3c18a);
    afs_write_two_nibble_values();
  }
  afs_set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_10);
  return;
}

/* @k10d FUN_000dac3e @ 0x000dac3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_init_state_and_write_nibbles_4(void)

{
  undefined4 uStack_c;
  uStack_c = companion_read_ps();
  __DI();
  afs_initialize_system_state();
  IO8(0x3c216) = IO8(0x3c185);
  afs_write_two_nibble_values();
  IO8(0x3c216) = IO8(0x3c186);
  afs_write_two_nibble_values();
  afs_set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_c);
  return;
}

