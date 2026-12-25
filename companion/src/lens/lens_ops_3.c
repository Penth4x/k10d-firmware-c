/* lens_ops_3.c - Companion Lens Operations Part 3 (0xe0edc..0xe17b8)
 * Consolidated from 23 single-function .c files.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d FUN_000e0edc @ 0x000e0edc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_init_state_and_fill_buffer(void)

{
  lens_initialize_unknown_state();
  cc_call_subroutine_with_0x1e();
  lens_fill_buffer_repeated_byte((volatile void *)&DAT_0003c140,8);
  return;
}

/* @k10d fill_buffer_with_repeated_byte @ 0x000e0ef2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Writes the return value of lens_wait_for_flag_and_store_byte(0xff) into param_1 repeatedly
 *   for param_2 iterations.
 * summary:
 *   Loops param_2 times, calling wait_if_flag_is_two and lens_wait_for_flag_and_store_byte(0xff)
 *   each iteration, storing the resulting byte into the buffer at param_1 and advancing the
 *   pointer. Both callees are unnamed, so the specific data source and side effects of
 *   wait_if_flag_is_two are unknown. The function acts as a buffer-fill routine whose fill
 *   value is determined by lens_wait_for_flag_and_store_byte.
 * @end */
void lens_fill_buffer_repeated_byte(volatile uint8_t *param_1,short param_2)

{
  undefined1 uVar1;
  
  do {
    cc_wait_if_flag_is_two();
    uVar1 = lens_wait_for_flag_and_store_byte(0xff);
    *param_1 = uVar1;
    param_1 = param_1 + 1;
    param_2 = param_2 + -1;
  } while (param_2 != 0);
  return;
}

/* @k10d read_bytes_with_ready_wait @ 0x000e0f1a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Reads a sequence of bytes into a buffer, waiting for a ready flag before each read.
 * summary:
 *   The function loops param_2 times. In each iteration it waits until bit 2 of
 *   DAT_00000057 is set, then clears that bit. It calls lens_wait_for_flag_and_store_byte with
 *   argument 0xff and stores the returned byte into the buffer pointed to by param_1,
 *   incrementing the pointer. The role of DAT_00000057 and lens_wait_for_flag_and_store_byte is
 *   not independently verified, so the specific hardware or protocol is not named.
 * @end */
void lens_read_bytes_ready_wait(volatile uint8_t *param_1,short param_2)

{
  byte bVar1;
  undefined1 uVar2;
  
  do {
    bVar1 = IO8(0x57);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x57);
    }
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfb;
    uVar2 = lens_wait_for_flag_and_store_byte(0xff);
    *param_1 = uVar2;
    param_1 = param_1 + 1;
    param_2 = param_2 + -1;
  } while (param_2 != 0);
  return;
}

/* @k10d initialize_state_variables_000e0f4a @ 0x000e0f4a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a set of small integer constants to global variables and calls several
 *   initialization routines.
 * summary:
 *   The function checks the lower two bits of DAT_00000484 to conditionally call
 *   busy_wait_on_mode_flag and set _DAT_00000064 to either 0x7f or 7. It unconditionally
 *   calls set_two_byte_state_pair_000d5828, lens_wait_for_flag_and_store_byte, and
 *   poll_status_flag_and_set_ready, and writes specific ae_values to globals like
 *   DAT_00000063, DAT_00000062, DAT_00000060, DAT_00000420, and DAT_00000067. It also
 *   clears bit 3 of bRam00000000 and conditionally increments DAT_0003c122 before calling
 *   lens_reset_state_block.
 * @end */
signed char lens_initialize_state_variables(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    cc_busy_wait_on_mode_flag(0x9e);
  }
  cc_set_two_byte_state_pair();
  IO8(0x67) = 0;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x13;
  IO8(0x60) = 4;
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    IO16(0x64) = 0x7f;
  }
  else {
    IO16(0x64) = 7;
  }
  IO8(0x420) = 6;
  IO8(0x67) = 2;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  if (((BITS8(0x3f505).b2 == 0)) && ((BITS8(0x3f505).b3 == 0))) {
    uVar2 = 0xc9;
  }
  else {
    uVar2 = 200;
  }
  lens_wait_for_flag_and_store_byte(uVar2);
  poll_status_flag_and_set_ready();
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + ' ';
    lens_reset_state_block(4);
  }
  return IO8(0x3c122);
}

