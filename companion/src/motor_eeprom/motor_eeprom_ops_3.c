/* motor_eeprom_ops_3.c - Companion Motor/EEPROM Operations Part 3 (0xea250..0xeb706)
 * Consolidated from 25 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'motor'/'eeprom' only in module prefix, functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d clear_interrupt_flags_and_update_counters @ 0x000ea250
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears specific bits in global status registers and increments several counter
 *   variables.
 * summary:
 *   The function calls FUN_000d5820, then performs bitwise operations on multiple global
 *   variables (DAT_0003c023, bRam00000000, DAT_0000000a, etc.) to clear or set specific
 *   flags. It also moves the value from DAT_00000420 to DAT_0003c274 and resets
 *   DAT_00000420 to zero. The role of the specific flags and counters is not determinable
 *   from the provided context.
 * @end */
void clear_interrupt_flags_and_update_counters(void)
{
  FUN_000d5820();
  BITS8(0x3c023).b6 = 0;
  IO32(0x3c014) = companion_read_ps();
  __DI();
  IO8(0x3c274) = IO8(0x420);
  IO8(0x420) = 0;
  BITS8(0x0).b2 = 0;
  BITS8(0x0).b1 = 0;
  BITS8(0x0).b0 = 1;
  BITS8(0xa).b0 = 1;
  BITS8(0x40a).b0 = 1;
  BITS8(0x400).b0 = 0;
  BITS8(0x2).b2 = 1;
}

/* @k10d clear_bit_and_set_flags @ 0x000ea2a6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 2 of DAT_00000002, sets bit 0 of DAT_00000400, clears bit 1 of DAT_0000040a,
 *   and copies DAT_0003c274 to DAT_00000420.
 * summary:
 *   The function performs four simple memory operations: it clears bit 2 of the global at
 *   DAT_00000002, sets bit 0 of DAT_00000400, clears bit 1 of DAT_0000040a, and assigns the
 *   value of DAT_0003c274 to DAT_00000420. No callees are invoked. The roles of these
 *   specific global variables are not determinable from the pseudocode alone.
 * @end */
void clear_bit_and_set_flags(void)

{
  DAT_00000002 = DAT_00000002 & 0xfb;
  DAT_00000420 = DAT_0003c274;
  DAT_00000400 = DAT_00000400 | 1;
  DAT_0000040a = DAT_0000040a & 0xfe;
  companion_write_ps(IO32(0x3c014));   /* stock: restores the PS clear_interrupt_flags_and_update_counters saved */
  return;
}

/* @k10d count_short_sentinel_values @ 0x000ea2d2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Counts occurrences of -1 or -0x5aa6 in a short array and sets a flag if the count
 *   exceeds 1015.
 * summary:
 *   Iterates param_3 times over the short array at param_2, incrementing a global counter
 *   for each element equal to -1 or -0x5aa6. If the final count is greater than 0x3f7
 *   (1015), it writes 0x10 to DAT_0003f3e8. The function has no callees and only modifies
 *   two global variables.
 * @end */
void count_short_sentinel_values(uint32_t param_1,short *param_2,uint param_3)

{
  IO16(0x3c1e8) = 0;
  for (; param_3 != 0; param_3 = param_3 - 1 & 0xffff) {
    if ((*param_2 == -1) || (*param_2 == -0x5aa6)) {
      IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
    }
    param_2 = param_2 + 1;
  }
  if (0x3f7 < IO16(0x3c1e8)) {
    IO8(0x3f3e8) = 0x10;
  }
  return;
}

/* @k10d me_write_403 @ 0x000ea316
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_write_403(void)

{
  undefined1 uVar1;
  
  uVar1 = IO8(0x403);
  configure_timer_channels();
  if ((BITS8(0x3c003).b7 != 0)) {
    IO8(0x403) = uVar1;
    IO8(0x3c1eb) = IO8(0x3c1eb) | 4;
    wait_for_status_flag();
    IO8(0x3c1eb) = IO8(0x3c1eb) & 0xfb;
  }
  IO8(0x3c1eb) = IO8(0x3c1eb) | 0x20;
  check_two_flag_conditions_000f04d2();
  me_set_3c1eb_b4();
  FUN_000e6b00();
  IO8(0x3c1eb) = IO8(0x3c1eb) & 0xdd;
  run_timed_wait_loop();
  return;
}

/* @k10d me_set_2_b0 @ 0x000ea36c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_2_b0(void)

{
  byte bVar1;
  
  IO16(0x3c202) = 0;
  FUN_000ed7b6();
  BITS8(0x2).b0 = 1;
  BITS8(0x2).b1 = 1;
  FUN_000d5642(0x14);
  initialize_timer_state_block();
  bVar1 = IO8(0x57);
  IO8(0x57) = bVar1 & 0xfd;
  if (IO8(0x3c579) != 0xff) {
    IO16(0x56) = 0;
    IO16(0x56) = 0xd08;
    IO16(0x50) = IO8(0x3c579) - 1;
    if (IO8(0x3c579) == 0) {
      IO16(0x50) = 0;
    }
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 | 2;
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 | 1;
    __EI();
  }
  return;
}

/* @k10d me_set_3c1eb_b4 @ 0x000ea3d4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls a status flag with a 500-iteration timeout, calling helper functions each cycle.
 * summary:
 *   The function initializes a counter to 500 and enters a loop that checks bit 2 of
 *   DAT_0003c1e7. Each iteration decrements the counter, calls
 *   dispatch_state_machine_000ea43c, waits for bit 2 of DAT_0000004f to be set, clears that
 *   bit, and calls count_flag_10_to_25. If the counter reaches zero, it calls FUN_000ed66c,
 *   sets bit 2 of DAT_0003c1e7, and sets DAT_0003c1fe to 6. After the loop, it clears
 *   DAT_00000056, calls clear_bit_3_of_global_a, clears bit 4 of DAT_0003c1eb, and calls
 *   copy_and_send_two_values.
 * @end */
