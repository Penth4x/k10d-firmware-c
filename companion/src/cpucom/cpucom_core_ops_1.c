/* cpucom_core_ops_1.c - Companion CPUCOM Core Part 1 (0xd5008..0xd57a4)
 * Consolidated from 27 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (cc_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"
#include "ram_flasher.h"

/* @k10d select_priority_level @ 0x000d5008
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Returns a small integer (2 or 3) based on input value and two global flag bits.
 * summary:
 *   The function initializes a return value to 3. It checks bit 5 of DAT_0003ce01; if set,
 *   it compares param_1 against specific ae_values (0xc, 0xd, 0x12, or >8) or checks bit 5 of
 *   DAT_0003cbd2 to potentially return 2 instead. The specific meaning of the input
 *   parameter and the global flags is not determinable from the code alone.
 * @end */
uint32_t __attribute__((noinline, noipa)) cc_select_priority_level(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 3;
  if ((BITS8(0x3ce01).b5 != 0)) {
    if (((param_1 == 0xc) || (param_1 == 0xd)) || (param_1 == 0x12) ||
        ((BITS8(0x3cbd2).b5 == 0) && (8 < param_1)) ||
        ((((param_1 == 0) || (param_1 == 2)) ||
         ((param_1 == 3 || ((param_1 == 5 || (param_1 == 6)))))) || (param_1 == 8))) {
      uVar1 = 2;
    }
  }
  return uVar1;
}


/* @k10d update_state_flags_and_call_helpers @ 0x000d5052
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Sets bits in DAT_0003cd2c and DAT_0003cbb7 based on flags in DAT_0003f258/f25a, and
 *   conditionally calls helper functions with _DAT_0003cc88/cc8c.
 * summary:
 *   The function reads low bits of DAT_0003f258 and checks various bit flags in
 *   DAT_0003f25a, DAT_0003cbd3, and DAT_0003ce06. It conditionally calls
 *   reverse_ushort_array_in_place, shift_and_accumulate_short_array, and
 *   shift_and_average_ushort_array with parameters derived from _DAT_0003cc88 and
 *   _DAT_0003cc8c, setting specific bits in DAT_0003cd2c and DAT_0003cbb7. Finally, it
 *   calls copy_two_byte_words_from_offset if bit 0 of DAT_0003cd2c is clear.
 * @end */
void __attribute__((noinline, noipa)) cc_update_state_flags_and_call_helpers(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = IO8(0x3f258) & 3;
  bVar2 = IO8(0x3f258) & 3;
  BITS8(0x3cb9b).b7 = 0;
  IO8(0x3cd2c) = IO8(0x3cd2c) & 0xf8;
  if (((((BITS8(0x3f25a).b3 != 0)) && ((IO8(0x3cbd3) & 0xf) != 0)) &&
      (((BITS8(0x3ce06).b3 == 0) || ((BITS8(0x3ce06).b2 == 0))))) || ((BITS8(0x3f25a).b4 != 0))) {
    reverse_ushort_array_in_place(1,IO32(0x3cc88),0x6f8);
    reverse_ushort_array_in_place(1,IO32(0x3cc8c),0x6f8);
    IO8(0x3cd2c) = IO8(0x3cd2c) | 3;
  }
  if (bVar1 != 0) {
    BITS8(0x3cbb7).b0 = 1;
    if ((((2 < (IO8(0x3cbd3) & 0xf)) && ((BITS8(0x3ce01).b5 == 0))) &&
        ((BITS8(0x3f25a).b6 != 0))) || ((BITS8(0x3f25a).b7 != 0))) {
      shift_and_accumulate_short_array((int)(1),(ushort *)(IO32(0x3cc88)));
      shift_and_accumulate_short_array((int)(1),(ushort *)(IO32(0x3cc8c)));
      IO8(0x3cd2c) = IO8(0x3cd2c) | 5;
    }
    shift_and_average_ushort_array((int)(1),(ushort *)(IO32(0x3cc88)));
    shift_and_average_ushort_array((int)(1),(ushort *)(IO32(0x3cc8c)));
    IO8(0x3cd2c) = IO8(0x3cd2c) | 5;
  }
  if (((BITS8(0x3ce01).b5 == 0)) && (1 < (IO8(0x3cbd3) & 0xf))) {
    if (1 < bVar2) {
      BITS8(0x3cbb7).b1 = 1;
      shift_and_average_ushort_array((int)(2),(ushort *)(IO32(0x3cc88)));
      shift_and_average_ushort_array((int)(2),(ushort *)(IO32(0x3cc8c)));
    }
    if ((((BITS8(0x3ce06).b3 == 0)) && (2 < (IO8(0x3cbd3) & 0xf))) && (2 < bVar2)) {
      BITS8(0x3cbb7).b2 = 1;
      shift_and_average_ushort_array((int)(4),(ushort *)(IO32(0x3cc88)));
      shift_and_average_ushort_array((int)(4),(ushort *)(IO32(0x3cc8c)));
    }
  }
  if ((IO8(0x3cd2c) & 1) == 0) {
    copy_two_byte_words_from_offset(IO32(0x3cc88),IO32(0x3cc8c));
  }
  return;
}


