/* lens_ops_6.c - Companion Lens Operations Part 6 (0xe214e..0xe267a)
 * Consolidated from 24 single-function .c files.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d increment_counter_and_flag @ 0x000e214e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Increments a global counter, sets a bit in a status byte, and conditionally updates a
 *   flag based on a callee's return value.
 * summary:
 *   The function sets bit 3 of bRam00000000 and clears bit 1 of DAT_00000003. It calls
 *   poll_flag_and_set_state(5); if the result is 0, it sets bit 4 of DAT_00000003, calls
 *   wait_and_write_byte_000e0fec(0xff) to store a value in param_1, and calls
 *   poll_flag_and_set_status(5). Finally, it increments DAT_0003c122 by 0x40 if non-zero
 *   and returns it.
 * @end */
signed char __attribute__((noipa)) increment_counter_and_flag(uint8_t *param_1)

{
  byte bVar1;
  int iVar2;
  undefined1 uVar3;
  
  BITS8(0x0).b3 = 1;
  BITS8(0x3).b4 = 0;
  iVar2 = poll_flag_and_set_state(5);
  if (iVar2 == 0) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 0x10;
    uVar3 = wait_and_write_byte_000e0fec(0xff);
    *param_1 = uVar3;
    poll_flag_and_set_status(5);
  }
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + '@';
  }
  return IO8(0x3c122);
}

/* @k10d FUN_000e2196 @ 0x000e2196
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
signed char __attribute__((noipa)) lens_set_0_b3_2(uint32_t param_1)

{
  byte bVar1;
  int iVar2;
  
  BITS8(0x0).b3 = 0;
  BITS8(0x3).b4 = 0;
  iVar2 = poll_flag_and_set_state(5);
  if (iVar2 == 0) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 0x10;
    wait_and_write_byte_000e0fec(param_1);
    poll_flag_and_set_status(5);
  }
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + 'P';
  }
  return IO8(0x3c122);
}

/* @k10d check_and_dispatch_state_flags @ 0x000e21dc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates multiple global flag bits and conditionally calls helper functions to update
 *   state.
 * summary:
 *   The function checks a combination of bits in DAT_0003c127, DAT_0003c128, DAT_0003c02f,
 *   and DAT_0000000b. Depending on these conditions, it calls clear_bit7_and_call_helper,
 *   call_subroutine_with_arg_9, update_state_flags_and_dispatch,
 *   wait_for_flag_with_timeout_000e22da, or clear_bit2_and_bit7_flags, and modifies bits in
 *   DAT_0003c1ec and DAT_0003c123. It returns bit 2 of DAT_0000000b.
 * @end */
uint __attribute__((noipa)) check_and_dispatch_state_flags(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c127).b5 != 0)) && ((BITS8(0x3c128).b7 != 0))) {
    if ((BITS8(0x3c02f).b0 == 0)) {
      bVar1 = IO8(0xb);
      if ((bVar1 & 4) == 0) {
        afs_clear_bit7_and_call_helper();
        if ((BITS8(0x3c00f).b6 == 0)) {
          call_subroutine_with_arg_9();
          IO8(0x3c1ec) = IO8(0x3c1ec) | 2;
          update_state_flags_and_dispatch();
          IO8(0x3c1ec) = IO8(0x3c1ec) & 0xfd;
        }
        if ((BITS8(0x3c02f).b0 == 0)) {
          BITS8(0x3c123).b7 = 1;
          lens_set_8_b1();
        }
      }
    }
    else {
      clear_bit2_and_bit7_flags();
    }
  }
  bVar1 = IO8(0xb);
  return (bVar1 & 7) >> 2;
}

/* @k10d dispatch_on_state_flags_000e223e @ 0x000e223e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks multiple global flag bits and conditionally calls a sequence of subroutines
 *   based on their values.
 * summary:
 *   The function evaluates a nested set of conditions on global variables DAT_0003c126,
 *   DAT_0003c143, DAT_0003c02f, DAT_00000008, and DAT_0003c00f. Depending on these flags,
 *   it calls clear_bit7_and_call_helper, call_subroutine_with_arg_9,
 *   update_state_flags_and_dispatch, wait_for_flag_clear, or clear_flag_bit1_in_global. It
 *   also modifies the bit 1 of DAT_0003c1ec. The function returns bit 1 of DAT_00000008.
 * @end */
