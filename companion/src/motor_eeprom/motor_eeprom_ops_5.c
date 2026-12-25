/* motor_eeprom_ops_5.c - Companion Motor/EEPROM Operations Part 5 (0xecb52..0xed698)
 * Consolidated from 24 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'motor'/'eeprom' only in module prefix, functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d increment_and_check_counter @ 0x000ecb52
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Increments a global counter and clears a flag bit when the counter reaches a target
 *   value.
 * summary:
 *   The function increments the global variable _DAT_0003c1fc. If the counter is below
 *   DAT_0003f3df and DAT_0003c1ff is greater than 1, it decrements DAT_0003c1ff and updates
 *   DAT_00000144 and DAT_00000142. When the counter equals DAT_0003f3df, it clears bit 3 of
 *   DAT_00000425 and calls clear_bit2_of_dat_00000005. The specific roles of these globals
 *   and the callee are not determinable from the provided context.
 * @end */
void increment_and_check_counter(void)

{
  byte bVar1;
  
  IO16(0x3c1fc) = IO16(0x3c1fc) + 1;
  if ((IO16(0x3c1fc) < IO8(0x3f3df)) && (1 < IO8(0x3c1ff))) {
    IO8(0x3c1ff) = IO8(0x3c1ff) - 1;
    IO16(0x142) = (ushort)IO8(0x3f3de);
    IO16(0x144) = (ushort)IO8(0x3c1ff);
  }
  if (IO16(0x3c1fc) == IO8(0x3f3df)) {
    bVar1 = IO8(0x425);
    IO8(0x425) = bVar1 & 0xf7;
    me_write_5_1();
  }
  return;
}

/* @k10d FUN_000ecbac @ 0x000ecbac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_write_14e(void)

{
  byte bVar1;
  
  me_set_f_b3();
  IO16(0x14e) = 0xc00;
  IO16(0x14a) = (ushort)IO8(0x3f3dc);
  IO16(0x14c) = (ushort)IO8(0x3f3dd);
  IO8(0x3c1ff) = IO8(0x3f3dd);
  IO16(0x14e) = 0xcc00;
  bVar1 = IO8(0x425);
  IO8(0x425) = bVar1 | 0x10;
  return;
}

/* @k10d check_and_set_flag_if_conditions_met @ 0x000ecbf8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks two bit conditions in global variables and sets a flag bit if both are clear.
 * summary:
 *   Calls write_nibble_to_ram_region with argument 0. Then checks if bit 3 of DAT_0003c000
 *   is 0 and bit 2 of DAT_0003c391 is 0. If both conditions are true, it sets bit 0 of
 *   DAT_0003c1ed and returns 1, otherwise returns 0. The specific meaning of these global
 *   variables is not determinable from the pseudocode alone.
 * @end */
