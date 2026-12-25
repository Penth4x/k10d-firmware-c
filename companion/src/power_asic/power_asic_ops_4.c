/* power_asic_ops_4.c - Companion Power/ASIC Operations Part 4 (0xe60b2..0xe6c7e)
 * Consolidated from 28 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'power'/'battery'/'charge'/'voltage'/'asic' only in module prefix (pa_), functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d update_two_counter_deltas @ 0x000e60b2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes deltas between two RAM counters and their stored baselines, setting a flag bit
 *   if non-zero.
 * summary:
 *   The function calculates the difference between bRam000000b6 and DAT_0003c04e, and
 *   between DAT_000000b5 and DAT_0003c04f, storing the results divided by 2 into
 *   DAT_0003c043 and DAT_0003c044. If either delta is non-zero, it sets bit 5 (0x20) in
 *   DAT_0003c021. It then conditionally updates the baseline values (DAT_0003c04e and
 *   DAT_0003c04f) based on the LSB of the source counters and specific bits in
 *   DAT_00000003, potentially resetting associated control bytes (DAT_000000b5/b7 and
 *   DAT_000000b9/bb).
 * @end */
void update_two_counter_deltas(void)

{
  byte bVar1;
  signed char cVar2;
  
  cVar2 = IO8(0xb3);
  IO8(0x3c043) = (signed char)(cVar2 - IO8(0x3c04e)) / '\x02';
  cVar2 = IO8(0xb2);
  IO8(0x3c044) = (signed char)(cVar2 - IO8(0x3c04f)) / '\x02';
  if ((IO8(0x3c043) != '\0') || (IO8(0x3c044) != '\0')) {
    BITS8(0x3c021).b5 = 1;
  }
  cVar2 = IO8(0xb3);
  if (IO8(0x3c04e) != cVar2) {
    bVar1 = IO8(0xb3);
    if ((bVar1 & 1) == 0) {
      IO8(0x3c04e) = IO8(0xb3);
    }
    else {
      bVar1 = IO8(0x3);
      if (((bVar1 & 4) != 0) && (bVar1 = IO8(0x3), (bVar1 & 8) != 0)) {
        BITS8(0xb7).b7 = 0;
        BITS8(0xb5).b3 = 0;
        bVar1 = IO8(0xb7);
        IO8(0xb7) = bVar1 | 0x80;
        IO8(0x3c043) = '\0';
        IO8(0x3c04e) = '\0';
      }
    }
  }
  cVar2 = IO8(0xb2);
  if (IO8(0x3c04f) != cVar2) {
    bVar1 = IO8(0xb2);
    if ((bVar1 & 1) == 0) {
      IO8(0x3c04f) = IO8(0xb2);
    }
    else {
      bVar1 = IO8(0x3);
      if (((bVar1 & 0x20) != 0) && (bVar1 = IO8(0x3), (bVar1 & 0x40) != 0)) {
        BITS8(0xbb).b7 = 0;
        BITS8(0xb9).b3 = 0;
        bVar1 = IO8(0xbb);
        IO8(0xbb) = bVar1 | 0x80;
        IO8(0x3c044) = '\0';
        IO8(0x3c04f) = '\0';
      }
    }
  }
  return;
}

/* @k10d clamp_two_byte_counters @ 0x000e619e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clamps two byte-sized state variables to be within one unit of two RAM input values.
 * summary:
 *   The function reads two byte values from RAM (cRam000000b6 and _DAT_000000b2) and
 *   compares them against two stored byte variables (DAT_0003c04e and DAT_0003c04f). It
 *   updates each stored variable to match the input value if the difference exceeds one
 *   unit in either direction. No callees are invoked, and the function only performs local
 *   memory updates.
 * @end */
void clamp_two_byte_counters(void)

{
  signed char cVar1;
  
  cVar1 = IO8(0xb3);
  if ((IO8(0x3c04e) < cVar1) && (cVar1 = IO8(0xb3), IO8(0x3c04e) + 1 < (int)cVar1)) {
    IO8(0x3c04e) = IO8(0xb3);
  }
  cVar1 = IO8(0xb3);
  if ((cVar1 < IO8(0x3c04e)) && (cVar1 = IO8(0xb3), (int)cVar1 < IO8(0x3c04e) + -1)) {
    IO8(0x3c04e) = IO8(0xb3);
  }
  cVar1 = IO8(0xb2);
  if ((IO8(0x3c04f) < cVar1) && (cVar1 = IO8(0xb2), IO8(0x3c04f) + 1 < (int)cVar1)) {
    IO8(0x3c04f) = IO8(0xb2);
  }
  cVar1 = IO8(0xb2);
  if ((cVar1 < IO8(0x3c04f)) && (cVar1 = IO8(0xb2), (int)cVar1 < IO8(0x3c04f) + -1)) {
    IO8(0x3c04f) = IO8(0xb2);
  }
  return;
}