/* @k10d subtract_popcount @ 0x000e1058
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Subtracts the number of set bits in param_1 from param_2.
 * summary:
 *   Iterates through the 16 bits of param_1, shifting right by one each iteration. In each
 *   step, it subtracts the least significant bit of param_1 from param_2. The loop
 *   terminates when param_1 becomes zero. The final value of param_2 is returned.
 * @end */
int lens_subtract_popcount(uint param_1,int param_2)

{
  for (; param_1 != 0; param_1 = param_1 >> 1 & 0xffff) {
    param_2 = (int)(short)((short)param_2 - ((ushort)param_1 & 1));
  }
  return param_2;
}

/* @k10d dispatch_state_machine_000e1072 @ 0x000e1072
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Routes execution to specific handler functions based on the value of a global state
 *   variable.
 * summary:
 *   The function checks the value of _DAT_0003c126 to determine which branch to execute. It
 *   calls different subroutines (lens_set_flag_based_byte, lens_set_state_flag_char,
 *   lens_update_state_flags_condition, etc.) depending on whether the state is 4, 1, or other
 *   ae_values. It also manipulates flags in DAT_0003c023 and DAT_0000000d based on bit
 *   patterns in the state variable and other globals.
 * @end */
void lens_dispatch_state_machine(void)

{
  byte bVar1;
  
  if (IO16(0x3c126) == 4) {
    lens_set_flag_based_byte();
  }
  else if (IO16(0x3c126) == 1) {
    lens_set_state_flag_char();
    lens_set_flag_state_matches();
  }
  else {
    lens_update_state_flags_condition();
    lens_set_flag_state_matches();
    IO8(0x3c023) = IO8(0x3c023) & 0x7f;
    if (((((IO16(0x3c126) & 0x80) != 0) || ((IO16(0x3c126) & 0x20) != 0)) &&
        ((BITS8(0x3f505).b7 != 0))) && (bVar1 = IO8(0x484), (bVar1 & 3) != 2)) {
      if ((BITS8(0x3c021).b7 != 0)) {
        bVar1 = IO8(0xd);
        IO8(0xd) = bVar1 | 1;
      }
      cc_busy_wait_on_mode_flag(0x14);
      pa_write_484_1();
      IO8(0x3c023) = IO8(0x3c023) | 0x80;
    }
    if ((IO16(0x3c126) & 0x80) == 0) {
      if ((IO16(0x3c126) & 0x2000) == 0) {
        if ((IO16(0x3c126) & 0x20) == 0) {
          if (((IO16(0x3c126) & 0x10) == 0) && ((IO16(0x3c126) & 8) != 0)) {
            lens_dispatch_on_state_bits();
          }
        }
        else {
          lens_write_3c12a();
        }
      }
      else {
        lens_poll_byte_until_change();
      }
    }
    else {
      lens_set_3c130_b3_2();
    }
    if ((IO8(0x3c023) & 0x80) != 0) {
      if (((BITS8(0x3c021).b7 != 0)) && ((BITS8(0x3f50e).b1 != 0))) {
        bVar1 = IO8(0xd);
        IO8(0xd) = bVar1 & 0xfe;
      }
      IO8(0x484) = 0x78;
    }
  }
  if (((IO16(0x3c126) == 1) || (IO16(0x3c126) == 4)) || (IO16(0x3c126) == 2)) {
    lens_clear_32_byte_buffer_1();
    lens_clear_32_byte_buffer_2();
  }
  return;
}

/* @k10d set_flag_if_state_matches @ 0x000e113c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bit 3 of DAT_0003c126 if the lower 5 bits of DAT_0003c110 equal 0x48.
 * summary:
 *   The function checks if (DAT_0003c110 & 0xf8) equals 0x48. If true, it sets bit 3 (value
 *   8) in DAT_0003c126. No other side effects or callees are present. The specific meaning
 *   of these globals is not determinable from the code alone.
 * @end */
void lens_set_flag_state_matches(void)

{
  if ((IO8(0x3c110) & 0xf8) == 0x48) {
    BITS8(0x3c126).b3 = 1;
  }
  return;
}

/* @k10d update_state_flags_on_condition @ 0x000e1154
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates flag bits in DAT_0003c126 and DAT_0003c129 based on the value of DAT_0003c100.
 * summary:
 *   Checks if bits 3-5 of DAT_0003c100 equal 0x30. If so, it merges bits 4-6 of
 *   DAT_0003c109 into DAT_0003c129. If the result is 0x77, it sets bit 0 of DAT_0003c126;
 *   otherwise, it calls lens_set_flag_based_byte. It then sets bit 9 of DAT_0003c126 and
 *   conditionally sets bit 10 if bit 5 of DAT_0003c107 is set.
 * @end */