uint __attribute__((noipa)) lens_check_flags_and_dispatch(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    if ((BITS8(0x3c02f).b0 == 0)) {
      bVar1 = IO8(0x8);
      if ((bVar1 & 2) == 0) {
        afs_clear_bit7_and_call_helper();
        if ((BITS8(0x3c00f).b6 == 0)) {
          call_subroutine_with_arg_9();
          IO8(0x3c1ec) = IO8(0x3c1ec) | 2;
          update_state_flags_and_dispatch();
          IO8(0x3c1ec) = IO8(0x3c1ec) & 0xfd;
        }
        if ((BITS8(0x3c02f).b0 == 0)) {
          wait_for_flag_clear();
        }
      }
    }
    else {
      clear_flag_bit1_in_global();
    }
  }
  bVar1 = IO8(0x8);
  return (bVar1 & 3) >> 1;
}

/* @k10d check_two_flags_and_return_shifted_value @ 0x000e229a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Tests two specific bits in global flags and conditionally calls a helper, then returns
 *   a 2-bit value from another global.
 * summary:
 *   The function checks if bit 5 of DAT_0003c127 and bit 7 of DAT_0003c128 are both set. If
 *   so, it calls clear_bit2_and_bit7_flags. It then returns bits 2 and 3 of the global
 *   variable _DAT_0000000b. The role of the global variables and the callee is not
 *   determinable from the provided context.
 * @end */
uint __attribute__((noipa)) check_two_flags_and_return_shifted_value(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c127).b5 != 0)) && ((BITS8(0x3c128).b7 != 0))) {
    clear_bit2_and_bit7_flags();
  }
  bVar1 = IO8(0xb);
  return (bVar1 & 7) >> 2;
}

/* @k10d wait_for_flag_with_timeout_000e22da @ 0x000e22da
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls an unknown status function until it returns non-zero or a counter expires,
 *   setting a one-shot flag.
 * summary:
 *   Checks bit 2 of DAT_0000000b; if clear, clears bit 3 of DAT_00000008 and sets bit 2 of
 *   DAT_0000000b. It then calls test_bit2_of_dat_00000008 in a loop up to 0x15a0 times
 *   until it returns non-zero. If the loop times out (counter reaches 0), it calls
 *   clear_bit2_and_bit7_flags. Returns the value of bit 2 of DAT_0000000b.
 * @end */
uint __attribute__((noipa)) lens_set_8_b1(void)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  
  bVar1 = IO8(0xb);
  if ((bVar1 & 4) == 0) {
    BITS8(0x8).b1 = 0;
    bVar1 = IO8(0xb);
    IO8(0xb) = bVar1 | 4;
    sVar3 = -0x15a0;
    iVar2 = lens_read_8();
    if (iVar2 == 0) {
      do {
        sVar3 = sVar3 + -1;
        iVar2 = lens_read_8();
        if (iVar2 != 0) break;
      } while (sVar3 != 0);
    }
    if (sVar3 == 0) {
      clear_bit2_and_bit7_flags();
    }
  }
  bVar1 = IO8(0xb);
  return (bVar1 & 7) >> 2;
}

/* @k10d wait_for_flag_clear @ 0x000e2318
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls an unknown status function until it returns non-zero or a timeout occurs, setting
 *   a one-time initialization flag.
 * summary:
 *   The function checks bit 1 of DAT_00000008 to ensure it runs only once. It clears bit 2
 *   of DAT_0000000b and sets bit 1 of DAT_00000008. It then calls test_bit2_of_dat_00000008
 *   in a loop up to 0x15a0 times, breaking if the return value is non-zero. If the loop
 *   completes without a non-zero return, it calls clear_flag_bit1_in_global. The function
 *   returns the value of bit 1 of DAT_00000008.
 * @end */