void me_set_3c1eb_b4(void)

{
  byte bVar1;
  
  me_set_2_b0();
  IO16(0x3c1f8) = 500;
  while ((IO8(0x3c1e7) & 4) == 0) {
    IO16(0x3c1f8) = IO16(0x3c1f8) + -1;
    if (IO16(0x3c1f8) == 0) {
      FUN_000ed66c();
      IO8(0x3c1e7) = IO8(0x3c1e7) | 4;
      IO8(0x3c1fe) = 6;
    }
    me_write_3c1fe_1();
    bVar1 = IO8(0x4f);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x4f);
    }
    bVar1 = IO8(0x4f);
    IO8(0x4f) = bVar1 & 0xfb;
    count_flag_10_to_25();
  }
  IO16(0x56) = 0;
  clear_bit_3_of_global_a();
  BITS8(0x3c1eb).b4 = 0;
  copy_and_send_two_values();
  return;
}

/* @k10d me_write_3c1fe_1 @ 0x000ea43c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Executes a state machine step based on the value of DAT_0003c1fe.
 * summary:
 *   The function calls FUN_000ea526 and then switches on the state variable DAT_0003c1fe.
 *   Depending on the state (0-5), it calls various subroutines (clear_bit1_of_dat_00000005,
 *   clear_bit_23_after_call, decrement_timer_and_dispatch_state,
 *   check_and_set_state_flag_000ea4fc) and updates the state variable or other data fields
 *   like DAT_0003c1fc. The specific roles of the callees and data fields are unknown.
 * @end */
void me_write_3c1fe_1(void)

{
  me_write_3c1f4_2();
  switch(IO8(0x3c1fe)) {
  case 0:
    clear_bit1_of_dat_00000005();
    IO8(0x3c1fe) = 1;
    break;
  case 1:
    if (IO8(0x3c1f4) == '\x01') {
      clear_bit_23_after_call();
      IO16(0x3c1fc) = (ushort)IO8(0x3f3ce);
      IO8(0x3c1fe) = 2;
    }
    break;
  case 2:
    decrement_timer_and_dispatch_state();
    me_write_3c1f4_1();
    break;
  case 3:
    me_write_3c1f4_1();
    break;
  case 4:
    decrement_timer_and_dispatch_state();
    break;
  case 5:
    decrement_timer_and_dispatch_state();
  }
  return;
}

/* @k10d decrement_timer_and_dispatch_state @ 0x000ea49c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Decments a 16-bit counter and, when it reaches zero, calls a state-specific handler and
 *   advances a state machine.
 * summary:
 *   The function decrements the global _DAT_0003c1fc. If the result is zero, it branches on
 *   the value of DAT_0003c1fe (2, 4, or 5) to call one of three unverified functions
 *   (clear_bit1_of_dat_00000005, clear_bit_23_after_call, or FUN_000ed66c). It then updates
 *   DAT_0003c1fe to the next state value (3, 5, or 6) and, in the state 5 case, sets bit 2
 *   of DAT_0003c1e7. In the state 4 case, it reloads the counter from DAT_0003f3d0.
 * @end */
void decrement_timer_and_dispatch_state(void)

{
  IO16(0x3c1fc) = IO16(0x3c1fc) - 1;
  if (IO16(0x3c1fc) == 0) {
    if (IO8(0x3c1fe) == '\x02') {
      clear_bit1_of_dat_00000005();
      IO8(0x3c1fe) = '\x03';
    }
    else if (IO8(0x3c1fe) == '\x04') {
      clear_bit_23_after_call();
      IO16(0x3c1fc) = (ushort)IO8(0x3f3d0);
      IO8(0x3c1fe) = '\x05';
    }
    else if (IO8(0x3c1fe) == '\x05') {
      FUN_000ed66c();
      IO8(0x3c1fe) = '\x06';
      BITS8(0x3c1e7).b2 = 1;
    }
  }
  return;
}

/* @k10d me_write_3c1f4_1 @ 0x000ea4fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks if a global byte equals 3, and if so calls a helper and updates two adjacent
 *   global variables.
 * summary:
 *   The function tests the global variable DAT_0003c1f4 against the value 0x03. If the
 *   condition is met, it calls clear_bit2_of_dat_00000005, copies the value from
 *   DAT_0003f3cf into the 16-bit variable _DAT_0003c1fc, and sets the byte variable
 *   DAT_0003c1fe to 4. The specific roles of these globals and the callee are not
 *   determinable from the provided context.
 * @end */
void me_write_3c1f4_1(void)

{
  if (IO8(0x3c1f4) == '\x03') {
    clear_bit2_of_dat_00000005();
    IO16(0x3c1fc) = (ushort)IO8(0x3f3cf);
    IO8(0x3c1fe) = 4;
  }
  return;
}