uint32_t check_and_set_flag_if_conditions_met(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  write_nibble_to_ram_region(0);
  if (((BITS8(0x3c000).b3 == 0)) && ((BITS8(0x3c391).b2 == 0))) {
    BITS8(0x3c1ed).b0 = 1;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_000ecc26 @ 0x000ecc26
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_3c4bf_b3(void)

{
  undefined2 uVar1;
  
  copy_and_mask_four_bytes();
  me_write_3c207();
  me_write_d7();
  me_set_3c1e7_b4();
  run_timed_polling_loop();
  clear_three_status_bits();
  IO8(0x3c00c) = IO8(0x3c00c) | 4;
  write_masked_field_and_call_two_routines(0xb,IO8(0x3c00c));
  IO8(0xd7) = 0x13;
  uVar1 = IO16(0xd4);
  IO16(0x3c1f0) = unsigned_divide(uVar1,0xfa);
  process_camera_state_update();
  process_pending_state_flags();
  me_read_3c00b_2();
  cc_wait_for_mode_flag_and_toggle(0x14);
  afs_read_ps_and_dispatch_on_flag();
  call_e31d6_with_0x1b_and_low_nibble();
  BITS8(0x3c4bf).b3 = 0;
  wait_for_status_flag();
  clear_three_flag_bits();
  return;
}

/* @k10d FUN_000ecd00 @ 0x000ecd00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_write_3c1e2(void)

{
  byte bVar2;
  uint uVar1;
  
  bVar2 = IO8(0x3c564) + 3;
  uVar1 = divide_two_integers((uint)bVar2,8);
  IO16(0x3c1e2) =
       (short)(((uint)(byte)((uint8_t *)&DAT_000fc6e8)[bVar2 & 7] << (((uint8_t *)&DAT_000fc6ed)[uVar1 & 0xff] & 0xf)) <<
              1);
  if ((BITS8(0x3c4de).b0 == 0)) {
    IO16(0x3c1e0) = *(const ushort *)(0xfc704 + ((uVar1 & 0xff) - 3) * 2);
  }
  else {
    IO16(0x3c1e0) = 0;
  }
  IO16(0x3c1e4) = IO16(0x3f3e6) & 0x7fff;
  return;
}

/* @k10d set_two_byte_state_pair_000ecd6c @ 0x000ecd6c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes 0 to DAT_000000d4 and 3 to DAT_000000d7.
 * summary:
 *   The function performs two simple global writes: it clears the byte at DAT_000000d4 and
 *   sets the byte at DAT_000000d7 to 3. It has no callees and no other side effects. The
 *   roles of these two globals are not determinable from the provided pseudocode.
 * @end */
void me_write_d7(void)

{
  IO8(0xd7) = 0x13;
  IO16(0xd4) = 0;
  IO8(0xd7) = 3;
  return;
}

/* @k10d set_two_byte_state_flags @ 0x000ecd80
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes 0 to DAT_000000d8 and 1 to DAT_000000db.
 * summary:
 *   The function performs two simple global writes: it clears the byte at DAT_000000d8 and
 *   sets the byte at DAT_000000db to 1. No other operations, branches, or callees are
 *   present. The roles of these two globals are not determinable from the provided
 *   pseudocode.
 * @end */
void set_two_byte_state_flags(void)

{
  IO8(0xdb) = 0x11;
  IO16(0xd8) = 0;
  IO8(0xdb) = 1;
  return;
}

/* @k10d set_two_byte_state_pair_000ecd94 @ 0x000ecd94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes the constant ae_values 0 and 3 to two adjacent global memory locations.
 * summary:
 *   The function unconditionally sets DAT_000000d8 to 0 and DAT_000000db to 3. It has no
 *   parameters, no return value, and no callees. The specific role of these globals is not
 *   determinable from the provided pseudocode.
 * @end */
void me_write_db(void)

{
  IO8(0xdb) = 0x13;
  IO16(0xd8) = 0;
  IO8(0xdb) = 3;
  return;
}

/* @k10d set_three_byte_flags_000ecda8 @ 0x000ecda8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes 0x90 to DAT_00000048, 0x12 to DAT_0000004e, and sets bit 0 of DAT_0000004f.
 * summary:
 *   The function performs three simple memory writes to low-address globals (0x48, 0x4e,
 *   0x4f). It sets specific byte ae_values and ORs bit 0 into the third location. No callees
 *   are invoked, and the roles of these globals are not determinable from the pseudocode
 *   alone.
 * @end */
void me_write_4e_1(void)

{
  byte bVar1;
  
  IO16(0x4e) = 0;
  IO16(0x48) = 400;
  IO16(0x4e) = 0x412;
  bVar1 = IO8(0x4f);
  IO8(0x4f) = bVar1 | 1;
  return;
}

/* @k10d set_three_byte_flags_000ecde4 @ 0x000ecde4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes fixed ae_values to two global bytes and sets the low bit of a third global byte.
 * summary:
 *   The function performs three simple memory writes: it stores 0xd0 into DAT_00000048,
 *   stores 0x12 into DAT_0000004e, and ORs the value 1 into DAT_0000004f. There are no
 *   callees, no MMIO operations, and no conditional logic. The role of these specific
 *   global variables is not determinable from the provided pseudocode and brief.
 * @end */
void me_write_4e_2(void)

{
  byte bVar1;
  
  IO16(0x4e) = 0;
  IO16(0x48) = 2000;
  IO16(0x4e) = 0x412;
  bVar1 = IO8(0x4f);
  IO8(0x4f) = bVar1 | 1;
  return;
}

/* @k10d write_three_bytes_to_low_memory @ 0x000ece20
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes the constants 0xd0 and 0x12 to addresses 0x50 and 0x56, and sets bit 0 of the
 *   byte at 0x57.
 * summary:
 *   The function performs three simple memory operations: stores 0xd0 at DAT_00000050,
 *   stores 0x12 at DAT_00000056, and ORs 1 into DAT_00000057. It has no callees and no
 *   arguments. The role of these specific low-memory locations is not determinable from the
 *   pseudocode alone.
 * @end */
void write_three_bytes_to_low_memory(void)

{
  byte bVar1;
  
  IO16(0x56) = 0;
  IO16(0x50) = 2000;
  IO16(0x56) = 0x412;
  bVar1 = IO8(0x57);
  IO8(0x57) = bVar1 | 1;
  return;
}

/* @k10d accumulate_ten_sample_values_000ece5c @ 0x000ece5c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads ten 16-bit ae_values from a memory-mapped register, sums them, and passes the total
 *   to a helper function.
 * summary:
 *   The function sets a flag in DAT_0000042c and initializes a counter. It loops ten times,
 *   waiting for bit 6 of DAT_00000079 to be set, then reads the 16-bit value from
 *   DAT_00000081 and adds it to a running sum. Finally, it calls divide_two_integers with
 *   the sum and the count (10).
 * @end */
void me_write_adc_init_sequence(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x42c);
  IO8(0x42c) = bVar1 | 4;
  IO16(0x7a) = 0x8223;
  IO16(0x3c210) = 0;
  IO8(0x3c20f) = 0;
  do {
    IO16(0x78) = 0x2200;
    BITS8(0x79).b7 = 1;
    BITS8(0x79).b1 = 1;
    bVar1 = IO8(0x79);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x79);
    }
    BITS8(0x79).b1 = 0;
    bVar1 = IO8(0x81);
    IO16(0x3c212) = (ushort)bVar1;
    IO16(0x3c210) = IO16(0x3c210) + IO16(0x3c212);
    IO8(0x3c20f) = IO8(0x3c20f) + 1;
  } while (IO8(0x3c20f) < 10);
  IO16(0x3c210) = divide_two_integers(IO16(0x3c210),10);
  return;
}