/* @k10d test_and_clear_bit @ 0x000e6238
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Tests a bit in a global byte, clears it if set, and returns whether it was set.
 * summary:
 *   Reads DAT_0003c034 and checks if its least significant bit is set. If the bit is set,
 *   it updates DAT_0003c032 with the value of DAT_0003c030 and clears the bit in
 *   DAT_0003c030. Returns true if the bit was set, false otherwise. No callees are invoked.
 * @end */
bool test_and_clear_bit(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x1);
  bVar1 = bVar1 & IO8(0x3c034);
  if (bVar1 != IO8(0x3c034)) {
    IO8(0x3c032) = IO8(0x3c030);
    IO8(0x3c030) = (IO8(0x3c034) ^ 0xff) & IO8(0x3c030) | bVar1;
  }
  return bVar1 != IO8(0x3c034);
}

/* @k10d check_and_clear_status_bits @ 0x000e6280
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks a set of flag bits across four global variables and clears one specific bit if
 *   set.
 * summary:
 *   The function evaluates multiple bit flags in DAT_0003c022, DAT_0003c123, DAT_0003c331,
 *   and DAT_0003c395. If any of the specified bits are set, it returns 1; otherwise, it
 *   returns 0. Additionally, if bit 4 (0x10) of DAT_0003c331 is set, it clears that bit
 *   before returning. No callees are invoked.
 * @end */
uint32_t check_and_clear_status_bits(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (((((BITS8(0x3c022).b2 != 0)) || ((BITS8(0x3c123).b7 != 0))) || ((BITS8(0x3c123).b5 != 0)))
     || ((((IO8(0x3c331) & 0x10) != 0 || ((BITS8(0x3c395).b0 != 0))) || ((BITS8(0x3c022).b3 != 0)))))
  {
    uVar1 = 1;
  }
  if ((IO8(0x3c331) & 0x10) != 0) {
    IO8(0x3c331) = IO8(0x3c331) & 0xef;
  }
  return uVar1;
}

/* @k10d FUN_000e62be @ 0x000e62be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t pa_set_3c07e_b4(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  iVar1 = pa_set_3c030_b2();
  if (((iVar1 != 0) || (iVar1 = pa_return_zero_2(), iVar1 != 0)) || (iVar1 = pa_set_3c066_b4_2(), iVar1 != 0)
     ) {
    iVar1 = pa_set_3c066_b4_2();
    if ((iVar1 != 0) || ((BITS8(0x3c066).b6 != 0))) {
      BITS8(0x3c07e).b4 = 1;
    }
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d update_status_flags_000e62f4 @ 0x000e62f4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally sets and clears bits in several global status variables based on current
 *   flag states.
 * summary:
 *   The function checks combinations of bits in DAT_0003c066, DAT_0003c32c, DAT_0003c067,
 *   and DAT_0003c075 to potentially set bit 4 of DAT_0003c066. It then checks DAT_0003c392
 *   and DAT_00000001 to decide whether to call check_and_clear_state_flags_000ce88c and
 *   clear specific bits in DAT_0003c330, DAT_0003c038, and DAT_0003c06e. The role of the
 *   specific flags and the called function is not determinable from the provided context.
 * @end */
void pa_set_3c066_b4_1(void)

{
  byte bVar1;
  
  if ((((BITS8(0x3c066).b0 == 0)) && ((BITS8(0x3c32c).b1 != 0))) && ((BITS8(0x3c067).b1 == 0))) {
    if ((((IO8(0x3c075) & 0xf) != 4) && ((BITS8(0x3c067).b4 == 0))) && ((IO8(0x3c075) & 0xf) != 0)
       ) {
      BITS8(0x3c066).b4 = 1;
    }
  }
  if (((IO8(0x3c392) != '\x02') && (IO8(0x3c392) != '\x03')) ||
     ((bVar1 = IO8(0x1), (bVar1 & 4) != 0 || ((BITS8(0x3c066).b0 == 0))))) {
    bVar1 = IO8(0x1);
    if ((bVar1 & 4) != 0) {
      sm_check_and_clear_state_flags();
    }
    IO8(0x3c330) = IO8(0x3c330) & 0x88;
    BITS8(0x3c038).b2 = 0;
    IO8(0x3c06e) = 0;
  }
  return;
}

/* @k10d check_and_set_state_flag_000e6376 @ 0x000e6376
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Checks a combination of four global state flags and sets bit 4 of DAT_0003c066 if
 *   conditions are met.
 * summary:
 *   The function evaluates a complex boolean condition involving DAT_0003c066,
 *   DAT_0003c32c, DAT_0003c067, and DAT_0003c075. If the condition is true, it sets bit 4
 *   (0x10) in DAT_0003c066 and returns 1; otherwise, it returns 0. No other side effects or
 *   callees are present.
 * @end */