uint __attribute__((noipa)) wait_for_flag_clear(void)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  
  bVar1 = IO8(0x8);
  if ((bVar1 & 2) == 0) {
    BITS8(0xb).b2 = 0;
    bVar1 = IO8(0x8);
    IO8(0x8) = bVar1 | 2;
    sVar3 = -0x15a0;
    iVar2 = lens_read_8();
    if (iVar2 == 0) {
      do {
        sVar3 = sVar3 + -1;
        iVar2 = lens_read_8();
        if (iVar2 != 0) break;
      } while (sVar3 != 0);
    }
    if (sVar3 == 0) {
      clear_flag_bit1_in_global();
    }
  }
  bVar1 = IO8(0x8);
  return (bVar1 & 3) >> 1;
}

/* @k10d clear_bit2_and_bit7_flags @ 0x000e2356
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 2 of DAT_0000000b and bit 7 of DAT_0003c123 if bit 2 of DAT_0000000b is set.
 * summary:
 *   Checks bit 2 (value 4) of the global DAT_0000000b. If set, it clears that bit in
 *   DAT_0000000b (mask 0xfb) and clears bit 7 in DAT_0003c123 (mask 0x7f). Returns 0. No
 *   callees are invoked. The specific meaning of these flags is not determinable from the
 *   pseudocode alone.
 * @end */
uint32_t __attribute__((noipa)) clear_bit2_and_bit7_flags(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xb);
  if ((bVar1 & 4) != 0) {
    bVar1 = IO8(0xb);
    IO8(0xb) = bVar1 & 0xfb;
    BITS8(0x3c123).b7 = 0;
  }
  return 0;
}

/* @k10d clear_flag_bit1_in_global @ 0x000e236a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 1 of the global variable at DAT_00000008 if it is set.
 * summary:
 *   The function checks if bit 1 (value 2) is set in the global variable DAT_00000008. If
 *   the bit is set, it clears it by ANDing the variable with 0xfd. It returns 0. No other
 *   side effects or callees are present.
 * @end */
uint32_t __attribute__((noipa)) clear_flag_bit1_in_global(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x8);
  if ((bVar1 & 2) != 0) {
    bVar1 = IO8(0x8);
    IO8(0x8) = bVar1 & 0xfd;
  }
  return 0;
}

/* @k10d test_bit2_of_dat_00000008 @ 0x000e2378
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns true if bit 2 of the global DAT_00000008 is clear.
 * summary:
 *   The function performs a single bitwise test on the global variable DAT_00000008,
 *   checking if bit 2 (value 4) is zero. It returns a boolean result based on this
 *   condition. No other operations or side effects are present.
 * @end */
bool __attribute__((noipa)) lens_read_8(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x8);
  return (bVar1 & 4) == 0;
}