/* @k10d reset_state_by_mode @ 0x000ecede
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Resets a block of state variables and calls mode-specific routines based on param_2.
 * summary:
 *   The function stores param_1 into DAT_0003c25a and checks a flag in DAT_0003f3f2. If the
 *   flag is clear, it resets counters DAT_0003c24c and DAT_0003c24e to 4, clears other
 *   state variables, and sets bit 7 of DAT_0003c00b. It branches on param_2 (0, 1, or 2) to
 *   call update_state_and_wait or wait_and_update_state_flags and sets DAT_0003c25b
 *   accordingly. It then adjusts offsets in DAT_0003c228-22a based on flags and calls
 *   select_value_by_index and select_index_from_flags. Finally, it clears bit 7 of
 *   DAT_0003c00b and calls write_masked_field_and_call_two_routines.
 * @end */
int reset_state_by_mode(uint16_t param_1,int param_2)

{
  signed char cVar1;
  signed char cVar2;
  int iVar3;
  short sStack_1e;
  
  sStack_1e = 4;
  IO8(0x3c25a) = (undefined1)param_1;
  if ((BITS8(0x3f3f2).b0 == 0)) {
    if ((param_2 == 0) || (param_2 == 1)) {
      IO8(0x3c24d) = IO8(0x3c24c);
      IO8(0x3c24c) = 4;
    }
    if ((param_2 == 0) || (param_2 == 2)) {
      IO8(0x3c24f) = IO8(0x3c24e);
      IO8(0x3c24e) = 4;
    }
    IO8(0x3c1ec) = IO8(0x3c1ec) & 0x1f;
    IO8(0x3c256) = 0;
    IO8(0x3c257) = 0;
    IO8(0x3c252) = '\0';
    IO8(0x3c253) = '\0';
    BITS8(0x3c00b).b7 = 1;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    if (param_2 == 0) {
      IO8(0x3c25b) = 0;
      update_state_and_wait();
      wait_and_update_state_flags();
    }
    else if (param_2 == 1) {
      IO8(0x3c25b) = 1;
      update_state_and_wait();
    }
    else {
      IO8(0x3c25b) = 2;
      wait_and_update_state_flags();
    }
    if ((BITS8(0x3c02b).b7 == 0)) {
      me_write_4f(param_2);
      IO8(0x3c251) = IO8(0x3ce0a) - IO8(0x3c02d);
      if ((BITS8(0x3c066).b0 == 0)) {
        IO8(0x3c252) = '\x02';
        IO8(0x3c253) = '\x02';
      }
      if ((((BITS8(0x3c022).b5 != 0)) && ((BITS8(0x3c036).b0 == 0))) && ((BITS8(0x3c066).b0 == 0)))
      {
        IO8(0x3c252) = IO8(0x3c252) + -1;
        IO8(0x3c253) = IO8(0x3c253) + -1;
      }
    }
    BITS8(0x3c00b).b7 = 0;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    write_masked_field_and_call_two_routines(0xf,0);
    if ((param_2 == 0) || (param_2 == 2)) {
      IO8(0x3c25b) = 2;
      compute_sixteen_byte_table();
      select_value_by_index(param_1);
      cVar1 = IO8(0x3c228) + IO8(0x3c253);
      IO8(0x3c228) = cVar1 + -8;
      cVar2 = IO8(0x3c229) + IO8(0x3c253);
      IO8(0x3c229) = cVar2 + -8;
      IO8(0x3c22a) = IO8(0x3c22a) + IO8(0x3c253) + -8;
      if ((BITS8(0x3c020).b5 == 0)) {
        IO8(0x3c228) = cVar1 + -0xb;
        IO8(0x3c229) = cVar2 + -0xb;
      }
      if ((BITS8(0x3c1ec).b1 != 0)) {
        IO8(0x3c228) = IO8(0x3c228) + -2;
        IO8(0x3c229) = IO8(0x3c229) + -2;
      }
      sStack_1e = select_index_from_flags();
    }
    if ((param_2 == 0) || (param_2 == 1)) {
      IO8(0x3c25b) = 1;
      compute_sixteen_byte_table();
      select_value_by_index(param_1);
      cVar1 = IO8(0x3c228) + IO8(0x3c252);
      IO8(0x3c228) = cVar1 + -7;
      cVar2 = IO8(0x3c229) + IO8(0x3c252);
      IO8(0x3c229) = cVar2 + -7;
      IO8(0x3c22a) = IO8(0x3c22a) + IO8(0x3c252) + -7;
      if ((BITS8(0x3c020).b5 == 0)) {
        IO8(0x3c228) = cVar1 + -10;
        IO8(0x3c229) = cVar2 + -10;
      }
      if ((BITS8(0x3c1ec).b1 != 0)) {
        IO8(0x3c228) = IO8(0x3c228) + -2;
        IO8(0x3c229) = IO8(0x3c229) + -2;
      }
      sStack_1e = select_index_from_flags();
    }
    iVar3 = (int)sStack_1e;
  }
  else {
    IO8(0x3c24c) = 4;
    IO8(0x3c24e) = 4;
    iVar3 = 4;
  }
  return iVar3;
}