void __attribute__((noinline, noipa)) lens_update_state_flags_condition(void)

{
  undefined1 uVar1;
  
  if ((IO8(0x3c100) & 0xf8) == 0x30) {
    IO8(0x3c129) = IO8(0x3c109) & 0x70 | IO8(0x3c129) & 7;
    if (IO8(0x3c129) == 0x77) {
      IO16(0x3c126) = 1;
    }
    else {
      lens_set_flag_based_byte();
    }
    uVar1 = IO8(0x3c127);
    IO16(0x3c126) = IO16(0x3c126) | 0x200;
    if ((BITS8(0x3c107).b5 != 0)) {
      IO16(0x3c126) = CONCAT11(IO8(0x3c126),uVar1) | 0x400;
    }
  }
  return;
}

/* @k10d poll_byte_until_change @ 0x000e11aa
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Polls a byte at DAT_0003c128 via poll_input_and_fill_buffer until it changes or a retry
 *   limit is reached.
 * summary:
 *   Checks bit 1 of DAT_00000008 as a gate. If set, it repeatedly calls
 *   poll_input_and_fill_buffer(0x82,5,&DAT_0003c128,1) up to two times, comparing the new
 *   value against the initial snapshot cVar1. After the loop, it calls
 *   poll_input_and_fill_buffer(0x82,1,&DAT_0003c12d,1) and
 *   lens_update_low_nibble(7). If bit 0 of DAT_0003c022 is set, it sets bit 3 of
 *   DAT_0003c130 and calls lens_set_3c130_b4_1. The specific hardware or
 *   protocol role of the 0x82 command and the DAT globals is not determinable from the
 *   pseudocode alone.
 * @end */
void lens_poll_byte_until_change(void)

{
  byte bVar1;
  signed char cVar2;
  int iVar3;
  
  cVar2 = IO8(0x3c128);
  bVar1 = IO8(0x8);
  if ((bVar1 & 2) != 0) {
    iVar3 = 2;
    do {
      poll_input_and_fill_buffer(0x82,5,(volatile void *)&DAT_0003c128,1);
      if (cVar2 == IO8(0x3c128)) {
        iVar3 = 0;
      }
      else {
        iVar3 = iVar3 + -1;
      }
    } while (iVar3 != 0);
    poll_input_and_fill_buffer(0x82,1,(volatile void *)&DAT_0003c12d,1);
    lens_update_low_nibble(7);
    if ((BITS8(0x3c022).b0 != 0)) {
      BITS8(0x3c130).b3 = 1;
      lens_set_3c130_b4_1();
    }
  }
  return;
}