/* @k10d me_write_3c1f4_2 @ 0x000ea526
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_write_3c1f4_2(void)

{
  bool bVar1;
  
  bVar1 = false;
  write_nibble_to_ram_region(0x13);
  if ((BITS8(0x3c1f4).b0 == 0)) {
    if ((BITS8(0x3c003).b6 == 0)) {
      IO8(0x3c1f4) = IO8(0x3c1f4) + 1;
      IO16(0x3c1f8) = 500;
    }
  }
  else if ((BITS8(0x3c003).b6 != 0)) {
    if (IO8(0x3c1f5) == '\0') {
      IO8(0x3c1f4) = IO8(0x3c1f4) + 1;
    }
    else {
      IO8(0x3c1f5) = IO8(0x3c1f5) + -1;
      bVar1 = true;
    }
  }
  if (!bVar1) {
    IO8(0x3c1f5) = '\x04';
  }
  return;
}

/* @k10d run_timed_wait_loop @ 0x000ea58a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Executes a countdown loop that polls a status flag until a timeout or completion
 *   condition is met.
 * summary:
 *   Initializes a counter to 5000 and clears specific bits in DAT_00000002 and
 *   DAT_0003c1e7. It enters a do-while loop that decrements the counter, calls
 *   dispatch_state_machine_000ea630, and spins until bit 2 of DAT_0000004f is set. If the
 *   counter reaches zero, it sets bit 2 of DAT_0003c1e7 to break the loop. Finally, it
 *   calls FUN_000ed66c and copy_and_send_two_values.
 * @end */
void run_timed_wait_loop(void)

{
  byte bVar1;
  
  FUN_000ed7b6();
  busy_wait_on_mode_flag(100);
  IO16(0x3c1f8) = 5000;
  BITS8(0x2).b0 = 0;
  BITS8(0x2).b1 = 0;
  set_three_byte_flags_000ecda8();
  IO8(0x3c1e7) = IO8(0x3c1e7) & 0xfb | 10;
  IO8(0x3c1f4) = 0;
  IO8(0x3c1fe) = 0;
  IO8(0x3c1f5) = 4;
  IO16(0x3c1fa) = 0;
  do {
    if (IO8(0x3c1fe) < 4) {
      IO16(0x3c1fa) = IO16(0x3c1fa) + 1;
    }
    IO16(0x3c1f8) = IO16(0x3c1f8) + -1;
    if (IO16(0x3c1f8) == 0) {
      FUN_000ed66c();
      IO8(0x3c1e7) = IO8(0x3c1e7) | 4;
    }
    me_write_3c1fe_2();
    bVar1 = IO8(0x4f);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x4f);
    }
    bVar1 = IO8(0x4f);
    IO8(0x4f) = bVar1 & 0xfb;
  } while ((IO8(0x3c1e7) & 4) == 0);
  FUN_000ed66c();
  copy_and_send_two_values();
  return;
}

/* @k10d me_write_3c1fe_2 @ 0x000ea630
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Executes a state machine based on DAT_0003c1fe, calling different functions for each
 *   state.
 * summary:
 *   The function checks a flag in DAT_0003c1e7 and then switches on the value of
 *   DAT_0003c1fe. Depending on the state (0-5), it calls various subroutines
 *   (clear_bit2_of_dat_00000005, clear_bit_23_after_call,
 *   decrement_timer_and_advance_state, adjust_value_by_comparison) and updates the state
 *   variable. It also calls update_timer_state_flags_000efbec at the start of the switch
 *   block.
 * @end */
void me_write_3c1fe_2(void)

{
  if ((BITS8(0x3c1e7).b2 == 0)) {
    update_timer_state_flags_000efbec();
    switch(IO8(0x3c1fe)) {
    case 0:
      clear_bit2_of_dat_00000005();
      IO8(0x3c1fe) = 1;
      break;
    case 1:
      if (IO8(0x3c1f4) == '\x01') {
        clear_bit_23_after_call();
        IO16(0x3c1fc) = (ushort)IO8(0x3f3d1);
        IO8(0x3c1fe) = 2;
      }
      break;
    case 2:
      decrement_timer_and_advance_state();
      adjust_value_by_comparison();
      break;
    case 3:
      adjust_value_by_comparison();
      break;
    case 4:
      decrement_timer_and_advance_state();
      break;
    case 5:
      decrement_timer_and_advance_state();
    }
  }
  return;
}

/* @k10d decrement_timer_and_advance_state @ 0x000ea69c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Decrements a 16-bit counter and, upon reaching zero, executes a state-specific action
 *   and transitions to the next state.
 * summary:
 *   The function decrements the global variable _DAT_0003c1fc. If the counter reaches zero,
 *   it checks the state variable DAT_0003c1fe. Depending on the state (2, 4, or 5), it
 *   calls one of three unknown functions (clear_bit2_of_dat_00000005,
 *   clear_bit_23_after_call, or FUN_000ed66c), updates the state variable to the next value
 *   (3, 5, or 6 respectively), and may reset the counter or set a flag bit in DAT_0003c1e7.
 *   This pattern is characteristic of a simple state machine or timer-driven sequence
 *   handler.
 * @end */
void decrement_timer_and_advance_state(void)

{
  IO16(0x3c1fc) = IO16(0x3c1fc) - 1;
  if (IO16(0x3c1fc) == 0) {
    if (IO8(0x3c1fe) == '\x02') {
      clear_bit2_of_dat_00000005();
      IO8(0x3c1fe) = '\x03';
    }
    else if (IO8(0x3c1fe) == '\x04') {
      clear_bit_23_after_call();
      IO16(0x3c1fc) = (ushort)IO8(0x3f3d3);
      IO8(0x3c1fe) = '\x05';
    }
    else if (IO8(0x3c1fe) == '\x05') {
      FUN_000ed66c();
      BITS8(0x3c1e7).b2 = 1;
      IO8(0x3c1fe) = '\x06';
    }
  }
  return;
}