/* @k10d FUN_000e238a @ 0x000e238a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noipa)) lens_read_3c219(void)

{
  configure_timer_channels();
  check_key_enabled_and_dispatch(0xd2);
  (*(code *)TBL_000fc580[IO8(0x3c219) & 0xf])();
  return;
}

/* @k10d FUN_000e23b0 @ 0x000e23b0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noipa)) lens_read_3c21e_1(void)
{
  poll_status_bit_sequence();
  dispatch_event_if_enabled_000e1470(IO16(0x3c21e));
  check_key_enabled_and_dispatch(IO16(0x3c21e));
  return;
}

/* @k10d FUN_000e23d0 @ 0x000e23d0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noipa)) lens_write_3c21e_1(void)
{
  ushort uVar1;
  volatile byte *pbVar2;
  ushort uVar3;
  
  poll_status_bit_sequence();
  uVar1 = IO16(0x3c21e);
  poll_status_bit_sequence();
  uVar3 = IO16(0x3c21e);
  if ((uVar1 == 0x31) || (uVar1 == 0x33)) {
    pbVar2 = (volatile void *)&DAT_0003c100;
  }
  else if (uVar1 == 0x32) {
    pbVar2 = (volatile void *)&DAT_0003c108;
  }
  else {
    pbVar2 = (volatile void *)&DAT_0003c13c;
  }
  lens_read_bytes_if_enabled(uVar1,pbVar2,IO16(0x3c21e));
  check_and_wait_for_byte(uVar1,(int)pbVar2,uVar3);
  for (; uVar3 != 0; uVar3 = uVar3 - 1) {
    IO16(0x3c21e) = (ushort)*pbVar2;
    pbVar2 = pbVar2 + 1;
    me_read_3c218();
  }
  return;
}

/* @k10d FUN_000e243c @ 0x000e243c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noipa)) lens_read_3c21e_2(void)
{
  short sVar1;
  short sVar2;
  short sVar3;
  volatile undefined1 *puVar4;
  
  poll_status_bit_sequence();
  sVar1 = IO16(0x3c21e);
  poll_status_bit_sequence();
  sVar2 = IO16(0x3c21e);
  puVar4 = (volatile void *)&DAT_0003c13c;
  for (sVar3 = IO16(0x3c21e); sVar3 != 0; sVar3 = sVar3 + -1) {
    poll_status_bit_sequence();
    *puVar4 = (signed char)IO16(0x3c21e);
    puVar4 = puVar4 + 1;
  }
  dispatch_event_if_enabled_000e155a(sVar1,(uint32_t)&DAT_0003c13c,sVar2);
  transmit_bytes_if_enabled(sVar1,(volatile void *)&DAT_0003c13c,sVar2);
  return;
}

/* @k10d FUN_000e249c @ 0x000e249c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noipa)) lens_write_3c13c_1(void)
{
  undefined2 uVar1;
  
  poll_status_bit_sequence();
  uVar1 = IO16(0x3c21e);
  poll_status_bit_sequence();
  IO16(0x3c13c) = CONCAT11(IO8(0x3c13c),(signed char)IO16(0x3c21e));
  poll_status_bit_sequence();
  IO16(0x3c13c) = CONCAT11((signed char)IO16(0x3c21e),IO8(0x3c13d));
  dispatch_event_if_enabled_000e15b0(uVar1,IO16(0x3c13c),(uint32_t)&DAT_0003c13e);
  send_two_byte_and_word_sequence(uVar1,IO16(0x3c13c),(int)&DAT_0003c13e);
  IO16(0x3c21e) = (ushort)IO8(0x3c13f);
  me_read_3c218();
  IO16(0x3c21e) = (ushort)IO8(0x3c13e);
  me_read_3c218();
  return;
}

/* @k10d FUN_000e2508 @ 0x000e2508
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noipa)) lens_write_3c13c_2(void)
{
  undefined2 uVar1;
  
  poll_status_bit_sequence();
  uVar1 = IO16(0x3c21e);
  poll_status_bit_sequence();
  IO16(0x3c13c) = CONCAT11(IO8(0x3c13c),(signed char)IO16(0x3c21e));
  poll_status_bit_sequence();
  IO16(0x3c13c) = CONCAT11((signed char)IO16(0x3c21e),IO8(0x3c13d));
  poll_status_bit_sequence();
  IO8(0x3c13f) = (undefined1)IO16(0x3c21e);
  poll_status_bit_sequence();
  IO8(0x3c13e) = (undefined1)IO16(0x3c21e);
  dispatch_event_if_enabled_000e160e(uVar1,IO16(0x3c13c),(uint32_t)&DAT_0003c13e);
  send_two_bytes_if_flag_set(uVar1,IO16(0x3c13c),(volatile void *)&DAT_0003c13e);
  return;
}

/* @k10d FUN_000e2574 @ 0x000e2574
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noipa)) lens_read_3c21e_3(void)
{
  poll_status_bit_sequence();
  lens_dispatch_status_or_read_bytes((int)IO16(0x3c21e));
  return;
}

/* @k10d FUN_000e258e @ 0x000e258e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noipa)) lens_write_3c21e_2(void)
{
  poll_status_bit_sequence();
  if (IO16(0x3c21e) == 0) {
    clear_bit2_and_bit7_flags();
  }
  else {
    lens_set_8_b1();
  }
  return;
}

/* @k10d call_four_initialization_routines_000e25aa @ 0x000e25aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sequentially invokes four adjacent helper functions with no arguments or data
 *   manipulation.
 * summary:
 *   The function acts as a simple wrapper that calls empty_stub_000e25c8,
 *   enter_infinite_loop_000e25ca, enter_infinite_loop_000e2622, and
 *   sample_eight_channel_min_max_000e267a in order. It does not perform any local
 *   computation, memory access, or state modification itself. The specific roles of the
 *   callees are unknown, so the overall purpose is limited to this sequential invocation.
 * @end */