/* @k10d dispatch_state_transition_000ed122 @ 0x000ed122
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Performs a state transition based on param_1, executing a timed sequence of operations
 *   when param_1 is 0.
 * summary:
 *   The function branches on param_1. If 0, it calls compute_signed_delta_from_flag and
 *   write_masked_field_and_call_two_routines, then checks two bit flags in DAT_0003c396 and
 *   DAT_0003f3e1. If both are clear, it executes a sequence involving
 *   busy_wait_on_mode_flag, set_three_byte_flags_000ecde4, a 1000-unit delay
 *   (update_state_flags_and_status_byte), a wait loop on bit 2 of DAT_0000004f, clearing
 *   that bit, set_two_byte_state_pair_000ecd6c, and another delay. If the flags are set, it
 *   calls busy_wait_on_mode_flag with 2000. Finally, it calls compute_signed_delta_pair. If
 *   param_1 is 1, it only calls compute_signed_delta_pair. Otherwise, it calls
 *   compute_signed_delta_from_flag.
 * @end */
void me_write_4f(int param_1)

{
  byte bVar1;
  
  if (param_1 == 0) {
    compute_signed_delta_from_flag();
    write_masked_field_and_call_two_routines(0xf,7);
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      cc_busy_wait_on_mode_flag(0x2ee);
      me_write_4e_2();
      afs_update_state_flags_and_status_byte(1000);
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      me_write_d7();
      afs_update_state_flags_and_status_byte(1000);
    }
    else {
      cc_busy_wait_on_mode_flag(2000);
    }
    compute_signed_delta_pair();
  }
  else if (param_1 == 1) {
    compute_signed_delta_pair();
  }
  else {
    compute_signed_delta_from_flag();
  }
  return;
}