/* @k10d FUN_000d51a2 @ 0x000d51a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) cc_accumulate_offset_and_write_status(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar2 = 1;
  update_two_pointer_pairs();
  cc_accumulate_flag_based_offset();
  update_status_bits_from_flags();
  IO8(0x3cbb6) = IO8(0x3cb9b);
  if ((IO8(0x3cb9b) & 0x20) == 0) {
    uVar1 = cc_sum_four_dat_words();
    IO16(0x3ccc0) = (undefined2)(uVar1 >> 1);
    if (((BITS8(0x3ce00).b6 == 0)) || ('\0' < IO8(0x3cfc7))) {
      IO8(0x3cbd4) = IO8(0x3cbd4) & 0x7f;
    }
    compute_max_pair_diff();
    if (((IO8(0x3cbd4) & 2) != 0) || ((IO8(0x3cbd4) & 0x80) != 0)) {
      IO8(0x3cbd4) = IO8(0x3cbd4) & 0xfd;
      find_max_pairwise_diff_index();
      if ((int)((uint)IO16(0x3ccd8) - (uint)IO8(0x3f422)) < (int)(uint)IO16(0x3ccda)) {
        IO8(0x3ccd6) = IO8(0x3ccd7);
      }
    }
    af_safox_write_3cc92();
    uVar2 = 0;
  }
  return uVar2;
}


/* @k10d FUN_000d5236 @ 0x000d5236
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) cc_compute_derived_values_and_rotate(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((((BITS8(0x3ce01).b5 == 0)) || ((BITS8(0x3f259).b1 != 0))) && ((BITS8(0x3f258).b2 != 0))) {
    compute_four_derived_values();
    cc_accumulate_flag_based_offset();
    update_status_bits_from_flags();
    if ((BITS8(0x3cb9b).b5 == 0)) {
      IO16(0x3ccc2) = cc_sum_four_dat_words();
      if ((IO8(0x3f258) & 8) != 0) {
        if (IO16(0x3ccc2) < IO16(0x3ccc0)) {
          uVar1 = cc_accumulate_offset_and_update_pointers();
        }
        else {
          BITS8(0x3cbb7).b3 = 1;
          rotate_short_array_in_place((short *)(IO32(0x3cc88)));
          rotate_short_array_in_place((short *)(IO32(0x3cc8c)));
        }
      }
    }
    else {
      uVar1 = cc_accumulate_offset_and_update_pointers();
    }
  }
  return uVar1;
}


/* @k10d FUN_000d52b4 @ 0x000d52b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
bool __attribute__((noinline, noipa)) cc_accumulate_offset_and_update_pointers(void)

{
  BITS8(0x3cbb7).b4 = 1;
  update_two_pointer_pairs();
  cc_accumulate_flag_based_offset();
  update_status_bits_from_flags();
  return (BITS8(0x3cb9b).b5 != 0);
}


/* @k10d dispatch_state_machine_000d52dc @ 0x000d52dc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates multiple status flags to determine a state and calls a corresponding handler
 *   function.
 * summary:
 *   The function reads several global status variables (DAT_0003ce06, DAT_0003cbd4,
 *   DAT_0003cb80, DAT_0003cc95, DAT_0003cbef) to determine a control flow path. It calls
 *   adjust_byte_counter_by_mode and update_state_flags_and_values unconditionally in the
 *   main branch, then conditionally calls FUN_000d5358 or FUN_000d539c based on specific
 *   bit patterns in the status registers. It also modifies DAT_0003cb80 and DAT_0003cbd4 to
 *   update state flags. The return value indicates the selected state or action code.
 * @end */