/* @k10d adjust_value_by_comparison @ 0x000ea6fc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Selects a byte from a comparison of two values and adjusts it based on a range check.
 * summary:
 *   The function checks if DAT_0003c1f4 equals 3. If so, it calls
 *   clear_bit1_of_dat_00000005, then selects a byte (bVar1) from DAT_0003f3d2,
 *   DAT_0003f3d5, or DAT_0003f3d4 based on comparisons between _DAT_0003c1fa and
 *   _DAT_0003f3d8/_DAT_0003f3d6. It stores this in _DAT_0003c1fc, then adds or subtracts
 *   DAT_0003f3c8 if _DAT_0003c056 is outside the range [_DAT_0003f24e - 0x10, _DAT_0003f24e
 *   + 0x30]. Finally, it sets DAT_0003c1fe to 4.
 * @end */
void adjust_value_by_comparison(void)

{
  byte bVar1;
  
  if (IO8(0x3c1f4) == '\x03') {
    clear_bit1_of_dat_00000005();
    bVar1 = IO8(0x3f3d2);
    if (IO16(0x3c1fa) < IO16(0x3f3d8)) {
      bVar1 = IO8(0x3f3d5);
    }
    if (IO16(0x3f3d6) < IO16(0x3c1fa)) {
      bVar1 = IO8(0x3f3d4);
    }
    IO16(0x3c1fc) = (ushort)bVar1;
    if ((int)(uint)IO16(0x3c056) < (int)(IO16(0x3f24e) - 0x10)) {
      IO16(0x3c1fc) = IO16(0x3c1fc) + IO8(0x3f3c8);
    }
    if ((uint)(IO16(0x3f24e) + 0x30) < (uint)IO16(0x3c056)) {
      IO16(0x3c1fc) = IO16(0x3c1fc) - IO8(0x3f3c8);
    }
    IO8(0x3c1fe) = 4;
  }
  return;
}

/* @k10d initialize_timer_state_block @ 0x000ea78e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears a flag bit and initializes a block of timer/counter state variables to specific
 *   defaults.
 * summary:
 *   Calls set_three_byte_flags_000ecda8, then clears bit 2 of DAT_0003c1e7. Sets
 *   DAT_0003c1f8 to 5000, DAT_0003c1f4 and DAT_0003c1fe to 0, and DAT_0003c1f5 to 4.
 *   Finally calls FUN_000ed88e. The specific meaning of these globals is not determinable
 *   from the pseudocode alone.
 * @end */
void initialize_timer_state_block(void)

{
  set_three_byte_flags_000ecda8();
  BITS8(0x3c1e7).b2 = 0;
  IO16(0x3c1f8) = 5000;
  IO8(0x3c1f4) = 0;
  IO8(0x3c1fe) = 0;
  IO8(0x3c1f5) = 4;
  FUN_000ed88e();
  return;
}

/* @k10d count_flag_10_to_25 @ 0x000ea7c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Increments a counter when bit 4 of DAT_0003c1eb is set, and calls
 *   clear_bit_3_of_global_a once the counter reaches 25.
 * summary:
 *   Checks bit 4 (0x10) of the global flag word DAT_0003c1eb. If set, it increments the
 *   byte counter at DAT_0003c202. When the counter wraps to 0x19 (25), it invokes
 *   clear_bit_3_of_global_a and clears bit 4 of DAT_0003c1eb. The function is called from
 *   two other routines, suggesting it is part of a periodic or event-driven state machine.
 * @end */
void count_flag_10_to_25(void)

{
  if (((IO8(0x3c1eb) & 0x10) != 0) && (IO16(0x3c202) = IO16(0x3c202) + 1, IO16(0x3c202) == 0x19)) {
    clear_bit_3_of_global_a();
    IO8(0x3c1eb) = IO8(0x3c1eb) & 0xef;
  }
  return;
}

/* @k10d clear_three_flag_bits @ 0x000eaf66
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears specific bits in three global flag variables using bitwise AND masks.
 * summary:
 *   The function performs three independent bitwise AND operations on global variables
 *   DAT_0003c1eb, DAT_00000401, and DAT_0003c588. It clears bit 7 of DAT_0003c1eb, bit 1 of
 *   DAT_00000401, and bit 2 of DAT_0003c588. No other side effects or function calls are
 *   present.
 * @end */
void clear_three_flag_bits(void)

{
  byte bVar1;
  
  BITS8(0x3c1eb).b7 = 0;
  bVar1 = IO8(0x401);
  IO8(0x401) = bVar1 & 0xfd;
  BITS8(0x3c588).b2 = 0;
  return;
}