/* @k10d compute_signed_delta_pair @ 0x000ed19e
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Computes a signed difference between two 16-bit ae_values and stores the result and sign
 *   in adjacent globals.
 * summary:
 *   Calls FUN_000ed26e first. Then branches on bit 0 of DAT_0003c066. In one branch it
 *   stores DAT_0003c02d into DAT_0003c244 and computes DAT_0003c248 as (DAT_0003c240 -
 *   DAT_0003c02d) if non-negative, else 0. In the other branch it stores DAT_0003c02d into
 *   DAT_0003c246 and computes DAT_0003c24a as (DAT_0003c242 - DAT_0003c02d) if non-
 *   negative, else 0. The role of the DAT globals is not determinable from the pseudocode
 *   alone.
 * @end */
void compute_signed_delta_pair(void)

{
  me_set_3c00b_b0();
  if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x3c244) = IO8(0x3c02d);
    IO8(0x3c248) = '\0';
    if (IO8(0x3c02d) <= IO8(0x3c240)) {
      IO8(0x3c248) = IO8(0x3c240) - IO8(0x3c02d);
    }
  }
  else {
    IO8(0x3c246) = IO8(0x3c02d);
    if (IO8(0x3c242) < IO8(0x3c02d)) {
      IO8(0x3c24a) = '\0';
    }
    else {
      IO8(0x3c24a) = IO8(0x3c242) - IO8(0x3c02d);
    }
  }
  return;
}

/* @k10d compute_signed_delta_from_flag @ 0x000ed206
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a difference between two globals based on a flag bit, storing the result in
 *   one of two target globals.
 * summary:
 *   Calls FUN_000ed26e first. Then checks bit 0 of DAT_0003c066. If clear, it stores
 *   DAT_0003c02d into DAT_0003c245 and calculates DAT_0003c241 - DAT_0003c02d into
 *   DAT_0003c249 (clamped to 0 if negative). If set, it stores DAT_0003c02d into
 *   DAT_0003c247 and calculates DAT_0003c243 - DAT_0003c02d into DAT_0003c24b (clamped to 0
 *   if negative). The specific meaning of the DAT globals is unknown.
 * @end */
void compute_signed_delta_from_flag(void)

{
  me_set_3c00b_b0();
  if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x3c245) = IO8(0x3c02d);
    IO8(0x3c249) = '\0';
    if (IO8(0x3c02d) <= IO8(0x3c241)) {
      IO8(0x3c249) = IO8(0x3c241) - IO8(0x3c02d);
    }
  }
  else {
    IO8(0x3c247) = IO8(0x3c02d);
    if (IO8(0x3c243) < IO8(0x3c02d)) {
      IO8(0x3c24b) = '\0';
    }
    else {
      IO8(0x3c24b) = IO8(0x3c243) - IO8(0x3c02d);
    }
  }
  return;
}

/* @k10d FUN_000ed26e @ 0x000ed26e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_3c00b_b0(void)

{
  BITS8(0x3c00b).b0 = 1;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  cc_busy_wait_on_mode_flag(10);
  me_write_adc_init_sequence();
  IO8(0x3c02d) = (undefined1)IO16(0x3c210);
  BITS8(0x3c00b).b0 = 0;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  return;
}

/* @k10d update_state_and_wait @ 0x000ed2b2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates global state variables and conditionally waits for a flag bit to be set.
 * summary:
 *   The function calls write_masked_field_and_call_two_routines and busy_wait_on_mode_flag
 *   with varying arguments based on flags in DAT_0003c1ec, DAT_0003c396, and DAT_0003f3e1.
 *   It may enter a busy-wait loop checking bit 2 of DAT_0000004f, then clears that bit.
 *   Finally, it copies ae_values from DAT_0003c210 and DAT_0003c242 into several global
 *   variables and calls unsigned_divide with a calculated offset.
 * @end */
void update_state_and_wait(void)

{
  byte bVar1;
  
  write_masked_field_and_call_two_routines(0xf,7);
  if (((BITS8(0x3c1ec).b3 != 0)) && ((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
    cc_busy_wait_on_mode_flag(400);
    me_write_4e_2();
    afs_update_state_flags_and_status_byte(IO16(0x3c262) + 400);
    bVar1 = IO8(0x4f);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x4f);
    }
    bVar1 = IO8(0x4f);
    IO8(0x4f) = bVar1 & 0xfb;
    me_write_d7();
    if (IO8(0x3c25b) == '\0') {
      me_write_4e_2();
    }
    afs_update_state_flags_and_status_byte(1000);
  }
  else {
    cc_busy_wait_on_mode_flag(2000);
  }
  me_write_adc_init_sequence();
  IO8(0x3c02d) = (byte)IO16(0x3c210);
  bVar1 = IO8(0x3c02d);
  if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x3c240) = IO8(0x3c02d);
    bVar1 = IO8(0x3c242);
  }
  IO8(0x3c242) = bVar1;
  IO8(0x3ce0a) = IO8(0x3c02d);
  IO8(0x3c1ee) = unsigned_divide((uint)IO8(0x3c02d) * 0x2c,100);
  return;
}