int __attribute__((noinline, noipa)) cc_dispatch_state_machine(void)

{
  int iVar1;
  int iVar2;
  
  if (((BITS8(0x3ce06).b3 == 0)) && ((BITS8(0x3cbd4).b7 != 0))) {
    iVar1 = cc_check_flag_and_init_state();
  }
  else {
    adjust_byte_counter_by_mode();
    update_state_flags_and_values();
    iVar1 = 2;
    if (((IO8(0x3cb80) & 0x40) == 0) && ((IO8(0x3cb80) & 0x80) == 0)) {
      iVar1 = 4;
      if ((IO8(0x3cb80) & 2) == 0) {
        iVar2 = (int)IO8(0x3cc95);
        if (IO8(0x3cc95) < '\0') {
          iVar2 = -iVar2;
        }
        if ((iVar2 < 3) && ((BITS8(0x3cbef).b5 == 0))) {
          if ((IO8(0x3cb80) & 8) != 0) {
            iVar1 = cc_check_flag_and_init_state();
          }
        }
        else if ((IO8(0x3cbd4) & 0x40) != 0) {
          IO8(0x3cb80) = IO8(0x3cb80) | 0x40;
          iVar1 = 2;
        }
      }
      if (iVar1 == 4) {
        IO8(0x3cbd4) = IO8(0x3cbd4) & 0xfd | 1;
        iVar1 = cc_accumulate_delta_and_write_cc2a();
      }
    }
  }
  return iVar1;
}


/* @k10d FUN_000d5358 @ 0x000d5358
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) cc_check_flag_and_init_state(void)

{
  undefined4 uVar1;
  
  uVar1 = 2;
  if (((((BITS8(0x3ce01).b5 == 0)) || ((BITS8(0x3f259).b0 != 0))) && ((BITS8(0x3ce06).b3 == 0))) &&
     ((((BITS8(0x3cb80).b2 != 0) && (initialize_state_flags_and_buffers(), (IO8(0x3cb80) & 0x40) == 0)) &&
      (((IO8(0x3cb80) & 0x80) == 0 && ((IO8(0x3cb80) & 2) != 0)))))) {
    uVar1 = cc_accumulate_delta_and_write_cc2a();
  }
  return uVar1;
}


/* @k10d FUN_000d539c @ 0x000d539c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) cc_accumulate_delta_and_write_cc2a(void)

{
  undefined4 uVar1;
  
  uVar1 = 2;
  compute_signed_delta_and_store();
  BITS8(0x3cbb7).b5 = 0;
  accumulate_signed_delta();
  if ((BITS8(0x3ce00).b0 != 0)) {
    af_safox_write_3cc2a();
  }
  accumulate_signed_offset_adjustments();
  if (((BITS8(0x3ce01).b5 != 0)) && ((IO8(0x3cbd3) & 0x10) != 0)) {
    accumulate_signed_offset();
  }
  compute_signed_product_with_offset();
  if (((IO8(0x3cb80) & 0x40) == 0) &&
     (((((BITS8(0x3ce06).b3 != 0) || ((IO8(0x3cbd3) & 0xf) == 0)) ||
       (((IO8(0x3cbd3) & 0xf) < 3 && ((IO8(0x3cb80) & 2) != 0)))) ||
      (((2 < (IO8(0x3cbd3) & 0xf) && ((IO8(0x3cb80) & 2) != 0)) &&
       ((ushort)((ushort)IO8(0x3f1bb) * 2) <= IO16(0x3ccd4))))))) {
    IO8(0x3cb80) = IO8(0x3cb80) | 1;
    uVar1 = 3;
  }
  return uVar1;
}


/* @k10d accumulate_flag_based_offset @ 0x000d542e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a 16-bit value by conditionally adding constants based on several global flag
 *   bits, storing the result to DAT_0003ccc4.
 * summary:
 *   The function reads multiple global flag bytes (DAT_0003ce01, DAT_0003cbd3,
 *   DAT_0003cbb7, DAT_0003ce06, DAT_0003cf0e, DAT_0003cfd0) and conditionally adds various
 *   constants (DAT_0003cd4c, DAT_0003f402, DAT_0003f421, DAT_0003f420, DAT_0003f1ba,
 *   DAT_0003f19b) to compute a final value. It writes the result to the global variable
 *   DAT_0003ccc4. The logic involves checking bit 5 of DAT_0003ce01, the lower 4 bits of
 *   DAT_0003cbd3, and several other status bits to determine which offsets to apply,
 *   including a loop that adds DAT_0003f19b multiple times based on the mode value.
 * @end */