/* @k10d me_set_3c1e7_b4 @ 0x000eaf7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_3c1e7_b4(void)

{
  byte bVar1;
  ushort uVar2;
  
  copy_global_and_call_helper();
  write_nibble_to_ram_region(0x13);
  if ((BITS8(0x3c003).b7 != 0)) {
    IO8(0x3c1eb) = IO8(0x3c1eb) | 4;
    wait_for_status_flag();
    IO8(0x3c1eb) = IO8(0x3c1eb) & 0xfb;
  }
  IO8(0x3c588) = IO8(0x3c588) & 0xfb | 2;
  BITS8(0x3c1e7).b4 = 0;
  BITS8(0x2).b0 = 1;
  BITS8(0x2).b1 = 1;
  me_read_3c01c();
  /* stock: a 32-bit counter at 0x3f3ec (big-endian: high half 0x3f3ec, low half 0x3f3ee), incremented as a
     word; each half is then stored and passed on separately. Ghidra split the add into mismatched halves. */
  IO16(0x3c276) = IO16(0x3f3ec);
  IO32(0x3f3ec) = IO32(0x3f3ec) + 1;
  IO16(0x3c21a) = 0x3f6;
  IO16(0x3c21c) = IO16(0x3f3ec);
  me_fn_0ea04e(0x3f6,IO16(0x3f3ec));
  if (IO16(0x3f3ec) != IO16(0x3c276)) {
    FUN_000d5642(10);
  }
  IO16(0x3c21a) = 0x3f7;
  IO16(0x3c21c) = IO16(0x3f3ee);
  me_fn_0ea04e(0x3f7,IO16(0x3f3ee));
  if (((BITS8(0x3c396).b4 == 0)) && ((IO8(0x3f3e1) & 0x40) == 0)) {
    if ((((IO8(0x3c440) != '\b') && (IO8(0x3c440) != '\x11')) && ((BITS8(0x3c4d1).b3 == 0))) &&
       (((BITS8(0x3c4d0).b6 == 0) && ((BITS8(0x3c1ec).b0 == 0))))) {
      lens_fn_0e25b8();
    }
    IO8(0xdb) = 0x13;
    uVar2 = IO16(0xd8);
    IO32(0x3c264) = (uint)uVar2 << 2;
    set_two_byte_state_pair_000ecd6c();
    set_three_byte_flags_000ecde4();
    initialize_state_block(IO32(0x3c264));
  }
  else {
    lens_fn_0e25aa();
  }
  me_fn_0ea14a();
  if (((BITS8(0x3c036).b0 == 0)) && ((IO8(0x3c493) == '\t' || (IO8(0x3c493) == '\x15')))) {
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c066).b6 == 0)) {
    FUN_000d9e2c();
    if ((((BITS8(0x3c396).b4 == 0)) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
       (((BITS8(0x3c193).b0 != 0) || ((BITS8(0x3c004).b1 != 0))))) {
      IO8(0xd7) = 0x13;
      uVar2 = IO16(0xd4);
      IO32(0x3c268) = (uint)uVar2 << 2;
      set_two_byte_state_pair_000ecd6c();
      initialize_state_block(IO32(0x3c268));
    }
    IO8(0x3c1eb) = IO8(0x3c1eb) | 2;
    process_camera_state_flags_000c4a56();
    process_camera_state_flags_000da058();
  }
  BITS8(0x57).b0 = 0;
  BITS8(0x6).b6 = 1;
  if (((BITS8(0x3c396).b4 == 0)) && ((IO8(0x3f3e1) & 0x40) == 0)) {
    bVar1 = IO8(0x4f);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x4f);
    }
    bVar1 = IO8(0x4f);
    IO8(0x4f) = bVar1 & 0xfb;
    IO8(0x3c1ea) = IO8(0x3c1ea) | 8;
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c268) = (uint)uVar2 << 2;
    initialize_state_block((int)IO32(0x3c268));   /* stock: ld @r8,r4 -- the value just stored at 0x3c268 */
    set_two_byte_state_pair_000ecd6c();
  }
  return;
}

/* @k10d run_timed_polling_loop @ 0x000eb184
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Runs a bounded polling loop with periodic delays and a post-loop delay based on the
 *   final counter value.
 * summary:
 *   The function initializes several state flags and enters a while loop that calls
 *   FUN_000ebf80 and dispatch_state_machine_000eb4de, decrementing a counter and
 *   incrementing _DAT_0003c1e8. Every 5 iterations it triggers a delay via
 *   update_status_flags_and_counters_000de274. After the loop exits, it calls
 *   busy_wait_on_mode_flag with a delay value (800, 600, 400, or 200) selected by the final
 *   value of _DAT_0003c1e8, followed by a series of cleanup calls including FUN_000c4e4c,
 *   dispatch_mode_transition_000da2c4, and set_flag_from_state_bits.
 * @end */
void run_timed_polling_loop(void)