/* @k10d wait_and_update_state_flags @ 0x000ed388
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Polls a status flag with delays and then copies a value to multiple global state
 *   variables.
 * summary:
 *   The function checks several global flags to determine a wait strategy, using busy-wait
 *   loops on DAT_0000004f bit 2 and calling delay functions with varying millisecond
 *   ae_values. It then copies a value from DAT_0003c210 to several globals and calls
 *   unsigned_divide with a scaled value.
 * @end */
void wait_and_update_state_flags(void)

{
  byte bVar1;
  
  write_masked_field_and_call_two_routines(0xf,1);
  if (((BITS8(0x3c1ec).b3 != 0)) && ((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
    if (IO8(0x3c25b) == '\0') {
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      afs_update_state_flags_and_status_byte(1000);
    }
    else {
      cc_busy_wait_on_mode_flag(400);
      me_write_4e_2();
      afs_update_state_flags_and_status_byte(IO16(0x3c262) + 400);
    }
    bVar1 = IO8(0x4f);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x4f);
    }
    BITS8(0x4f).b2 = 0;
    me_write_d7();
    bVar1 = IO8(0x4f);
    IO8(0x4f) = bVar1 & 0xfb;
    afs_update_state_flags_and_status_byte(1000);
  }
  else {
    cc_busy_wait_on_mode_flag(2000);
  }
  me_write_adc_init_sequence();
  IO8(0x3c02d) = (byte)IO16(0x3c210);
  bVar1 = IO8(0x3c02d);
  if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x3c241) = IO8(0x3c02d);
    bVar1 = IO8(0x3c243);
  }
  IO8(0x3c243) = bVar1;
  IO8(0x3ce0a) = IO8(0x3c02d);
  IO8(0x3c1ef) = unsigned_divide((uint)IO8(0x3c02d) * 0x2c,100);
  return;
}

/* @k10d select_value_by_index @ 0x000ed484
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies one of five consecutive 4-byte ae_values into a global based on a 0-4 index.
 * summary:
 *   The function takes an integer index and, if it is between 0 and 4, assigns the
 *   corresponding 4-byte value from the block starting at 0x0003c22c to the global at
 *   0x0003c228. It performs no other operations and has no callees. The role of the global
 *   and the meaning of the index are not determinable from the pseudocode alone.
 * @end */
void select_value_by_index(int param_1)

{
  if (param_1 == 0) {
    IO32(0x3c228) = IO32(0x3c230);
  }
  else if (param_1 == 1) {
    IO32(0x3c228) = IO32(0x3c234);
  }
  else if (param_1 == 2) {
    IO32(0x3c228) = IO32(0x3c238);
  }
  else if (param_1 == 3) {
    IO32(0x3c228) = IO32(0x3c23c);
  }
  else if (param_1 == 4) {
    IO32(0x3c228) = IO32(0x3c22c);
  }
  return;
}

/* @k10d select_index_from_flags @ 0x000ed4d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Selects a 1-4 index by comparing a flag-selected constant against three thresholds.
 * summary:
 *   The function uses bit flags in DAT_0003c02b, DAT_0003c066, DAT_0003c086, and
 *   DAT_0003c05d along with a mode byte DAT_0003c25b to pick a base value from constants
 *   DAT_0003c240 through DAT_0003c247. It compares this value against thresholds
 *   DAT_0003c228, DAT_0003c229, and DAT_0003c22a to derive an initial index (1-4), then
 *   adjusts it based on additional flag conditions. The final index and a secondary value
 *   are stored in DAT_0003c24c/DAT_0003c24e and DAT_0003c256/DAT_0003c257 respectively, and
 *   the index is returned.
 * @end */
int select_index_from_flags(void)