void __attribute__((noinline, noipa)) cc_accumulate_flag_based_offset(void)

{
  uint uVar1;
  
  if ((((BITS8(0x3ce01).b5 == 0)) || ((IO8(0x3cbd3) & 0xf) < 2)) || ((BITS8(0x3cbd3).b4 == 0)))
  {
    IO16(0x3ccc4) = (ushort)IO8(0x3cd4c);
    if ((BITS8(0x3cbb7).b4 != 0)) {
      IO16(0x3ccc4) = IO16(0x3ccc4) + IO16(0x3f402);
    }
    if ((BITS8(0x3ce06).b3 == 0)) {
      if ((BITS8(0x3cbb7).b5 != 0)) {
        IO16(0x3ccc4) = IO16(0x3ccc4) + IO8(0x3f421);
      }
    }
    else {
      IO16(0x3ccc4) = IO16(0x3ccc4) + IO8(0x3f420);
    }
    uVar1 = IO8(0x3cbd3) & 0xf;
    if (2 < uVar1) {
      IO16(0x3ccc4) = IO16(0x3ccc4) + IO8(0x3f1ba);
    }
    if ((BITS8(0x3cf0e).b7 == 0)) {
      if ((BITS8(0x3cf0e).b6 == 0)) {
        if (((BITS8(0x3cfd0).b0 != 0)) && ((IO8(0x3cbd3) & 0xf) != 0)) {
          if (2 < uVar1) {
            uVar1 = uVar1 - 1;
          }
          do {
            IO16(0x3ccc4) = IO16(0x3ccc4) + IO8(0x3f19b);
            uVar1 = uVar1 - 1;
          } while (0 < (int)uVar1);
        }
      }
      else {
        do {
          IO16(0x3ccc4) = IO16(0x3ccc4) + IO8(0x3f19b);
          uVar1 = uVar1 - 1;
        } while (-1 < (int)uVar1);
      }
    }
    else {
      IO16(0x3ccc4) = (ushort)IO8(0x3f19b) * 2 + IO16(0x3ccc4);
    }
  }
  else {
    IO16(0x3ccc4) = (ushort)IO8(0x3f406);
  }
  return;
}


/* @k10d sum_four_dat_words @ 0x000d54fe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the sum of four 32-bit ae_values stored at consecutive DAT addresses.
 * summary:
 *   The function reads four global variables (_DAT_0003ccc8, _DAT_0003ccca, _DAT_0003cccc,
 *   _DAT_0003ccce), casts them to unsigned integers, and returns their arithmetic sum. No
 *   memory writes, MMIO accesses, or kernel calls are performed. The role of the underlying
 *   data is unknown.
 * @end */
int __attribute__((noinline, noipa)) cc_sum_four_dat_words(void)

{
  return (uint)IO16(0x3ccce) + (uint)IO16(0x3ccc8) + (uint)IO16(0x3cccc) + (uint)IO16(0x3ccca);
}


/* @k10d copy_1798_bytes_from_rodata @ 0x000d55ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies 1798 bytes from a source region at offset 0xf8273 to a destination region at
 *   offset 0x3ebff.
 * summary:
 *   The function performs a byte-wise backward copy of 0x706 (1798) bytes. It reads from
 *   addresses starting at 0xf8273 and writes to addresses starting at 0x3ebff, decrementing
 *   both pointers until the counter reaches zero. No other side effects or callees are
 *   present.
 * Written by hand: copies our flasher image (ram_flasher.h) the way stock copies its 0x706 bytes from
 * 0xf8274 to 0x3ec00 -- a byte loop, last byte first.
 * @end */