{
  byte bVar1;
  ushort uVar2;
  
  if ((BITS8(0x3c1ed).b7 == 0)) {
    FUN_000ed7b6();
  }
  IO16(0x3c1e8) = 0;
  if ((((BITS8(0x3c066).b6 != 0)) || ((BITS8(0x3c05d).b4 != 0))) || ((BITS8(0x3c214).b0 != 0))) {
    BITS8(0x2).b0 = 1;
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 2;
  }
  IO16(0x3c202) = 0;
  IO8(0x3c1eb) = IO8(0x3c1eb) & 0xe7;
  process_state_flags_and_dispatch_000cb0c6();
  dispatch_mode_transition_000dfc72(1,0);
  FUN_000ecd00();
  IO8(0x3c1eb) = IO8(0x3c1eb) & 0xfd;
  IO8(0x3c588) = IO8(0x3c588) & 0xfd | 4;
  initialize_timer_state_block();
  IO16(0x56) = 0xd00;
  if ((IO8(0x3c579) != 0) && (IO8(0x3c579) != 0xff)) {
    IO16(0x56) = 0xd08;
    IO16(0x50) = IO8(0x3c579) - 1;
    BITS8(0x57).b1 = 1;
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 | 1;
    __EI();
  }
  IO8(0x3c1f4) = 0;
  IO8(0x3c1f5) = 4;
  IO8(0x3c1f6) = 0;
  IO8(0x3c1f7) = 4;
  while ((IO8(0x3c1e7) & 4) == 0) {
    FUN_000ebf80();
    IO16(0x3c1f8) = IO16(0x3c1f8) + -1;
    if (IO16(0x3c1f8) == 0) {
      IO8(0x3c1e7) = IO8(0x3c1e7) | 0x10;
      FUN_000ed66c();
      IO8(0x3c1e7) = IO8(0x3c1e7) | 4;
    }
    me_set_3c1ed_b1();
    IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
    if ((IO16(0x3c1e8) == 5) && ((BITS8(0x3f3e1).b6 == 0))) {
      IO16(0x3c1e8) = 0;
      if ((IO8(0x3c1ea) & 8) == 0) {
        update_status_flags_and_counters_000de274(1000);
      }
      else {
        IO8(0xd7) = 0x13;
        uVar2 = IO16(0xd4);
        IO32(0x3c268) = (uint)uVar2 << 2;
        update_status_flags_and_counters_000de274((int)((uint)uVar2 << 2));   /* stock: r4 = the value just stored */
        set_two_byte_state_pair_000ecd6c();
        IO8(0x3c1ea) = IO8(0x3c1ea) & 0xf7;
      }
    }
    bVar1 = IO8(0x4f);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x4f);
    }
    bVar1 = IO8(0x4f);
    IO8(0x4f) = bVar1 & 0xfb;
    count_flag_10_to_25();
  }
  if ((BITS8(0x3c1ed).b7 == 0)) {
    copy_and_send_two_values();
  }
  if (IO16(0x3c1e8) == 0) {
    busy_wait_on_mode_flag(800);
  }
  if (IO16(0x3c1e8) == 1) {
    busy_wait_on_mode_flag(600);
  }
  if (IO16(0x3c1e8) == 2) {
    busy_wait_on_mode_flag(400);
  }
  if (IO16(0x3c1e8) == 3) {
    busy_wait_on_mode_flag(200);
  }
  BITS8(0x4f).b2 = 0;
  if (((IO8(0x3c1e7) & 0x10) == 0) && ((BITS8(0x3c066).b6 == 0))) {
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      IO16(0x56) = 0;
      IO16(0x50) = 2000;
      IO16(0x56) = 0x418;
      BITS8(0x57).b1 = 1;
      bVar1 = IO8(0x57);
      IO8(0x57) = bVar1 | 1;
      set_three_byte_flags_000ecde4();
      update_status_flags_and_counters_000de274(1000);
    }
    FUN_000c4e4c();
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      IO16(0x56) = 0;
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      set_two_byte_state_flags();
      set_three_byte_flags_000ecde4();
      update_status_flags_and_counters_000de274(1000);
    }
    dispatch_mode_transition_000da2c4();
    set_flag_from_state_bits();
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      IO8(0xdb) = 0x11;
      IO16(0x3c262) = IO16(0xd8);
      set_three_byte_flags_000ecde4();
      update_status_flags_and_counters_000de274(IO16(0x3c262));
    }
    BITS8(0x3c1ec).b2 = 0;
    if (((BITS8(0x3c1ed).b4 == 0)) &&
       (((((BITS8(0x3c181).b6 == 0) || ((BITS8(0x3c589).b0 == 0))) || (IO8(0x3c492) == '\0')) ||
        (((BITS8(0x3c181).b6 != 0) && ((BITS8(0x3c588).b6 != 0))))))) {
      dispatch_event_by_code_000da3b8();
      BITS8(0x3c1ec).b2 = 1;
      if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
        bVar1 = IO8(0x4f);
        while ((bVar1 & 4) == 0) {
          bVar1 = IO8(0x4f);
        }
        bVar1 = IO8(0x4f);
        IO8(0x4f) = bVar1 & 0xfb;
        set_three_byte_flags_000ecde4();
        update_status_flags_and_counters_000de274(1000);
      }
    }
    IO16(0x56) = 0x1000;
    clear_bit_3_of_global_a();
    IO8(0x3c1eb) = IO8(0x3c1eb) & 0xef;
    return;
  }
  IO16(0x56) = 0x1000;
  return;
}

/* @k10d me_set_3c1ed_b1 @ 0x000eb4de
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Executes a state machine based on DAT_0003c1fe, calling different subroutines for each
 *   state.
 * summary:
 *   The function first calls update_two_byte_counter, then switches on the value of
 *   DAT_0003c1fe. Depending on the state (0-5) and conditions involving DAT_0003f3de and
 *   DAT_0003c1ea, it calls various other functions (clear_bit2_of_dat_00000005,
 *   set_flag_bits_and_copy_globals, increment_and_check_counter, clear_bit_23_after_call,
 *   decrement_state_timer, dispatch_on_state_flag_000eb62e) and updates state variables
 *   like DAT_0003c1fe and DAT_0003c1ed. The specific roles of these callees and data
 *   variables are unknown.
 * @end */
void me_set_3c1ed_b1(void)

{
  update_two_byte_counter();
  switch(IO8(0x3c1fe)) {
  case 0:
    if ((IO8(0x3f3de) == '\0') || ((IO8(0x3c1ea) & 0x20) != 0)) {
      clear_bit2_of_dat_00000005();
    }
    else {
      set_flag_bits_and_copy_globals();
      IO16(0x3c1fc) = 0;
    }
    IO8(0x3c1fe) = 1;
    break;
  case 1:
    if ((IO8(0x3f3de) != '\0') && ((IO8(0x3c1ea) & 0x20) == 0)) {
      increment_and_check_counter();
    }
    if (IO8(0x3c1f4) == '\x01') {
      clear_bit_23_after_call();
      IO16(0x3c1fc) = (ushort)IO8(0x3f3c0);
      IO8(0x3c1fe) = 2;
      BITS8(0x3c1ed).b1 = 1;
    }
    break;
  case 2:
    decrement_state_timer();
    me_write_3c1f4_3();
    break;
  case 3:
    me_write_3c1f4_3();
    break;
  case 4:
    decrement_state_timer();
    break;
  case 5:
    decrement_state_timer();
  }
  return;
}

/* @k10d decrement_state_timer @ 0x000eb572
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Decments a 16-bit counter and updates a secondary counter based on a state machine
 *   mode.
 * summary:
 *   The function decrements the global variable _DAT_0003c1fc. If the state variable
 *   DAT_0003c1fe is 4, it adjusts DAT_0003c1ff based on the relationship between
 *   _DAT_0003c1fc and DAT_0003f3dc. When _DAT_0003c1fc reaches 0, it triggers state
 *   transitions: calling clear_bit2_of_dat_00000005 for state 2, or clearing a bit in
 *   DAT_00000425 and calling clear_bit_23_after_call for state 4, while setting state to 6
 *   and setting bit 2 of DAT_0003c1e7.
 * @end */