/* @k10d FUN_000e1210 @ 0x000e1210
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_set_3c130_b3_2(void)

{
  int iVar1;
  
  iVar1 = lens_write_3c122_1();
  if (iVar1 == 0) {
    dispatch_key_event(0x72,(uint32_t)&DAT_0003c128);
    dispatch_key_event(0x73,(uint32_t)&DAT_0003c12a);
    check_key_and_dispatch(0xb2,1);
    lens_update_low_three_bits(7);
    if ((BITS8(0x3c022).b0 == 0)) {
      check_key_enabled_and_dispatch(0xd1);
    }
    else {
      BITS8(0x3c130).b3 = 1;
      lens_set_3c130_b4_2();
    }
  }
  return;
}

/* @k10d FUN_000e1268 @ 0x000e1268
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_write_3c12a(void)

{
  int iVar1;
  
  cc_call_subroutine_with_mode_delay();
  lens_read_bytes_if_enabled(99,(volatile void *)&DAT_0003c128,1);
  lens_read_bytes_if_enabled((uint)(0x65),(uint8_t *)(0x3c137),(short)(4));
  iVar1 = lens_read_bytes_if_enabled(0x6d,(volatile void *)&DAT_0003c12a,1);
  if (iVar1 == 0) {
    if (IO8(0x3c12a) < 0xc) {
      if (IO8(0x3c12a) == 8) {
        IO8(0x3c128) = IO8(0x3c128) & 0x7f;
      }
    }
    else {
      IO8(0x3c127) = IO8(0x3c127) | 0x40;
      lens_read_bytes_if_enabled(0x38,(volatile void *)&DAT_0003c114,1);
    }
    cc_call_subroutine_with_arg_5();
  }
  else {
    if ((IO8(0x3c127) & 0x20) != 0) {
      if ((IO8(0x3c128) & 0x80) == 0) {
        af_safox_write_3cd63();
      }
      else {
        update_state_and_call_handler();
      }
    }
    cc_call_subroutine_with_arg_two();
  }
  lens_check_flag_and_dispatch();
  lens_read_bytes_if_enabled(100,(volatile void *)&DAT_0003c119,2);
  lens_read_bytes_if_enabled(0x39,(volatile void *)&DAT_0003c115,4);
  lens_read_bytes_if_enabled((uint)(0x3a),(uint8_t *)(0x3c11b),(short)(4));
  lens_read_bytes_if_enabled(0x3b,(volatile void *)&DAT_0003c11f,1);
  if ((BITS8(0x3c022).b0 == 0)) {
    lens_read_bytes_if_enabled(0x61,(volatile void *)&DAT_0003c12c,1);
  }
  return;
}

/* @k10d dispatch_on_state_bits @ 0x000e1320
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks a state word and calls one of two handlers based on bits 3-5 of DAT_0003c100.
 * summary:
 *   The function first tests whether the lower 13 bits of DAT_0003c124 equal 8; if not, it
 *   examines bits 3-5 of DAT_0003c100. If those bits are 0x18, it calls
 *   adjust_char_based_on_state; if they are 0x28, it calls remap_key_state_byte. No other
 *   actions are taken.
 * @end */
void lens_dispatch_on_state_bits(void)

{
  if ((IO16(0x3c124) & 0x11ff) != 8) {
    if ((IO8(0x3c100) & 0xf8) == 0x18) {
      adjust_char_based_on_state();
    }
    else if ((IO8(0x3c100) & 0xf8) == 0x28) {
      remap_key_state_byte();
    }
  }
  return;
}

/* @k10d set_flag_based_on_byte @ 0x000e135a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes 2 or 4 to a global byte based on the value of another global byte.
 * summary:
 *   Checks if DAT_0003c129 equals 1. If true, sets _DAT_0003c126 to 2; otherwise, sets it
 *   to 4. No other side effects or callees are present.
 * @end */
void lens_set_flag_based_byte(void)

{
  if (IO8(0x3c129) == '\x01') {
    IO16(0x3c126) = 2;
  }
  else {
    IO16(0x3c126) = 4;
  }
  return;
}

/* @k10d set_state_flag_by_char @ 0x000e1374
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets a small state byte and adjacent flags based on whether a global char is 'w'.
 * summary:
 *   Checks the byte at DAT_0003c129. If it equals 'w', it sets _DAT_0003c126 to 1.
 *   Otherwise, it sets bit 0 of DAT_0003c123, sets _DAT_0003c126 to 2, and sets
 *   DAT_0003c122 to 0x11. No MMIO or complex logic is present.
 * @end */
void lens_set_state_flag_char(void)

{
  if (IO8(0x3c129) == 'w') {
    IO16(0x3c126) = 1;
  }
  else {
    BITS8(0x3c123).b0 = 1;
    IO16(0x3c126) = 2;
    IO8(0x3c122) = 0x11;
  }
  return;
}

/* @k10d clear_32_byte_buffer_000e13f0 @ 0x000e13f0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Zeroes out 32 consecutive bytes starting at DAT_0003c100.
 * summary:
 *   The function iterates 32 times, decrementing a 16-bit counter and writing 0 to each
 *   byte of the buffer at DAT_0003c100. It has no callees and no other side effects. The
 *   role of the buffer at DAT_0003c100 is not determinable from the provided information.
 * @end */
void lens_clear_32_byte_buffer_1(void)

{
  uint uVar1;
  
  uVar1 = 0x20;
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c100)[uVar1] = 0;
  } while (uVar1 != 0);
  return;
}

/* @k10d clear_32_byte_buffer_000e1404 @ 0x000e1404
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Zeroes out a 32-byte region starting at DAT_0003c140.
 * summary:
 *   The function iterates 32 times, writing 0 to each byte of the memory block beginning at
 *   DAT_0003c140. It uses a 16-bit counter initialized to 0x20. No other side effects or
 *   callees are present.
 * @end */
void lens_clear_32_byte_buffer_2(void)