void __attribute__((noipa)) lens_call_four_helpers_seq1(void)

{
  lens_empty_stub_3();
  lens_set_79_b7_1();
  lens_set_79_b7_2();
  lens_set_6_b6_1();
  return;
}

/* @k10d call_four_initialization_routines_000e25b8 @ 0x000e25b8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Invokes four consecutive helper functions with no arguments, passing 1 to the final
 *   call.
 * summary:
 *   The function acts as a simple wrapper that calls empty_stub_000e25c8,
 *   enter_infinite_loop_000e25ca, enter_infinite_loop_000e2622, and
 *   lens_set_6_b6_2(1) in sequence. It performs no local logic,
 *   memory access, or state modification itself. The specific roles of the callees are
 *   unknown, so the overall purpose is limited to this sequential invocation.
 * @end */
void __attribute__((noipa)) lens_call_four_helpers_seq2(void)

{
  lens_empty_stub_3();
  lens_set_79_b7_1();
  lens_set_79_b7_2();
  lens_set_6_b6_2(1);
  return;
}

/* @k10d empty_stub_000e25c8 @ 0x000e25c8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It performs no memory
 *   accesses, calls no other functions, and modifies no state. It is likely a placeholder
 *   or a no-op hook.
 * @end */
void __attribute__((noipa)) lens_empty_stub_3(void)

{
  return;
}

/* @k10d enter_infinite_loop_000e25ca @ 0x000e25ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls two setup functions then spins in an infinite loop.
 * summary:
 *   Invokes write_masked_field_and_call_two_routines with arguments 0xf and 6, then
 *   busy_wait_on_mode_flag with argument 0x50, and finally executes a do-while(true) loop
 *   that never exits. The function never returns, effectively halting or parking the
 *   calling task. No other side effects are visible in the pseudocode.
 * @end */
void __attribute__((noipa)) lens_set_79_b7_1(void)
{
  write_masked_field_and_call_two_routines(0xf, 6);
  cc_busy_wait_on_mode_flag(0x50);
  IO8(0x79) = 0;
  IO8(0x78) = 0x20;
  BITS8(0x79).b7 = 1;
  BITS8(0x79).b1 = 1;
  while (!BITS8(0x79).b6) {
  }
  IO8(0x79) = 0;
  cc_call_d5678_with_0x14();
  IO16(0x3c056) = (unsigned short)set_two_byte_nibble_fields(2);
  write_masked_field_and_call_two_routines(0xf, 0);
}

/* @k10d enter_infinite_loop_000e2622 @ 0x000e2622
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls two setup functions then spins in an infinite loop.
 * summary:
 *   Invokes write_masked_field_and_call_two_routines with arguments 0xf and 3, then
 *   busy_wait_on_mode_flag with argument 0x50, and finally enters a do-while(true) loop
 *   that never exits. The function never returns, suggesting it is a terminal state or
 *   watchdog handler. No further context is available from the unnamed callees.
 * @end */
void __attribute__((noipa)) lens_set_79_b7_2(void)
{
  write_masked_field_and_call_two_routines(0xf, 3);
  cc_busy_wait_on_mode_flag(0x50);
  IO8(0x79) = 0;
  IO8(0x78) = 0x20;
  BITS8(0x79).b7 = 1;
  BITS8(0x79).b1 = 1;
  while (!BITS8(0x79).b6) {
  }
  IO8(0x79) = 0;
  cc_call_d5678_with_0x14();
  IO16(0x3c07a) = (unsigned short)set_two_byte_nibble_fields(2);
  write_masked_field_and_call_two_routines(0xf, 0);
}

/* @k10d sample_eight_channel_min_max_000e267a @ 0x000e267a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads eight channels repeatedly to compute per-channel min/max and average values.
 * summary:
 *   The function initializes state flags and then performs a loop of 0x30 or 0x60
 *   iterations, each reading 8 channels via wait_for_bit6_and_return_word. It tracks the
 *   minimum and maximum values for each of the 8 channels in arrays at 0x3c700-0x3c730.
 *   After sampling, it calculates the average of min/max for each channel and stores them
 *   at 0x3c500. It also performs a secondary pass to find the global minimum across a
 *   subset of channels if a specific flag is set.
 * @end */