void decrement_state_timer(void)

{
  byte bVar1;
  
  IO16(0x3c1fc) = IO16(0x3c1fc) - 1;
  if ((IO8(0x3f3dc) != 0) && (IO8(0x3c1fe) == '\x04')) {
    if (IO8(0x3f3dc) < IO16(0x3c1fc)) {
      if (1 < IO8(0x3c1ff)) {
        IO8(0x3c1ff) = IO8(0x3c1ff) - 1;
        IO16(0x14a) = (ushort)IO8(0x3f3dc);
        IO16(0x14c) = (ushort)IO8(0x3c1ff);
      }
    }
    else if (IO16(0x3c1fc) < IO8(0x3f3dc)) {
      IO8(0x3c1ff) = IO8(0x3c1ff) + 1;
      IO16(0x14a) = (ushort)IO8(0x3f3dc);
      IO16(0x14c) = (ushort)IO8(0x3c1ff);
    }
  }
  if (IO16(0x3c1fc) == 0) {
    if (IO8(0x3c1fe) == '\x02') {
      clear_bit2_of_dat_00000005();
      IO8(0x3c1fe) = '\x03';
    }
    else if (IO8(0x3c1fe) == '\x04') {
      bVar1 = IO8(0x425);
      IO8(0x425) = bVar1 & 0xef;
      clear_bit_23_after_call();
      IO16(0x3c1fc) = (ushort)IO8(0x3f3c2);
      IO8(0x3c1fe) = '\x06';
      IO8(0x3c1e7) = IO8(0x3c1e7) | 4;
    }
    else if (IO8(0x3c1fe) == '\x05') {
      IO8(0x3c1fe) = '\x06';
      IO8(0x3c1e7) = IO8(0x3c1e7) | 4;
    }
  }
  return;
}

/* @k10d me_write_3c1f4_3 @ 0x000eb62e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a state byte and calls one of two handlers based on a secondary flag, then
 *   updates two status fields.
 * summary:
 *   The function tests DAT_0003c1f4 for the value 3. If true, it branches on DAT_0003f3dc:
 *   calling clear_bit1_of_dat_00000005 if zero, or FUN_000ecbac otherwise. It then copies
 *   DAT_0003f3c1 to _DAT_0003c1fc and sets DAT_0003c1fe to 4. The specific roles of the
 *   callees and data globals are unknown.
 * @end */
void me_write_3c1f4_3(void)

{
  if (IO8(0x3c1f4) == '\x03') {
    if (IO8(0x3f3dc) == '\0') {
      clear_bit1_of_dat_00000005();
    }
    else {
      FUN_000ecbac();
    }
    IO16(0x3c1fc) = (ushort)IO8(0x3f3c1);
    IO8(0x3c1fe) = 4;
  }
  return;
}

/* @k10d update_two_byte_counter @ 0x000eb66a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Increments a byte counter and resets a second byte to 4 based on bit flags in two
 *   global variables.
 * summary:
 *   Calls write_nibble_to_ram_region with argument 0x13. Checks bit 0 of DAT_0003c1f4 and
 *   bit 5 of DAT_0003c003 to decide whether to increment DAT_0003c1f4 or decrement
 *   DAT_0003c1f5. If DAT_0003c1f5 was not decremented, it is set to 4. The function
 *   manipulates two adjacent global bytes that appear to form a 16-bit state or counter.
 * @end */
void update_two_byte_counter(void)

{
  bool bVar1;
  
  bVar1 = false;
  write_nibble_to_ram_region(0x13);
  if ((BITS8(0x3c1f4).b0 == 0)) {
    if ((BITS8(0x3c003).b5 == 0)) {
      IO8(0x3c1f4) = IO8(0x3c1f4) + 1;
    }
  }
  else if ((BITS8(0x3c003).b5 != 0)) {
    if (IO8(0x3c1f5) == '\0') {
      IO8(0x3c1f4) = IO8(0x3c1f4) + 1;
    }
    else {
      IO8(0x3c1f5) = IO8(0x3c1f5) + -1;
      bVar1 = true;
    }
  }
  if (!bVar1) {
    IO8(0x3c1f5) = '\x04';
  }
  return;
}

/* @k10d update_timer_counter_state @ 0x000eb6c4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a pair of byte counters based on a flag bit in DAT_0003c003.
 * summary:
 *   Calls write_nibble_to_ram_region with argument 0x13. If bit 7 of DAT_0003c003 is set,
 *   it either increments DAT_0003c1f6 (if DAT_0003c1f7 is zero) or decrements DAT_0003c1f7.
 *   If the decrement path was not taken, DAT_0003c1f7 is reset to 4. The specific hardware
 *   or logical meaning of these counters is not determinable from the pseudocode alone.
 * @end */
void update_timer_counter_state(void)

{
  bool bVar1;
  
  bVar1 = false;
  write_nibble_to_ram_region(0x13);
  if ((BITS8(0x3c003).b7 != 0)) {
    if (IO8(0x3c1f7) == '\0') {
      IO8(0x3c1f6) = IO8(0x3c1f6) + '\x01';
    }
    else {
      IO8(0x3c1f7) = IO8(0x3c1f7) + -1;
      bVar1 = true;
    }
  }
  if (!bVar1) {
    IO8(0x3c1f7) = '\x04';
  }
  return;
}