{
  uint uVar1;
  
  uVar1 = 0x20;
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c140)[uVar1] = 0;
  } while (uVar1 != 0);
  return;
}

/* @k10d set_flag_if_byte_equals_8 @ 0x000e1458
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bits 3 and 7 of DAT_0003c10f if DAT_0003c12a equals 8.
 * summary:
 *   Checks if the global byte at 0x0003c12a is 0x08. If true, it ORs the value 0x78 into
 *   the global byte at 0x0003c10f. No other side effects or callees are present.
 * @end */
void lens_set_flag_byte_eq_8(void)

{
  if (IO8(0x3c12a) == '\b') {
    IO8(0x3c10f) = IO8(0x3c10f) | 0x78;
  }
  return;
}

/* @k10d read_bytes_if_enabled @ 0x000e14be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally reads param_3 bytes into param_2 based on a global enable flag and
 *   param_1 range.
 * summary:
 *   Checks bit 5 of DAT_0003c127 and validates param_1 against specific ranges (0x38-0x3b
 *   or 0x65-0x6c) to determine if a read operation should proceed. If enabled, it calls
 *   lens_clear_status_reset_counters, initializes a read via
 *   lens_retry_two_times_status, and loops calling wait_for_flag_and_return_state to
 *   fill the buffer until param_3 bytes are read or a timeout/status flag (DAT_0003c122) is
 *   set. Finally, it calls lens_set_503_b4 and returns the status from DAT_0003c122.
 * @end */
signed char lens_read_bytes_if_enabled(uint param_1,volatile uint8_t *param_2,short param_3)