void __attribute__((noipa)) lens_set_6_b6_1(void)

{
  ushort uVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  ushort uVar6;
  uint uVar7;
  uint uVar8;
  undefined2 uVar9;
  short sVar10;
  
  bVar2 = IO8(0x4);
  IO8(0x4) = bVar2 & 0x8f;
  IO16(0x7a) = 0x8223;
  IO16(0x86) = 0x8223;
  IO8(0x79) = 0;
  IO8(0x78) = 0x30;
  IO8(0x85) = 0;
  IO8(0x84) = 0;
  if (((BITS8(0x3c022).b1 == 0)) && ((BITS8(0x3c02b).b3 == 0))) {
    IO8(0x3c5a3) = 0;
    IO8(0x3c5a4) = 0;
  }
  else {
    IO8(0x3c5a3) = 0;
    IO8(0x3c5a4) = 0;
    sVar10 = 0x14;
    do {
      sVar10 = sVar10 + -1;
      uVar7 = 8;
      do {
        uVar7 = uVar7 - 1 & 0xffff;
        cc_wait_if_flag_is_two();
        cc_wait_if_flag_is_two();
        uVar4 = wait_for_bit6_and_return_word();
        bVar2 = IO8(0x4);
        IO8(0x4) = bVar2 & 0x8f | (*(byte *)(uVar7 + 0xfc5c0) & 7) << 4;
        if ((uint)IO8(0x3f500) < (uVar4 & 0xffff) >> 2) {
          IO8(0x3c5a3) = (byte)(1 << (*(byte *)(uVar7 + 0xfc5c8) & 0xf)) | IO8(0x3c5a3);
        }
        if (IO8(0x3c5a3) == 0xff) {
          sVar10 = 0;
          break;
        }
      } while (uVar7 != 0);
    } while (sVar10 != 0);
    bVar2 = IO8(0x4);
    IO8(0x4) = bVar2 & 0x8f;
    IO8(0x3c5a3) = IO8(0x3c5a3) ^ 0xff;
    IO8(0x3c5a4) = IO8(0x3c5a4) ^ 0xff;
    if ((BITS8(0x3c5a3).b0 == 0)) {
      cc_busy_wait_on_mode_flag(0x19);
    }
    else if (IO8(0x3f501) != '\0') {
      BITS8(0x6).b6 = 0;
      cc_wait_for_mode_flag_and_toggle(1);
      sm_adjust_and_call_subroutine_wrapper();
      cc_busy_wait_on_mode_flag(500);
      bVar2 = IO8(0x6);
      IO8(0x6) = bVar2 | 0x40;
      uVar6 = 0;
      do {
        sm_adjust_and_call_subroutine_wrapper();
        cc_wait_for_mode_flag_and_toggle(1);
        uVar6 = uVar6 + 1;
      } while (uVar6 < 0x5d);
      sm_adjust_and_call_subroutine_wrapper();
    }
  }
  uVar7 = 8;
  do {
    uVar7 = uVar7 - 1 & 0xffff;
    iVar3 = uVar7 * 2;
    *(undefined2 *)(iVar3 + 0x3c700) = 0x3ff;
    *(undefined2 *)(iVar3 + 0x3c720) = 0;
    *(undefined2 *)(iVar3 + 0x3c710) = 0x3ff;
    *(undefined2 *)(iVar3 + 0x3c730) = 0;
  } while (uVar7 != 0);
  if ((BITS8(0x3c022).b1 == 0)) {
    uVar7 = 0x30;
  }
  else {
    uVar7 = 0x60;
  }
  uVar4 = uVar7;
  do {
    uVar8 = 8;
    do {
      uVar8 = uVar8 - 1 & 0xffff;
      cc_wait_if_flag_is_two();
      cc_wait_if_flag_is_two();
      uVar5 = wait_for_bit6_and_return_word();
      bVar2 = IO8(0x4);
      IO8(0x4) = bVar2 & 0x8f | (*(byte *)(uVar8 + 0xfc5c0) & 7) << 4;
      uVar6 = (ushort)(uVar5 >> 0x10);
      iVar3 = uVar8 * 2;
      uVar9 = (undefined2)uVar5;
      if (((uVar5 & 0xffff) < (uint)*(ushort *)(iVar3 + 0x3c700)) &&
         (*(undefined2 *)(iVar3 + 0x3c700) = uVar9, uVar8 == 7)) {
        if ((BITS8(0x3c022).b1 != 0)) {
          IO16(0x3c052) = (short)uVar7 - (short)uVar4;
        }
        compute_offset_from_flag();
      }
      if ((uint)*(ushort *)(iVar3 + 0x3c720) < (uVar5 & 0xffff)) {
        *(undefined2 *)(iVar3 + 0x3c720) = uVar9;
      }
      if (uVar6 < *(ushort *)(iVar3 + 0x3c710)) {
        *(ushort *)(iVar3 + 0x3c710) = uVar6;
      }
      if (*(ushort *)(iVar3 + 0x3c730) < uVar6) {
        *(ushort *)(iVar3 + 0x3c730) = uVar6;
      }
      if (((BITS8(0x3c022).b1 != 0)) && (uVar8 == 7)) {
        *(undefined2 *)((uVar7 - uVar4) * 2 + 0x3c740) = uVar9;
      }
    } while (uVar8 != 0);
    uVar4 = uVar4 - 1 & 0xffff;
  } while (uVar4 != 0);
  uVar4 = 8;
  do {
    uVar4 = uVar4 - 1 & 0xffff;
    bVar2 = *(byte *)(uVar4 + 0xfc5c8);
    iVar3 = uVar4 * 2;
    *(short *)((uint)bVar2 * 4 + 0x3c500) =
         (short)((uint)*(ushort *)(iVar3 + 0x3c700) + (uint)*(ushort *)(iVar3 + 0x3c720) >> 1);
    *(short *)(((uint)bVar2 * 2 + 1) * 2 + 0x3c500) =
         (short)((uint)*(ushort *)(iVar3 + 0x3c730) + (uint)*(ushort *)(iVar3 + 0x3c710) >> 1);
  } while (uVar4 != 0);
  if ((BITS8(0x3c022).b1 != 0)) {
    uVar6 = 0x3ff;
    if ((uint)IO16(0x3c052) < (uint)((int)uVar7 >> 1)) {
      uVar7 = (uint)(ushort)(IO16(0x3c052) + 0x14);
      if (uVar7 < (uint)(IO16(0x3c052) + 0x30)) {
        do {
          uVar1 = *(ushort *)(uVar7 * 2 + 0x3c740);
          if (uVar1 < uVar6) {
            IO8(0x3c051) = (signed char)uVar7 - (signed char)IO16(0x3c052);
            uVar6 = uVar1;
          }
          uVar7 = uVar7 + 1 & 0xffff;
        } while (uVar7 < (uint)(IO16(0x3c052) + 0x30));
      }
    }
    else {
      uVar7 = IO16(0x3c052) - 0x14 & 0xffff;
      if ((uint)(IO16(0x3c052) - 0x30) < uVar7) {
        do {
          uVar1 = *(ushort *)(uVar7 * 2 + 0x3c740);
          if (uVar1 < uVar6) {
            IO8(0x3c051) = (signed char)IO16(0x3c052) - (signed char)uVar7;
            uVar6 = uVar1;
          }
          uVar7 = uVar7 - 1 & 0xffff;
        } while ((uint)(IO16(0x3c052) - 0x30) < uVar7);
      }
    }
    BITS8(0x3c023).b3 = 0;
    if (IO8(0x3c051) < IO8(0x3f51e)) {
      BITS8(0x3c023).b3 = 1;
    }
  }
  bVar2 = IO8(0x4);
  IO8(0x4) = bVar2 & 0x8f;
  IO16(0x78) = 0;
  IO16(0x84) = 0;
  BITS8(0x3c02b).b3 = 0;
  if (IO8(0x3f501) != '\0') {
    sm_adjust_and_call_subroutine_wrapper();
    BITS8(0x6).b6 = 0;
    cc_wait_for_mode_flag_and_toggle(1);
    sm_adjust_and_call_subroutine_wrapper();
    cc_busy_wait_on_mode_flag(500);
    bVar2 = IO8(0x6);
    IO8(0x6) = bVar2 | 0x40;
  }
  return;
}