{
  signed char cVar1;
  undefined1 uVar2;
  int iVar3;
  undefined1 uVar4;
  
  iVar3 = 4;
  uVar4 = 4;
  if ((BITS8(0x3c02b).b7 == 0)) {
    if ((BITS8(0x3c066).b0 == 0)) {
      IO8(0x3c02d) = IO8(0x3c244);
      if (IO8(0x3c25b) == '\x02') {
        IO8(0x3c02d) = IO8(0x3c245);
      }
    }
    else if (IO8(0x3c25b) == '\x02') {
      IO8(0x3c02d) = IO8(0x3c247);
    }
    else {
      IO8(0x3c02d) = IO8(0x3c246);
    }
  }
  else if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x3c02d) = IO8(0x3c240);
    if (IO8(0x3c25b) == '\x02') {
      IO8(0x3c02d) = IO8(0x3c241);
    }
  }
  else if (IO8(0x3c25b) == '\x02') {
    IO8(0x3c02d) = IO8(0x3c243);
  }
  else {
    IO8(0x3c02d) = IO8(0x3c242);
  }
  cVar1 = IO8(0x3c24d);
  if (IO8(0x3c25b) != '\x01') {
    cVar1 = '\x04';
  }
  if (IO8(0x3c25b) == '\x02') {
    cVar1 = IO8(0x3c24f);
  }
  uVar2 = IO8(0x3c02d) < IO8(0x3c228);
  if ((bool)uVar2) {
    uVar4 = 3;
    iVar3 = 3;
  }
  if (IO8(0x3c02d) < IO8(0x3c229)) {
    uVar4 = 2;
    iVar3 = 2;
    uVar2 = 2;
  }
  if (IO8(0x3c02d) < IO8(0x3c22a)) {
    uVar4 = 1;
    iVar3 = 1;
    uVar2 = 3;
  }
  if ((BITS8(0x3c086).b2 == 0)) {
    if ((BITS8(0x3c066).b0 != 0)) {
      if (cVar1 == '\x04') {
        if (iVar3 == 2) {
          uVar4 = 3;
          iVar3 = 3;
        }
        if (iVar3 == 1) {
          uVar4 = 2;
          iVar3 = 2;
        }
      }
      if ((cVar1 == '\x01') && (iVar3 == 4)) {
        uVar4 = 3;
        iVar3 = 3;
      }
    }
    if ((BITS8(0x3c05d).b2 == 0)) {
      if ((cVar1 == '\x02') && ((iVar3 == 4 || (iVar3 == 3)))) {
        uVar4 = 2;
        iVar3 = 2;
      }
      if ((cVar1 == '\x03') && (iVar3 == 4)) {
        uVar4 = 3;
        iVar3 = 3;
      }
    }
  }
  if (IO8(0x3c25b) == '\x01') {
    IO8(0x3c24c) = uVar4;
    IO8(0x3c256) = uVar2;
  }
  if (IO8(0x3c25b) == '\x02') {
    IO8(0x3c24e) = uVar4;
    IO8(0x3c257) = uVar2;
  }
  return iVar3;
}

/* @k10d FUN_000ed620 @ 0x000ed620
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_0_b6_2(void)

{
  byte bVar1;
  
  write_masked_field_and_call_two_routines(0x1b,0x80);
  BITS8(0x0).b6 = 0;
  cc_busy_wait_on_mode_flag(0x14);
  BITS8(0x0).b2 = 1;
  cc_busy_wait_on_mode_flag(1);
  BITS8(0x0).b6 = 1;
  cc_wait_for_mode_flag_and_toggle(2);
  BITS8(0x0).b6 = 0;
  BITS8(0x0).b2 = 0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}

/* @k10d FUN_000ed66c @ 0x000ed66c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_f_b3(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xf);
  IO8(0xf) = bVar1 & 0xe7;
  BITS8(0xf).b3 = 1;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 | 0x18;
  cc_busy_wait_on_mode_flag(0x14);
  return;
}

/* @k10d clear_bit2_of_dat_00000005 @ 0x000ed698
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls FUN_000ed66c then clears bit 2 of the global DAT_00000005.
 * summary:
 *   The function first invokes the callee FUN_000ed66c, whose role is unknown. It then
 *   performs a bitwise AND of the global DAT_00000005 with 0xf7, which clears bit 2 (value
 *   0x04) of that global. No other side effects or MMIO accesses are visible in the
 *   pseudocode.
 * @end */
void me_write_5_1(void)

{
  byte bVar1;
  
  me_set_f_b3();
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0xf7;
  return;
}