{
  byte bVar1;
  int iVar2;
  undefined1 uVar3;
  bool bVar4;
  
  bVar4 = false;
  if ((BITS8(0x3c127).b5 != 0)) {
    if ((param_1 < 0x3c) && (0x37 < param_1)) {
      if (((BITS8(0x3c127).b6 != 0)) && ((param_1 != 0x3b || ((BITS8(0x3c114).b2 != 0))))) {
        bVar4 = true;
      }
    }
    else if ((param_1 < 0x65) || (0x6c < param_1)) {
      bVar4 = true;
    }
    else {
      bVar4 = (BITS8(0x3c128).b7 != 0);
    }
  }
  if (bVar4) {
    lens_clear_status_reset_counters();
    iVar2 = lens_retry_two_times_status(param_1 & 0xff);
    if (iVar2 == 0) {
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 | 8;
      do {
        uVar3 = wait_for_flag_and_return_state();
        *param_2 = uVar3;
        param_2 = param_2 + 1;
        param_3 = param_3 + -1;
        if (param_3 == 0) break;
      } while (IO8(0x3c122) == '\0');
      poll_status_flag_and_set_ready();
      if (IO8(0x3c122) != '\0') {
        IO8(0x3c122) = IO8(0x3c122) + '@';
      }
    }
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d clear_status_flags_and_reset_counters @ 0x000e166c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears specific bits in global status registers and resets several counter/flag
 *   variables to zero.
 * summary:
 *   The function performs a series of bitwise AND operations on global variables
 *   (DAT_00000400, bRam00000000) to clear specific bits (0x05 and 0x40 respectively). It
 *   also sets several other global variables (DAT_00000067, DAT_00000420, DAT_00000060) to
 *   0 and initializes DAT_00000063 and DAT_00000062 to specific ae_values. It calls
 *   pa_read_3c012 and update_ram_byte_bits with constant arguments, likely to reset internal
 *   state or hardware registers. The logic involving DAT_00000484 and the stack appears to
 *   be a complex bit-manipulation or state-check sequence that writes a result to
 *   _DAT_0003c014, but the primary observable side effect is the clearing of flags in the
 *   global variables.
 * @end */
void lens_clear_status_reset_counters(void)
{
  if ((IO8(0x484) & 3) == 2) {
    cc_busy_wait_on_mode_flag(0xa5);
  }
  IO32(0x3c014) = companion_read_ps();
  __DI();
  pa_read_3c012(0x10);
  update_ram_byte_bits(0x1f);
  IO8(0x67) = 0;
  IO8(0x63) = 0xb8;
  IO8(0x62) = 0x13;
  IO8(0x60) = 0;
  IO8(0x420) = 0;
  BITS8(0x400).b0 = 0;
  BITS8(0x400).b2 = 0;
  BITS8(0x0).b6 = 0;
}

/* @k10d FUN_000e16d8 @ 0x000e16d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_set_503_b4(void)
{
  lens_set_state_flags_call();
  lens_set_ram_flags_counters();
  if (BITS8(0x3c127).b7) {
    BITS8(0x403).b4 = 0;
    BITS8(0x503).b4 = 1;
  }
  if (IO8(0x3c122) != 0 && IO8(0x3c122) != 0x37) {
    lens_clear_flags_and_reset_state();
  }
  companion_write_ps(IO32(0x3c014));
}

/* @k10d set_state_flags_and_call_handler @ 0x000e171e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets multiple global state flags and calls busy_wait_on_mode_flag with
 *   argument 0x32.
 * summary:
 *   Checks three global conditions (DAT_0003c122, DAT_00000060, DAT_0003c127). If all pass,
 *   it sets bit 6 of bRam00000000, writes specific ae_values to DAT_00000063, DAT_00000062,
 *   DAT_00000060, and DAT_00000420, and sets bit 0 and 1 of DAT_00000400. It conditionally
 *   sets _DAT_00000064 based on DAT_00000484, sets DAT_00000067 to 2, and finally calls
 *   cc_busy_wait_on_mode_flag(0x32).
 * @end */
void lens_set_state_flags_call(void)

{
  byte bVar1;
  
  if (((IO8(0x3c122) != '\0') && (bVar1 = IO8(0x60), (bVar1 & 8) == 0)) &&
     ((BITS8(0x3c127).b5 != 0))) {
    BITS8(0x0).b6 = 1;
    IO8(0x67) = 0;
    IO8(0x63) = 0xb2;
    IO8(0x62) = 0x11;
    IO8(0x60) = 4;
    BITS8(0x400).b0 = 1;
    BITS8(0x400).b1 = 1;
    BITS8(0x400).b2 = 1;
    bVar1 = IO8(0x484);
    if ((bVar1 & 3) == 2) {
      IO16(0x64) = 0x1f;
    }
    else {
      IO16(0x64) = 3;
    }
    IO8(0x420) = 6;
    IO8(0x67) = 2;
    cc_busy_wait_on_mode_flag(0x32);
  }
  return;
}

/* @k10d FUN_000e1798 @ 0x000e1798
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_clear_flags_and_reset_state(void)

{
  clear_bit2_and_bit7_flags();
  clear_flag_bit1_in_global();
  lens_read_3c008();
  lens_reset_state_block(3);
  return;
}

/* @k10d retry_two_times_and_return_status @ 0x000e17b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Attempts an operation up to two times, setting a failure flag if both attempts fail,
 *   and returns a status byte.
 * summary:
 *   The function stores param_1 into DAT_0003c121 and clears bits in bRam00000000. It
 *   enters a loop that runs at most twice, calling update_state_and_wait_flag(param_1) and
 *   checking DAT_0003c122 for a non-zero result. If the loop exhausts its retries (sVar2 ==
 *   0), it sets bit 3 of DAT_0003c123; otherwise it clears it. Finally, it adjusts
 *   DAT_0003c122 based on param_1 and the result of poll_status_flag_and_set_ready before
 *   returning it.
 * @end */
signed char lens_retry_two_times_status(uint param_1)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  
  IO8(0x3c121) = (undefined1)param_1;
  BITS8(0x0).b1 = 1;
  BITS8(0x0).b3 = 0;
  sVar3 = 2;
  do {
    IO8(0x420) = 0;
    BITS8(0x400).b2 = 0;
    BITS8(0x0).b1 = 0;
    cc_busy_wait_on_mode_flag(0x50);
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 2;
    IO8(0x420) = 2;
    IO8(0x3c122) = '\0';
    update_state_and_wait_flag(param_1);
    sVar3 = sVar3 + -1;
    if (IO8(0x3c122) == '\0') break;
  } while (sVar3 != 0);
  if (sVar3 == 0) {
    BITS8(0x3c123).b3 = 1;
  }
  else {
    BITS8(0x3c123).b3 = 0;
  }
  if (param_1 < 0xf0) {
    iVar2 = poll_status_flag_and_set_ready();
    if (iVar2 != 0) {
      if ((IO8(0x3c122) == '\x04') && ((param_1 == 0x6d || (param_1 == 0xef)))) {
        IO8(0x3c122) = '\a';
      }
      IO8(0x3c122) = IO8(0x3c122) + '0';
    }
  }
  else if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + '0';
  }
  return IO8(0x3c122);
}