void __attribute__((noinline, noipa)) cc_copy_1798_bytes_from_rodata(void)
{
  unsigned int n = FLASHER_MAX;
  do {
    n--;
    ((volatile unsigned char *)FLASHER_RUN)[n] = ((const unsigned char *)FLASHER_LOAD)[n];
  } while (n != 0);
}


/* @k10d copy_83_bytes_from_rodata @ 0x000d560c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies 83 bytes from a fixed source address into a destination buffer starting at
 *   DAT_0003f307.
 * summary:
 *   The function executes a loop that iterates 83 times (0x53 down to 0). In each
 *   iteration, it reads a byte from the address 0xf897b + index and writes it to the
 *   address DAT_0003f307 + index. There are no callees or external side effects visible in
 *   the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) cc_copy_83_bytes_from_rodata(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x53;
  do {
    iVar1 = iVar2 + -1;
    ((volatile uint8_t *)&DAT_0003f307)[iVar2] = *(undefined1 *)(iVar2 + 0xf897b);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}


/* @k10d call_d5642_with_100 @ 0x000d562c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls FUN_000d5642 with the constant argument 100.
 * summary:
 *   A one-line wrapper that invokes FUN_000d5642 passing the decimal constant 100. No other
 *   operations, side effects, or state changes are visible in this function. The role of
 *   FUN_000d5642 is unknown, so the semantic meaning of the 100 argument cannot be
 *   determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_d5642_with_100(void)

{
  cc_wait_for_mode_flag_and_toggle(100);
  return;
}


/* @k10d call_subroutine_with_ten @ 0x000d5630
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes FUN_000d5642 with the constant argument 10 and returns.
 * summary:
 *   This is a one-line wrapper that passes the integer 10 to FUN_000d5642. No other
 *   operations, memory accesses, or side effects are visible in the pseudocode. The role of
 *   FUN_000d5642 is unknown, so the specific behavior of this call cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_subroutine_with_ten(void)

{
  cc_wait_for_mode_flag_and_toggle(10);
  return;
}


/* @k10d call_subroutine_with_arg_5 @ 0x000d5634
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes FUN_000d5642 with the constant argument 5.
 * summary:
 *   The function is a one-line wrapper that calls FUN_000d5642 passing the integer 5. No
 *   other operations, memory accesses, or side effects are visible in the pseudocode. The
 *   role of FUN_000d5642 is unknown, so the semantic meaning of the argument 5 cannot be
 *   determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_subroutine_with_arg_5(void)

{
  cc_wait_for_mode_flag_and_toggle(5);
  return;
}


/* @k10d call_subroutine_with_arg_4 @ 0x000d5638
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes FUN_000d5642 with the constant argument 4 and returns.
 * summary:
 *   This function is a one-line wrapper that calls FUN_000d5642 passing the integer 4. It
 *   has no other logic, side effects, or state manipulation. The role of FUN_000d5642 is
 *   unknown, so the specific behavior of this wrapper cannot be determined beyond the
 *   mechanical call.
 * @end */
void __attribute__((noinline, noipa)) cc_call_subroutine_with_arg_4(void)

{
  cc_wait_for_mode_flag_and_toggle(4);
  return;
}


/* @k10d call_subroutine_with_arg_two @ 0x000d563c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes FUN_000d5642 with the constant argument 2 and returns.
 * summary:
 *   This is a one-line wrapper that passes the integer 2 to FUN_000d5642. No other
 *   operations, memory accesses, or side effects are visible in the pseudocode. The role of
 *   FUN_000d5642 is unknown, so the specific behavior of this call cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_subroutine_with_arg_two(void)

{
  cc_wait_for_mode_flag_and_toggle(2);
  return;
}


/* @k10d call_subroutine_with_mode_delay @ 0x000d5640
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calls busy_wait_on_mode_flag once with a value selected by bits 0-1 of DAT_00000484.
 * summary:
 *   The function reads the low two bits of DAT_00000484. If they equal 2, it passes 0x3e6
 *   to busy_wait_on_mode_flag; otherwise it passes 0x3dc. The do-while loop executes
 *   exactly one iteration. The role of DAT_00000484 and busy_wait_on_mode_flag is not
 *   determinable from the provided information.
 * @end */