/* @k10d process_camera_state_update @ 0x000eb706
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates camera state flags and dispatches to specific handler functions based on
 *   current mode and status bits.
 * summary:
 *   The function checks global state flags (DAT_0003c396, DAT_0003f3e1) and waits for
 *   specific bits in DAT_0000004f. It sets bit 3 of DAT_0003c1ed and clears _DAT_0003c1e8.
 *   Depending on the value of DAT_0003c564, it branches into two main paths, calling
 *   various unverified functions (e.g., poll_flag_and_delay,
 *   process_status_flag_transition) and managing timeout-like delays via
 *   update_status_flags_and_counters_000de274. It also handles specific conditions related
 *   to DAT_0003c493 and DAT_0003c214 to trigger further state changes or calls.
 * @end */
void process_camera_state_update(void)

{
  bool bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = false;
  if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
    bVar2 = IO8(0x4f);
    while ((bVar2 & 4) == 0) {
      bVar2 = IO8(0x4f);
    }
    bVar2 = IO8(0x4f);
    IO8(0x4f) = bVar2 & 0xfb;
    update_status_flags_and_counters_000de274(1000);
  }
  FUN_000eb9a4();
  BITS8(0x3c1ed).b3 = 1;
  IO16(0x3c1e8) = 0;
  if (IO8(0x3c564) < 0x81) {
    poll_flag_and_delay();
    copy_global_and_call_helper();
    if ((BITS8(0x3c58b).b3 == 0)) {
      FUN_000ed8b8();
    }
    if (((IO8(0x3c214) & 8) != 0) && ((BITS8(0x3f3e1).b1 != 0))) {
      bVar2 = IO8(0x1);
      while (((bVar2 & 2) != 0 && (bVar2 = IO8(0x1), (bVar2 & 4) == 0))) {
        FUN_000d5642(10);
        bVar2 = IO8(0x1);
        if ((bVar2 & 8) == 0) {
          BITS8(0x3c030).b3 = 0;
          FUN_000d5fbe();
          FUN_000d5642(10);
          bVar2 = IO8(0x1);
          while ((bVar2 & 8) == 0) {
            bVar2 = IO8(0x1);
          }
        }
        bVar2 = IO8(0x1);
      }
    }
    check_state_and_call_subroutine();
    if ((BITS8(0x3c181).b6 == 0)) {
      if ((IO8(0x3c493) == '\x15') || ((IO8(0x3c493) == '\t' && ((BITS8(0x3c588).b5 == 0))))) {
        if ((BITS8(0x3c589).b6 == 0)) {
          FUN_000ec718();
        }
      }
      else if ((((IO8(0x3c493) == '\0') && ((BITS8(0x3c588).b5 == 0))) &&
               ((BITS8(0x3c588).b6 == 0))) || ((IO8(0x3c492) == '\0' || (IO8(0x3c492) == '\f'))))
      {
        FUN_000ec986();
      }
    }
    if ((IO8(0x3c214) & 2) == 0) {
      process_status_flag_transition();
      write_masked_field_and_call_two_routines(6,IO8(0x3c007) | 1);
      bVar2 = IO8(0xcf);
      while ((bVar2 & 4) == 0) {
        if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
           (bVar2 = IO8(0x4f), (bVar2 & 4) != 0)) {
          bVar2 = IO8(0x4f);
          IO8(0x4f) = bVar2 & 0xfb;
          update_status_flags_and_counters_000de274(1000);
        }
        bVar2 = IO8(0xcf);
      }
      bVar2 = IO8(0xcf);
      IO8(0xcf) = bVar2 & 0xfb;
      FUN_000ed66c();
      if ((BITS8(0x3c4de).b0 == 0)) {
        wait_for_condition_with_timeout();
      }
      else {
        if (IO8(0x3c060) == '\x03') {
          write_masked_field_and_call_two_routines(0xf,1);
        }
        else {
          write_masked_field_and_call_two_routines(0xf,7);
        }
        branch_on_two_flag_bits();
      }
    }
    else {
      FUN_000ed620();
      bVar2 = IO8(0x2);
      IO8(0x2) = bVar2 & 0xfd;
    }
  }
  else {
    bVar2 = IO8(0xcf);
    while ((bVar2 & 4) == 0) {
      if (((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
          (bVar2 = IO8(0x4f), (bVar2 & 4) != 0)) && (!bVar1)) {
        uVar3 = IO16(0xca);
        if (uVar3 < 800) {
          bVar2 = IO8(0x4f);
          IO8(0x4f) = bVar2 & 0xfb;
          bVar1 = true;
        }
        else {
          bVar2 = IO8(0x4f);
          IO8(0x4f) = bVar2 & 0xfb;
          update_status_flags_and_counters_000de274(1000);
        }
      }
      bVar2 = IO8(0xcf);
    }
    if (((IO8(0x3c214) & 8) != 0) && ((BITS8(0x3f3e1).b1 != 0))) {
      bVar2 = IO8(0x1);
      while (((bVar2 & 2) != 0 && (bVar2 = IO8(0x1), (bVar2 & 4) == 0))) {
        FUN_000d5642(10);
        bVar2 = IO8(0x1);
        if ((bVar2 & 8) == 0) {
          BITS8(0x3c030).b3 = 0;
          FUN_000d5fbe();
          FUN_000d5642(10);
          bVar2 = IO8(0x1);
          while ((bVar2 & 8) == 0) {
            bVar2 = IO8(0x1);
          }
        }
        bVar2 = IO8(0x1);
      }
    }
    BITS8(0x2).b1 = 0;
    if (bVar1) {
      bVar2 = IO8(0x4f);
      IO8(0x4f) = bVar2 & 0xfb;
      set_three_byte_flags_000ecde4();
      update_status_flags_and_counters_000de274(1000);
    }
  }
  return;
}