uint32_t __attribute__((noipa)) pa_set_3c066_b4_2(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (((((BITS8(0x3c066).b0 == 0)) && ((BITS8(0x3c32c).b1 != 0))) && ((BITS8(0x3c067).b1 == 0))) &&
     ((((IO8(0x3c075) & 0xf) != 4 && ((BITS8(0x3c067).b4 == 0))) && ((IO8(0x3c075) & 0xf) != 0))))
  {
    BITS8(0x3c066).b4 = 1;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_two_flag_bits_clear @ 0x000e63ac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns 1 if bit 0 of DAT_0003c066 and bit 1 of DAT_0003c067 are both clear, else 0.
 * summary:
 *   Reads two global bytes and tests specific bits: bit 0 of DAT_0003c066 and bit 1 of
 *   DAT_0003c067. Returns 1 when both bits are zero, otherwise 0. No callees or side
 *   effects; the role of the underlying flags is not determinable from this code alone.
 * @end */
uint32_t check_two_flag_bits_clear(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (((BITS8(0x3c066).b0 == 0)) && ((BITS8(0x3c067).b1 == 0))) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d clear_status_flag_bits_000e63c2 @ 0x000e63c2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Clears specific bits in several status/control words and zeroes a small group of
 *   counters.
 * summary:
 *   Calls clear_flag_and_run_cleanup, then clears bit 2 of DAT_0003c32c and bit 2 of
 *   DAT_0003c066. It zeroes DAT_000000f6, DAT_0003c072, DAT_0003c073, and DAT_0003c074. If
 *   bit 5 of DAT_0003c030 is set, it also zeroes _DAT_0003c398.
 * @end */
void pa_set_3c32c_b1_1(void)

{
  clear_flag_and_run_cleanup();
  IO16(0xf6) = 0;
  BITS8(0x3c32c).b1 = 0;
  IO8(0x3c066) = IO8(0x3c066) & 0xcf;
  IO8(0x3c072) = 0;
  IO8(0x3c073) = 0;
  IO8(0x3c074) = 0;
  if ((BITS8(0x3c030).b5 != 0)) {
    IO16(0x3c398) = 0;
  }
  return;
}

/* @k10d check_and_clear_flag_bit_000e640a @ 0x000e640a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Checks if bit 2 of DAT_0003c030 or bit 6 of DAT_0003c066 is set, clears bit 2 of
 *   DAT_0003c030 if so, and returns 1.
 * summary:
 *   The function tests bit 2 of the global variable DAT_0003c030 and bit 6 of DAT_0003c066.
 *   If either condition is true, it clears bit 2 of DAT_0003c030 (by ANDing with 0xfb) and
 *   returns 1. Otherwise, it returns 0. No other side effects or callees are present.
 * @end */
uint32_t __attribute__((noipa)) pa_set_3c030_b2(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (((BITS8(0x3c030).b2 != 0)) || ((BITS8(0x3c066).b6 != 0))) {
    BITS8(0x3c030).b2 = 0;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_and_run_state_transitions_000e6426 @ 0x000e6426
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a complex set of bit flags in DAT_0003c0xx globals to determine if a state
 *   transition is allowed, and if so, calls a sequence of transition functions.
 * summary:
 *   The function checks multiple conditions involving bits in DAT_0003c030, DAT_0003c05d,
 *   DAT_0003c066, DAT_0003c000, DAT_0003c081, and DAT_0003c067. If the conditions are met,
 *   it conditionally calls FUN_000e786a, then unconditionally calls
 *   initialize_global_state, configure_gpio_port_bits, and clear_and_reset_flag_bytes, and
 *   returns 1. It always clears bit 1 of DAT_0003c05d before returning. The specific
 *   meaning of the flags and the callees is not determinable from the provided information.
 * @end */
uint32_t pa_write_3c081(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (((((((BITS8(0x3c030).b2 == 0)) || ((BITS8(0x3c05d).b1 != 0))) && ((BITS8(0x3c066).b4 == 0)))
       && ((BITS8(0x3c066).b5 == 0))) ||
      (((((BITS8(0x3c030).b2 == 0) && ((BITS8(0x3c066).b4 != 0))) && ((BITS8(0x3c000).b3 != 0))) &&
       ((((BITS8(0x3c030).b0 == 0) || ((BITS8(0x3c000).b4 == 0))) || ((BITS8(0x3c000).b5 == 0))))
       ))) || ((IO8(0x3c081) == '\x01' || ((BITS8(0x3c067).b4 != 0))))) {
    if (((BITS8(0x3c066).b0 == 0)) && ((BITS8(0x3c05d).b1 == 0))) {
      pa_set_b_b3();
    }
    initialize_global_state();
    configure_gpio_port_bits();
    clear_and_reset_flag_bytes();
    uVar1 = 1;
  }
  IO8(0x3c05d) = IO8(0x3c05d) & 0xfd;
  return uVar1;
}

/* @k10d check_and_run_shutdown_sequence @ 0x000e64ae
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks status flags and, if active, executes a sequence of cleanup calls before
 *   returning a status code.
 * summary:
 *   The function evaluates three conditions: bit 2 of DAT_0003c030, the return value of
 *   check_and_set_state_flag_000e6376, and bit 6 of DAT_0003c066. If any condition is true,
 *   it calls a series of functions (pa_set_3_b3,
 *   clear_flag_4_and_call_helper, FUN_000db802, etc.) that appear to perform system cleanup
 *   or state transitions. It returns 2 if the sequence was executed, or 0 otherwise.
 * @end */
uint32_t check_and_run_shutdown_sequence(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((((BITS8(0x3c030).b2 != 0)) || (iVar1 = pa_set_3c066_b4_2(), iVar1 != 0)) ||
     ((BITS8(0x3c066).b6 != 0))) {
    pa_set_3_b3();
    clear_flag_4_and_call_helper();
    afs_clear_flag_and_set_status_bits();
    if ((BITS8(0x3c030).b2 != 0)) {
      lens_dispatch_pending_status();
    }
    lens_update_low_three_bits(0);
    lens_update_low_nibble(0);
    lens_call_four_helpers();
    configure_gpio_port_bits();
    initialize_global_state();
    pa_set_3c086_b0();
    uVar2 = 2;
  }
  return uVar2;
}

/* @k10d clear_status_flag_bits_000e6514 @ 0x000e6514
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in several global flag variables and resets a few to zero.
 * summary:
 *   The function performs a series of bitwise AND operations on global variables
 *   (DAT_0003c330, DAT_0003c41d, DAT_0003c086, DAT_0003c038, DAT_0003c4dd) to clear
 *   specific bits. It also unconditionally sets DAT_0003c06e and _DAT_0003c332 to 0.
 *   Conditionally, if bit 0 of DAT_0003c066 is clear, it sets DAT_0003c02f to 0. No MMIO
 *   writes or function calls are observed.
 * @end */
void pa_set_3c086_b0(void)

{
  if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x3c02f) = 0;
  }
  IO8(0x3c330) = IO8(0x3c330) & 0x88;
  IO8(0x3c06e) = 0;
  IO8(0x3c41d) = IO8(0x3c41d) & 0xfc;
  BITS8(0x3c086).b0 = 0;
  IO16(0x3c332) = 0;
  IO8(0x3c038) = IO8(0x3c038) & 99;
  BITS8(0x3c4dd).b2 = 0;
  return;
}

/* @k10d check_and_set_flag_if_idle @ 0x000e656c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks two status bits and a sub-function result, then sets bit 2 of a global flag if
 *   all conditions pass.
 * summary:
 *   The function first verifies that bit 0 of DAT_0003c02f is clear and bit 7 of
 *   DAT_0003c018 is clear. It then calls check_bit7_of_dat_0003c003 and proceeds only if
 *   that returns 0. If successful, it calls four other functions
 *   (pa_set_3_b3, call_five_unnamed_functions,
 *   wait_for_status_flag, call_single_helper) and sets bit 2 (value 4) of DAT_0003c1eb. It
 *   returns 4 on success, 0 otherwise.
 * @end */
uint32_t check_and_set_flag_if_idle(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((((BITS8(0x3c02f).b0 == 0)) && ((BITS8(0x3c018).b7 == 0))) &&
     (iVar1 = pa_read_3c003(), iVar1 == 0)) {
    pa_set_3_b3();
    call_five_unnamed_functions();
    BITS8(0x3c1eb).b2 = 1;
    wait_for_status_flag();
    call_single_helper();
    uVar2 = 4;
  }
  return uVar2;
}

/* @k10d check_bit7_of_dat_0003c003 @ 0x000e65a4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads bit 7 of DAT_0003c003 and returns true if it is clear, after calling three helper
 *   functions.
 * summary:
 *   The function calls write_masked_field_and_call_two_routines(6,0xc),
 *   cc_call_d5678_with_0x14(), and write_nibble_to_ram_region(0x13) in sequence. It then reads
 *   the byte at DAT_0003c003, masks it with 0x80 to test bit 7, and calls
 *   write_masked_field_and_call_two_routines(6,0). It returns true if bit 7 was 0, false
 *   otherwise. The roles of the callees and the DAT global are unknown.
 * @end */
bool __attribute__((noipa)) pa_read_3c003(void)

{
  byte bVar1;
  
  write_masked_field_and_call_two_routines(6,0xc);
  cc_call_d5678_with_0x14();
  write_nibble_to_ram_region(0x13);
  bVar1 = IO8(0x3c003) & 0x80;
  write_masked_field_and_call_two_routines(6,0);
  return bVar1 == 0;
}

/* @k10d return_zero_stub_000e65e0 @ 0x000e65e0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the constant value 0 with no side effects.
 * summary:
 *   The function body consists solely of a return statement yielding 0. It takes no
 *   arguments and performs no memory accesses or calls. It is invoked by
 *   run_camera_state_loop_000e4680.
 * @end */
uint32_t pa_return_zero(void)

{
  return 0;
}

/* @k10d process_mode_transition_request @ 0x000e65e4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks state flags and executes a sequence of cleanup and initialization routines if a
 *   transition condition is met.
 * summary:
 *   The function evaluates bits in DAT_0003c331 and DAT_0003c075 to determine if a state
 *   change is required. If the condition is met, it clears a flag in DAT_0003c331 and calls
 *   call_subroutine_with_arg_9 if DAT_0003c00f bit 6 is clear. It then performs a series of
 *   operations including calling set_flag_and_call_helper_000db7a8, call_d5642_with_100,
 *   clear_bit1_of_dat_0003ce01, af_safox_set_3cf09_b3, and
 *   call_subroutine_with_0x40, while setting and clearing various bits in DAT_0003c214,
 *   DAT_0003c066, DAT_0003c07e, and DAT_00000002. It also calls initialize_state_block with
 *   an argument of 1000, run_timed_polling_loop, run_five_iteration_state_loop,
 *   FUN_000d5642 with 0x14, wait_for_status_flag, clear_three_flag_bits, and FUN_000ddea0.
 *   Returns 1 if the transition logic was executed, 0 otherwise.
 * @end */
uint32_t process_mode_transition_request(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if (((IO8(0x3c331) & 0x40) != 0) || ((IO8(0x3c075) & 0xf) == 4)) {
    IO8(0x3c331) = IO8(0x3c331) & 0xbf;
    if ((BITS8(0x3c00f).b6 == 0)) {
      call_subroutine_with_arg_9();
    }
    if (((BITS8(0x3c02f).b3 != 0)) || ((BITS8(0x3c003).b4 == 0))) {
      if (((BITS8(0x3c036).b0 == 0)) && (iVar2 = afs_set_flag_and_call_helper(), iVar2 != 0)) {
        cc_call_d5642_with_100();
      }
      if ((BITS8(0x3ce01).b0 != 0)) {
        sm_clear_bit1_of_dat_0003ce01();
      }
      af_safox_set_3cf09_b3();
      cc_call_subroutine_with_0x40();
      IO8(0x3c214) = IO8(0x3c214) | 1;
      BITS8(0x3c066).b6 = 1;
      BITS8(0x3c07e).b1 = 0;
      afs_initialize_state_block(1000);
      run_timed_polling_loop();
      BITS8(0x2).b0 = 0;
      run_five_iteration_state_loop();
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfd;
      cc_wait_for_mode_flag_and_toggle(0x14);
      wait_for_status_flag();
      clear_three_flag_bits();
      IO8(0x3c214) = IO8(0x3c214) & 0xfe;
      IO8(0x3c2ca) = 0;
      afs_clear_state_block_and_dispatch();
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d run_five_iteration_state_loop @ 0x000e66b6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Executes a five-iteration loop that updates state flags and calls a sequence of
 *   subsystem functions.
 * summary:
 *   The function initializes several global variables and enters a do-while loop that runs
 *   exactly five times (controlled by sVar1). Inside the loop, it branches based on bits in
 *   DAT_0003c02f and DAT_0003c003 to call different state transition functions
 *   (pa_write_6_2, pa_write_6_3,
 *   pa_write_3c021_1). It also waits for a specific bit in DAT_0000004f to
 *   be set before clearing it and calling a delay function
 *   (update_status_flags_and_counters_000de274). The loop increments counters in
 *   DAT_0003c024, DAT_0003c026, and DAT_0003c028 on each iteration.
 * @end */
void run_five_iteration_state_loop(void)

{
  byte bVar1;
  short sVar2;
  
  sVar2 = 5;
  IO8(0x3c028) = 0;
  IO16(0x3c024) = 0;
  pa_write_6_3();
  clear_three_status_bits();
  pa_write_3c021_1();
  clear_status_bits_and_dispatch();
  IO8(0xdb) = 0x1f;
  IO16(0xd8) = 0;
  IO16(0xea) = 0x7a12;
  IO16(0xec) = 1;
  IO8(0xdb) = 0xb;
  me_write_4e_2();
  do {
    if (((BITS8(0x3c02f).b3 == 0)) && ((BITS8(0x3c003).b4 != 0))) {
      pa_read_3c008((IO8(0x3c028) & 1) << 1);
      if ((IO8(0x3c028) & 3 | 2) == 3) {
        pa_write_6_2();
      }
      else {
        pa_write_6_3();
      }
    }
    else {
      pa_write_3c021_1();
      if ((IO8(0x3c028) & 7) == 7) {
        pa_write_6_2();
      }
      else {
        pa_write_6_3();
      }
    }
    update_low_address_byte_state();
    configure_timer_channels();
    if ((BITS8(0x3c030).b2 == 0)) {
      sVar2 = 5;
    }
    else if (sVar2 != 0) {
      sVar2 = sVar2 + -1;
    }
    if ((IO8(0x3c025) & 0x3f) == 0x3f) {
      update_state_flags_and_dispatch();
    }
    pa_set_3c086_b2();
    poll_keypad_until_release();
    clear_three_status_bits();
    update_byte_flags_from_condition_bits();
    afs_dispatch_mode_transition_3(1,0);
    bVar1 = IO8(0xed);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      BITS8(0x4f).b2 = 0;
      afs_update_status_flags_and_counters(1000);
      bVar1 = IO8(0xed);
    }
    bVar1 = IO8(0xed);
    IO8(0xed) = bVar1 & 0xbf;
    IO16(0x3c024) = IO16(0x3c024) + 1;
    IO16(0x3c026) = IO16(0x3c026) + 1;
    IO8(0x3c028) = IO8(0x3c028) + 1;
  } while (sVar2 != 0);
  IO16(0x4e) = 0;
  check_flag_and_call_sub();
  pa_write_6_3();
  return;
}

/* @k10d clear_flag_and_run_cleanup @ 0x000e6836
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 7 of DAT_0003c330 and conditionally invokes a sequence of cleanup routines.
 * summary:
 *   The function checks if bit 7 of DAT_0003c330 is set. If so, it clears that bit and bit
 *   1 of DAT_0003c07f. It then branches based on bit 2 of DAT_0003c030. In the primary
 *   path, it calls call_subroutine_with_arg_9, set_flag_and_call_helper_000db7a8,
 *   call_d5642_with_100, FUN_000ddea0, run_four_timed_actuation_loops, and FUN_000d611c,
 *   while modifying bits in DAT_0003c05d, DAT_00000008, and DAT_0000000a. It returns 1 if
 *   the primary path was taken, otherwise 0.
 * @end */
uint32_t clear_flag_and_run_cleanup(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if ((BITS8(0x3c330).b7 != 0)) {
    BITS8(0x3c330).b7 = 0;
    BITS8(0x3c07f).b1 = 0;
    if ((BITS8(0x3c030).b2 == 0)) {
      if ((BITS8(0x3c00f).b6 == 0)) {
        call_subroutine_with_arg_9();
      }
      if (((BITS8(0x3c036).b0 == 0)) && (iVar2 = afs_set_flag_and_call_helper(), iVar2 != 0)) {
        cc_call_d5642_with_100();
      }
      if ((IO8(0x3c05d) & 0x40) == 0) {
        IO8(0x3c05d) = IO8(0x3c05d) | 0x40;
        BITS8(0x8).b0 = 0;
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 | 0x10;
        afs_clear_state_block_and_dispatch();
      }
      afs_run_four_timed_actuation_loops();
      IO8(0x3c2ca) = 0;
      cc_toggle_bit_and_dispatch_j();
      uVar3 = 1;
    }
    else {
      IO8(0x3c2ca) = 0;
      cc_toggle_bit_and_dispatch_j();
    }
  }
  return uVar3;
}

/* @k10d return_zero_stub_000e68c6 @ 0x000e68c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the constant value 0 with no side effects.
 * summary:
 *   The function body consists solely of a return statement yielding 0. It performs no
 *   memory accesses, calls no other functions, and modifies no state. It is called by
 *   FUN_000e62be.
 * @end */
uint32_t __attribute__((noipa)) pa_return_zero_2(void)

{
  return 0;
}

/* @k10d FUN_000e68ca @ 0x000e68ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t pa_set_f6_b7(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = evaluate_state_gate_flags();
  if (iVar2 != 0) {
    iVar2 = pa_write_3c4a4();
    if (iVar2 != 1) {
      pa_write_3c01e();
      pa_set_3_b3();
      __EI();
      BITS8(0xf6).b7 = 0;
      call_five_unnamed_functions();
      if (((IO8(0x3c440) != '\x11') || ((BITS8(0x3c4de).b0 != 0))) || ((BITS8(0x3c4df).b3 != 0))) {
        BITS8(0x3c1eb).b1 = 1;
        sm_process_state_flags_and_dispatch();
        afs_dispatch_mode_transition_3(1,0);
      }
      me_write_403();
      call_single_helper();
      bVar1 = IO8(0xf6);
      IO8(0xf6) = bVar1 | 0x80;
      BITS8(0x3c023).b1 = 1;
      IO8(0x3c022) = IO8(0x3c022) & 0x5f;
      BITS8(0x3c410).b2 = 1;
      IO8(0x3c038) = IO8(0x3c038) & 0xdd;
      do {
        pa_write_3c01e();
        __EI();
        pa_set_3c020_b6();
        do {
          pa_set_3c020_b7();
          pa_write_3c01e();
          __EI();
          wait_for_state_flag_clear();
          iVar2 = pa_set_3c020_b5();
        } while (iVar2 != 1);
      } while( true );
    }
    if ((((BITS8(0x3c05d).b5 == 0)) &&
        ((((IO8(0x3c447) != '\x01' && ((IO8(0x3c44a) != '\x01' || (IO8(0x3c455) <= IO8(0x3c041)))))
          && (((BITS8(0x3c4d0).b5 == 0) || (IO8(0x3c455) <= IO8(0x3c041))))) ||
         (bVar1 = IO8(0x1), (bVar1 & 2) != 0)))) &&
       ((IO8(0x3c392) != '\x02' || ((BITS8(0x3c391).b3 != 0))))) {
      IO8(0x3c038) = IO8(0x3c038) | 0x20;
      evaluate_state_transition();
      IO8(0x3c038) = IO8(0x3c038) & 0xdf;
    }
  }
  return 0;
}

/* @k10d evaluate_state_gate_flags @ 0x000e69ca
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a complex boolean condition on DAT_0003cxxx globals and sets bits 0 and 1 of
 *   DAT_0003c038 accordingly.
 * summary:
 *   The function checks multiple bit flags in DAT_0003c000, DAT_0003c410, and other
 *   DAT_0003cxxx globals, along with return values from check_two_flag_conditions_000e6c7e
 *   and check_three_flag_conditions. If the combined condition is true, it returns 1 and
 *   conditionally sets bit 1 (if DAT_0003c000 bit 2 is set) or bit 0 (if DAT_0003c000 bit 1
 *   is clear or DAT_0003c410 bit 2 is clear) in DAT_0003c038. It also clears bit 1 of
 *   DAT_0003c038 if DAT_0003c000 bit 1 and DAT_0003c410 bit 2 are both set. The specific
 *   meaning of these flags is not determinable from the pseudocode alone.
 * @end */
uint32_t __attribute__((noipa)) evaluate_state_gate_flags(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if ((((((BITS8(0x3c000).b2 == 0)) ||
        ((((((IO8(0x3c440) == '\x11' && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c4df).b3 == 0))) &&
           (((BITS8(0x3c000).b1 == 0) || ((BITS8(0x3c410).b2 == 0))))) &&
          (((BITS8(0x3c038).b0 == 0) && ((BITS8(0x3c393).b4 == 0))))) &&
         ((((BITS8(0x3c129).b0 == 0) || ((BITS8(0x3c127).b0 == 0))) || (IO8(0x3c3b5) == '\x01'))))))
       && (((bVar1 = IO8(0x1), (bVar1 & 4) == 0 && ((BITS8(0x3c021).b1 == 0))) &&
           (((BITS8(0x3f3e1).b7 != 0) ||
            ((bVar1 = IO8(0x5), (bVar1 & 4) == 0 && (iVar2 = pa_check_flag_bits_3c395(), iVar2 == 0))))))))
      && (iVar2 = check_three_flag_conditions(), iVar2 == 0)) &&
     ((((BITS8(0x3ce01).b0 == 0) && ((BITS8(0x3ce06).b0 == 0))) ||
      ((IO8(0x3c4a4) == '\x01' && ((BITS8(0x3c000).b2 == 0))))))) {
    uVar3 = 1;
    if ((BITS8(0x3c000).b2 != 0)) {
      BITS8(0x3c4d2).b0 = 0;
      IO8(0x3c038) = IO8(0x3c038) | 2;
    }
    if (((BITS8(0x3c000).b1 == 0)) || ((BITS8(0x3c410).b2 == 0))) {
      IO8(0x3c038) = IO8(0x3c038) | 1;
    }
  }
  if (((BITS8(0x3c000).b1 != 0)) && ((BITS8(0x3c410).b2 != 0))) {
    IO8(0x3c038) = IO8(0x3c038) & 0xfe;
  }
  return uVar3;
}

/* @k10d check_two_flag_conditions_000e6ab2 @ 0x000e6ab2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns 1 if a global equals 1 and at least one of two other global bit flags is clear.
 * summary:
 *   Reads three global variables: DAT_0003c4a4, DAT_0003c038, and DAT_0003c000. It returns
 *   1 when DAT_0003c4a4 is 1 and either bit 0 of DAT_0003c038 is 0 or bit 2 of DAT_0003c000
 *   is 0; otherwise it returns 0. No memory writes or function calls are performed.
 * @end */
uint32_t __attribute__((noipa)) pa_write_3c4a4(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((IO8(0x3c4a4) == '\x01') && (((BITS8(0x3c038).b0 == 0) || ((BITS8(0x3c000).b2 == 0))))) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_status_flag_condition @ 0x000e6ad2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 1 if any of three global status bits are set or a helper function returns 1,
 *   else 0.
 * summary:
 *   The function checks bit 2 of DAT_0003c000, bit 2 of DAT_00000001, and bit 1 of
 *   DAT_0003c021. If any are set, it returns 1. Otherwise, it calls
 *   check_and_clear_state_flags_000e6ca2 and returns 1 if that function returns 1, else 0.
 *   The specific meaning of the global variables and the helper function is not
 *   determinable from the provided context.
 * @end */
uint32_t check_status_flag_condition(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if (((((BITS8(0x3c000).b2 != 0)) || (bVar1 = IO8(0x1), (bVar1 & 4) != 0)) ||
      ((BITS8(0x3c021).b1 != 0))) || (iVar2 = pa_check_and_clear_state_flags(), iVar2 == 1)) {
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d FUN_000e6b00 @ 0x000e6b00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void pa_set_3c000_b1(void)

{
  byte bVar1;
  int iVar2;
  
  if (((IO8(0x3c440) == '\x11') && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c4df).b3 == 0))) {
    cc_wait_for_mode_flag_and_toggle(200);
    clear_and_reset_flag_bytes();
    IO8(0xdb) = 0x1f;
    IO16(0xd8) = 0;
    IO16(0xea) = 0x7a12;
    IO16(0xec) = 1;
    IO8(0xdb) = 0xb;
    while( true ) {
      update_low_address_byte_state();
      configure_timer_channels();
      if (((BITS8(0x3c000).b2 != 0)) && ((BITS8(0x3c038).b1 != 0))) {
        BITS8(0x3c000).b1 = 0;
      }
      update_two_counter_deltas();
      cc_update_camera_state_flags();
      afs_dispatch_state_transition_3();
      pa_set_3c022_b2();
      lens_call_four_helpers_seq1();
      afs_dispatch_status_and_write_nibbles();
      process_camera_state_flags_000c4a56();
      afs_dispatch_mode_transition_sequence();
      if ((BITS8(0x3f504).b2 != 0)) {
        poll_keypad_until_release();
      }
      sm_process_state_flags_and_dispatch();
      afs_dispatch_mode_transition_3(1,0);
      update_value_if_flags_set();
      if (((IO8(0x3c440) == '\x11') && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c4df).b3 == 0))) {
        process_pending_state_flags();
      }
      else {
        clear_three_status_bits();
      }
      iVar2 = check_status_flag_condition();
      if (iVar2 != 0) break;
      bVar1 = IO8(0xed);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0xed);
      }
      bVar1 = IO8(0xed);
      IO8(0xed) = bVar1 & 0xbf;
      increment_state_counters();
    }
    pa_set_3_b3();
  }
  else {
    clear_three_status_bits();
    do {
      update_low_address_byte_state();
      configure_timer_channels();
      iVar2 = check_status_flag_condition();
    } while (iVar2 == 0);
    process_pending_state_flags();
  }
  return;
}