void __attribute__((noinline, noipa)) cc_call_subroutine_with_mode_delay(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = 1;
  do {
    bVar1 = IO8(0x484);
    if ((bVar1 & 3) == 2) {
      uVar3 = 0x3e6;
    }
    else {
      uVar3 = 0x3dc;
    }
    cc_busy_wait_on_mode_flag(uVar3);
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}


/* @k10d FUN_000d5642 @ 0x000d5642
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_wait_for_mode_flag_and_toggle(int param_1)

{
  byte bVar1;
  undefined4 uVar2;
  
  for (; param_1 != 0; param_1 = param_1 + -1) {
    bVar1 = IO8(0x484);
    if ((bVar1 & 3) == 2) {
      uVar2 = 0x3e6;
    }
    else {
      uVar2 = 0x3dc;
    }
    cc_busy_wait_on_mode_flag(uVar2);
  }
  return;
}


/* @k10d call_subroutine_with_100 @ 0x000d566e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes busy_wait_on_mode_flag with the constant argument 100.
 * summary:
 *   This function is a one-line wrapper that calls busy_wait_on_mode_flag passing the
 *   decimal value 100. No other operations, memory accesses, or state changes are visible
 *   in the pseudocode. The role of busy_wait_on_mode_flag is unknown, so the overall
 *   purpose cannot be determined beyond this single call.
 * @end */
void __attribute__((noinline, noipa)) cc_call_subroutine_with_100(void)

{
  cc_busy_wait_on_mode_flag(100);
  return;
}


/* @k10d call_d5678_with_0x14 @ 0x000d5672
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes busy_wait_on_mode_flag with the constant argument 0x14.
 * summary:
 *   This function is a one-line wrapper that calls busy_wait_on_mode_flag passing the
 *   immediate value 0x14. It has no other logic, local state, or side effects beyond that
 *   single call. The role of busy_wait_on_mode_flag is unknown, so the semantic meaning of
 *   the 0x14 argument cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_d5678_with_0x14(void)

{
  cc_busy_wait_on_mode_flag(0x14);
  return;
}


/* @k10d wait_if_flag_is_two @ 0x000d5676
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Spins for 8 iterations if the low two bits of DAT_00000484 equal 2.
 * summary:
 *   Checks bits 0-1 of the global DAT_00000484. If the value is 2, it executes a tight loop
 *   decrementing a counter from 8 to 0, effectively a short busy-wait. No other side
 *   effects or callees are present. The role of DAT_00000484 is unknown.
 * @end */
void __attribute__((noinline, noipa)) cc_wait_if_flag_is_two(void)

{
  byte bVar1;
  int iVar2;
  
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    iVar2 = 8;
    do {
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}


/* @k10d busy_wait_on_mode_flag @ 0x000d5678
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Performs a busy-wait loop whose iteration count depends on param_1 and the value of
 *   DAT_00000484.
 * summary:
 *   Checks the low two bits of DAT_00000484. If they equal 2, it decrements a counter
 *   derived from param_1-2 down to zero. Otherwise, if param_1 exceeds 0x1f, it decrements
 *   a counter derived from (param_1-0x18)>>3 down to zero. No memory writes or function
 *   calls occur; the function only consumes CPU cycles in a tight loop.
 * @end */
void __attribute__((noinline, noipa)) cc_busy_wait_on_mode_flag(uint param_1)
{
  /* Written from stock (0xd5678): a delay calibrated in instructions. Ghidra kept the loop counts but not the
     NOP bodies, so the recompiled delay was ~10x short and every timing loop above it raced ahead.
     Fast clock (0x484 & 3 == 2): n-2 passes, the first 32 NOPs, the rest 25; otherwise (n-0x18)>>3 passes of
     9 NOPs (none below n = 0x20). */
  uint i;

  if ((IO8(0x484) & 3) == 2) {
    if (param_1 > 2) {
      i = param_1 - 2;
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      do {
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
      } while (--i != 0);
    }
  }
  else if (param_1 >= 0x20) {
    i = (param_1 - 0x18) >> 3;
    do {
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
    } while (--i != 0);
  }
}


/* @k10d wait_for_bit4_flag @ 0x000d5716
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets a status byte and polls a flag register until bit 4 is set.
 * summary:
 *   Writes 0xf9 to DAT_00000050. If DAT_00000484 & 3 equals 2, it enters an infinite loop
 *   after waiting for bit 4 of DAT_00000057. Otherwise, it writes 0x13 to DAT_00000056 and
 *   waits for bit 4 of DAT_00000057 to be set before returning. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_wait_for_bit4_flag(void)
{
  cc_wait_timer_periods(2);
}


/* @k10d wait_for_bit2_of_dat_00000057 @ 0x000d571a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes constants to DAT_00000050 and DAT_00000056, then busy-waits until bit 2 of
 *   DAT_00000057 is set.
 * summary:
 *   The function sets DAT_00000050 to 0x7c. If DAT_00000484 & 3 equals 2, it enters an
 *   infinite loop after waiting for bit 2 of DAT_00000057. Otherwise, it sets DAT_00000056
 *   to 0x13 and waits for bit 2 of DAT_00000057 to be set before returning. No callees are
 *   present.
 * @end */
void __attribute__((noinline, noipa)) cc_wait_for_bit2_of_dat_00000057(void)
{
  cc_wait_timer_periods(1);
}


/* @k10d wait_timer_periods_000d571c @ 0x000d571c
 * name: descriptive (shared body of the wait_* entry stubs)
 * purpose:
 *   Waits n timer periods (n * 0x7d ticks) on timer 0x50/0x56, polling bit 2 of 0x57; in mode
 *   (0x484 & 3) == 2 the timer runs at the slower setting and three extra periods elapse first.
 * summary:
 *   Stock's entry stubs (0xd570a, 0xd570e, 0xd5712, 0xd5716, 0xd571a) load n into r4 and branch
 *   here; it is a function of its own, called by each stub's C (before, every stub carried a
 *   private static copy of this body).
 * @end */
void __attribute__((noinline, noipa)) cc_wait_timer_periods(int n)
{
  if (n != 0) {
    IO16(0x50) = (unsigned short)(n * 0x7d - 1);
    IO16(0x56) = 0;
    if ((IO8(0x484) & 3) == 2) {
      IO16(0x56) = 0x813;
      while (!BITS8(0x57).b2) {
      }
      BITS8(0x57).b2 = 0;
      while (!BITS8(0x57).b2) {
      }
      BITS8(0x57).b2 = 0;
      while (!BITS8(0x57).b2) {
      }
      BITS8(0x57).b2 = 0;
    }
    else {
      IO16(0x56) = 0x413;
    }
    while (!BITS8(0x57).b2) {
    }
  }
}


/* @k10d write_two_byte_status_pair @ 0x000d57a4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Writes a computed value to DAT_00000050 and a mode flag to DAT_00000056, then waits for
 *   bit 2 of DAT_00000057.
 * summary:
 *   The function branches on the low two bits of DAT_00000484. In one path it stores a
 *   clamped offset derived from param_1 into DAT_00000050 and sets DAT_00000056 to 0x13,
 *   then polls DAT_00000057 for bit 2 and clears it. In the other path it stores a
 *   shifted/clamped value into DAT_00000050, sets DAT_00000056 to 3, and polls DAT_00000057
 *   for bit 2 without clearing it. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_write_two_byte_status_pair(uint param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  short sVar4;
  
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    if (param_1 < 6) {
      sVar4 = 0;
    }
    else {
      sVar4 = (short)param_1 + -4;
    }
    IO16(0x50) = sVar4;
    IO16(0x56) = 0;
    IO16(0x56) = 0x413;
    do {
      bVar1 = IO8(0x57);
    } while ((bVar1 & 4) == 0);
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfb;
  }
  else {
    uVar2 = param_1 + 1 >> 1;
    iVar3 = uVar2 - 0x18;
    if (uVar2 < 0x18 || iVar3 == 0) {
      iVar3 = 0;
    }
    IO16(0x50) = (short)iVar3;
    IO16(0x56) = 0;
    IO16(0x56) = 3;
  }
  do {
    bVar1 = IO8(0x57);
  } while ((bVar1 & 4) == 0);
  return;
}