/* @k10d call_five_unnamed_functions @ 0x000e6c4a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes a sequence of five functions, conditionally calling a sixth based on a return
 *   value.
 * summary:
 *   The function executes clear_flag_4_and_call_helper, lens_handler_0e0842, and
 *   check_two_flags_and_return_shifted_value unconditionally. It then calls
 *   clear_bit7_and_call_helper and, if the result is non-zero, calls call_d5642_with_100.
 *   No memory writes or register manipulations are visible in the pseudocode itself.
 * @end */
void __attribute__((noipa)) call_five_unnamed_functions(void)

{
  int iVar1;
  
  clear_flag_4_and_call_helper();
  lens_check_set_flag_bits_pair();
  check_two_flags_and_return_shifted_value();
  iVar1 = afs_clear_bit7_and_call_helper();
  if (iVar1 != 0) {
    cc_call_d5642_with_100();
  }
  return;
}

/* @k10d call_single_helper @ 0x000e6c72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes lens_handler_0e07d8 and returns.
 * summary:
 *   This function is a one-line wrapper that calls lens_handler_0e07d8 with no arguments and
 *   returns immediately. It is called from two other functions (0x000e656c and 0x000e68ca).
 *   No side effects or state changes are visible beyond the callee's behavior.
 * @end */
void __attribute__((noipa)) call_single_helper(void)

{
  lens_clear_flag_and_call_handler();
  return;
}

/* @k10d check_two_flag_conditions_000e6c7e @ 0x000e6c7e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns 1 if specific bits in two unknown flag words are set, otherwise 0.
 * summary:
 *   The function checks bit 1 or bit 2 of DAT_0003c395, and also checks if bit 3 of
 *   DAT_0003c4d3 is clear while bit 2 of DAT_0003c393 is set. It returns 1 if either
 *   condition is true, otherwise 0. No callees are present, and the roles of the DAT
 *   globals are not determinable from the pseudocode alone.
 * @end */
uint32_t pa_check_flag_bits_3c395(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (((BITS8(0x3c395).b1 != 0)) || ((BITS8(0x3c395).b2 != 0))) {
    uVar1 = 1;
  }
  if (((BITS8(0x3c4d3).b3 == 0)) && ((BITS8(0x3c393).b2 != 0))) {
    uVar1 = 1;
  }
  return uVar1;
}
