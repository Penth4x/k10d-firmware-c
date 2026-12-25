/* lens_ops_5.c - Companion Lens Operations Part 5 (0xe1870..0xe2102)
 * Consolidated from 26 single-function .c files.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d read_bytes_until_flag @ 0x000e1870
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Reads bytes from wait_for_flag_and_return_state into a buffer until a count is met or a
 *   flag is set, then adjusts a global counter.
 * summary:
 *   Sets bit 3 of bRam00000000. Loops calling wait_for_flag_and_return_state to fill
 *   param_1 for param_2 iterations, breaking early if DAT_0003c122 is non-zero. Calls
 *   poll_status_flag_and_set_ready or busy_wait_on_mode_flag based on DAT_0003c128 and
 *   DAT_0003c121. Finally increments DAT_0003c122 by 0x40 if non-zero and returns it.
 * @end */
signed char __attribute__((noipa)) read_bytes_until_flag(uint8_t *param_1,short param_2)

{
  byte bVar1;
  undefined1 uVar2;
  
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 8;
  do {
    uVar2 = wait_for_flag_and_return_state();
    *param_1 = uVar2;
    param_1 = param_1 + 1;
    param_2 = param_2 + -1;
    if (param_2 == 0) break;
  } while (IO8(0x3c122) == '\0');
  if (((BITS8(0x3c128).b7 == 0)) || (IO8(0x3c121) < 0xf0)) {
    poll_status_flag_and_set_ready();
  }
  else {
    cc_busy_wait_on_mode_flag(0x500);
  }
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + '@';
  }
  return IO8(0x3c122);
}

/* @k10d iterate_byte_array_with_callback @ 0x000e18d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Iterates over a byte array, calling a callback on each element until a termination
 *   condition is met.
 * summary:
 *   The function loops through the memory pointed to by param_1 for param_2 iterations,
 *   calling update_state_and_wait_flag on each byte. It checks DAT_0003c122 to break the
 *   loop early. After the loop, it calls either poll_status_flag_and_set_ready or
 *   busy_wait_on_mode_flag based on flags in DAT_0003c128 and DAT_0003c121. Finally, it
 *   modifies DAT_0003c122 if non-zero and returns it.
 * @end */
signed char __attribute__((noipa)) iterate_byte_array_with_callback(uint8_t *param_1,short param_2)

{
  byte bVar1;
  
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    cc_busy_wait_on_mode_flag(0x24);
  }
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  do {
    update_state_and_wait_flag(*param_1);
    param_1 = param_1 + 1;
    param_2 = param_2 + -1;
    if (param_2 == 0) break;
  } while (IO8(0x3c122) == '\0');
  if (((BITS8(0x3c128).b7 == 0)) || (IO8(0x3c121) < 0xf0)) {
    poll_status_flag_and_set_ready();
  }
  else {
    cc_busy_wait_on_mode_flag(0x500);
  }
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + 'P';
  }
  return IO8(0x3c122);
}

/* @k10d iterate_byte_sequence @ 0x000e194a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes a sequence of bytes from param_1 by calling update_state_and_wait_flag in a
 *   loop until a termination condition is met.
 * summary:
 *   The function first checks global state flags (DAT_0003c121, DAT_00000484) and
 *   conditionally calls busy_wait_on_mode_flag or sets a bit in DAT_00000060. It then
 *   clears bit 1 of bRam00000000. It determines a loop count based on DAT_0003c128 and a
 *   lookup table, then iterates, passing each byte of param_1 to
 *   update_state_and_wait_flag. The loop continues while DAT_0003c122 is zero. Finally, it
 *   increments DAT_0003c122 by 0x50 ('P') if non-zero and returns it.
 * @end */
signed char __attribute__((noipa)) iterate_byte_sequence(uint param_1)

{
  byte bVar1;
  ushort uVar2;
  
  if (IO8(0x3c121) == 0x6e) {
    bVar1 = IO8(0x484);
    if ((bVar1 & 3) == 2) {
      cc_busy_wait_on_mode_flag(0x24);
    }
  }
  else {
    bVar1 = IO8(0x60);
    IO8(0x60) = bVar1 | 4;
  }
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  if ((BITS8(0x3c128).b7 == 0)) {
    uVar2 = 1;
  }
  else {
    uVar2 = (ushort)(byte)((uint8_t *)&DAT_000fc570)[IO8(0x3c121) & 0xf];
  }
  do {
    update_state_and_wait_flag(param_1 & 0xff);
    param_1 = param_1 >> 8 & 0xffff;
    uVar2 = uVar2 - 1;
    if (uVar2 == 0) break;
  } while (IO8(0x3c122) == '\0');
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + 'P';
  }
  return IO8(0x3c122);
}

/* @k10d wait_for_flag_and_return_state @ 0x000e19d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets a control byte, waits for specific bits in DAT_00000060 and DAT_00000057, then
 *   returns DAT_00000061.
 * summary:
 *   The function initializes DAT_00000062 to 0x13 and calls wait_if_flag_is_two. It then
 *   enters a busy-wait loop until bit 3 of DAT_00000060 is set, clears DAT_00000061, and
 *   calls set_two_byte_state_pair_000d5828. It waits again until bit 4 of DAT_00000060 or
 *   bit 2 of DAT_00000057 is set, sets DAT_0003c122 to 3, updates DAT_00000062 to 0x10, and
 *   returns the value of DAT_00000061.
 * @end */
uint8_t __attribute__((noipa)) wait_for_flag_and_return_state(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  IO8(0x62) = 0x13;
  cc_wait_if_flag_is_two();
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x61) = 0;
  cc_set_two_byte_state_pair();
  bVar1 = IO8(0x60);
  do {
    if ((bVar1 & 0x10) != 0) {
LAB_000e1a22:
      cc_wait_if_flag_is_two();
      IO8(0x62) = 0x10;
      uVar2 = IO8(0x61);
      return uVar2;
    }
    bVar1 = IO8(0x57);
    if ((bVar1 & 4) != 0) {
      IO8(0x3c122) = 3;
      goto LAB_000e1a22;
    }
    bVar1 = IO8(0x60);
  } while( true );
}

/* @k10d update_state_and_wait_flag @ 0x000e1a34
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates two global state variables and waits for a flag bit to be set.
 * summary:
 *   The function modifies the global variables at 0x62 and 0x61, storing param_1 into the
 *   low byte of 0x61. It calls wait_if_flag_is_two and set_two_byte_state_pair_000d5828. It
 *   then enters a loop waiting for bit 2 of DAT_00000057 to be set, or checks bit 4 of
 *   DAT_00000060. Finally, it sets DAT_0003c122 to 3 and updates DAT_00000062 before
 *   calling wait_if_flag_is_two again.
 * @end */
void __attribute__((noipa)) update_state_and_wait_flag(uint8_t param_1)

{
  byte bVar1;
  
  IO8(0x62) = 0x13;
  cc_wait_if_flag_is_two();
  IO8(0x3c215) = IO8(0x61);
  IO8(0x61) = param_1;
  cc_set_two_byte_state_pair();
  bVar1 = IO8(0x60);
  do {
    if ((bVar1 & 0x10) != 0) {
LAB_000e1a7c:
      cc_wait_if_flag_is_two();
      IO8(0x62) = 0x10;
      return;
    }
    bVar1 = IO8(0x57);
    if ((bVar1 & 4) != 0) {
      IO8(0x3c122) = 3;
      goto LAB_000e1a7c;
    }
    bVar1 = IO8(0x60);
  } while( true );
}

/* @k10d poll_status_flag_and_set_ready @ 0x000e1a8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls a status byte until bit 2 is set or a timeout flag is raised, then sets a ready
 *   flag.
 * summary:
 *   Checks if DAT_0003c122 is zero; if so, sets bit 3 of bRam00000000, calls
 *   set_two_byte_state_pair_000d5828, and enters a polling loop waiting for bit 2 of
 *   DAT_00000057 to be set or bit 0 of bRam00000000 to change. If the status bit is set, it
 *   updates DAT_0003c122 to 4. Returns the value of DAT_0003c122.
 * @end */
signed char __attribute__((noipa)) poll_status_flag_and_set_ready(void)

{
  byte bVar1;
  
  if (IO8(0x3c122) == '\0') {
    BITS8(0x0).b3 = 1;
    cc_set_two_byte_state_pair();
    bVar1 = IO8(0x0);
    if ((bVar1 & 1) == 0) {
      bVar1 = IO8(0x57);
      while (((bVar1 & 4) == 0 && (bVar1 = IO8(0x0), (bVar1 & 1) == 0))) {
        bVar1 = IO8(0x57);
      }
    }
    bVar1 = IO8(0x0);
    if ((bVar1 & 1) != 0) {
      bVar1 = IO8(0x57);
      while (((bVar1 & 4) == 0 && (bVar1 = IO8(0x0), (bVar1 & 1) != 0))) {
        bVar1 = IO8(0x57);
      }
    }
    bVar1 = IO8(0x0);
    if ((bVar1 & 1) == 0) {
      bVar1 = IO8(0x57);
      while (((bVar1 & 4) == 0 && (bVar1 = IO8(0x0), (bVar1 & 1) == 0))) {
        bVar1 = IO8(0x57);
      }
    }
    bVar1 = IO8(0x57);
    if ((bVar1 & 4) != 0) {
      IO8(0x3c122) = '\x04';
    }
  }
  return IO8(0x3c122);
}

/* @k10d update_status_byte_and_send_000e1af0 @ 0x000e1af0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally sets or clears bits 4, 5, and 6 of DAT_0003c130 based on other status
 *   flags, then sends the byte via send_two_byte_command_with_payload.
 * summary:
 *   The function checks a combination of flags in DAT_0003c126, DAT_0003c143, and
 *   DAT_00000008. If the condition is met, it modifies bits 0x10, 0x20, and 0x40 of
 *   DAT_0003c130 based on the state of DAT_0003c193, DAT_0003c021, DAT_0003c030, and
 *   DAT_0003ce00. Finally, it calls send_two_byte_command_with_payload with parameters
 *   0x89, 0x26, a pointer to DAT_0003c130, and 1, suggesting it transmits the updated
 *   status byte.
 * @end */
void __attribute__((noipa)) lens_set_3c130_b4_1(void)

{
  byte bVar1;
  
  if ((((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) ||
     (bVar1 = IO8(0x8), (bVar1 & 2) != 0)) {
    if (((BITS8(0x3c193).b7 == 0)) && ((BITS8(0x3c021).b1 == 0))) {
      BITS8(0x3c130).b4 = 0;
    }
    else {
      BITS8(0x3c130).b4 = 1;
    }
    if ((BITS8(0x3c030).b0 == 0)) {
      BITS8(0x3c130).b5 = 1;
    }
    else {
      BITS8(0x3c130).b5 = 0;
    }
    if ((BITS8(0x3ce00).b6 == 0)) {
      BITS8(0x3c130).b6 = 0;
    }
    else {
      BITS8(0x3c130).b6 = 1;
    }
  }
  send_two_byte_command_with_payload(0x89,0x26,(volatile void *)&DAT_0003c130,1);
  return;
}

/* @k10d update_status_byte_and_send_000e1b62 @ 0x000e1b62
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally sets or clears bits 4, 5, and 6 of a status byte based on other flags,
 *   then sends it via a helper function.
 * summary:
 *   The function checks bit 7 of DAT_0003c127. If set, it modifies bits 4, 5, and 6 of
 *   DAT_0003c130 based on the state of DAT_0003c193, DAT_0003c021, DAT_0003c030, and
 *   DAT_0003ce00. It then calls check_key_and_dispatch with arguments 0xb0 and the updated
 *   value of DAT_0003c130. The specific meaning of the DAT globals and the helper function
 *   is unknown.
 * @end */
void __attribute__((noipa)) lens_set_3c130_b4_2(void)

{
  if ((BITS8(0x3c127).b7 != 0)) {
    if (((BITS8(0x3c193).b7 == 0)) && ((BITS8(0x3c021).b1 == 0))) {
      BITS8(0x3c130).b4 = 0;
    }
    else {
      BITS8(0x3c130).b4 = 1;
    }
    if ((BITS8(0x3c030).b0 == 0)) {
      BITS8(0x3c130).b5 = 1;
    }
    else {
      BITS8(0x3c130).b5 = 0;
    }
    if ((BITS8(0x3ce00).b6 == 0)) {
      BITS8(0x3c130).b6 = 0;
    }
    else {
      BITS8(0x3c130).b6 = 1;
    }
  }
  check_key_and_dispatch(0xb0,IO8(0x3c130));
  return;
}

/* @k10d process_state_transition_000e1c04 @ 0x000e1c04
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates a state counter and toggles control flags based on status bits and helper
 *   function results.
 * summary:
 *   The function checks bit 6 of DAT_0003c114 and, if set, calls clear_bit7_and_call_helper
 *   and wait_for_flag_with_timeout_000e22da, setting DAT_0003c122 to 2 on success. It then
 *   conditionally calls wait_for_flag_bits and poll_flag_and_set_state with argument 100,
 *   modifying flags in DAT_00000403, DAT_00000503, and DAT_00000003. Finally, it increments
 *   DAT_0003c122 if non-zero and calls lens_handler_0e1798, returning the updated value of
 *   DAT_0003c122.
 * @end */
signed char __attribute__((noipa)) lens_write_3c122_1(void)

{
  byte bVar1;
  int iVar2;
  
  if ((BITS8(0x3c114).b6 != 0)) {
    afs_clear_bit7_and_call_helper();
    iVar2 = lens_set_8_b1();
    if (iVar2 == 0) {
      IO8(0x3c122) = '\x02';
    }
  }
  if ((IO8(0x3c122) == '\0') && (iVar2 = wait_for_flag_bits(100), iVar2 == 0)) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 0x10;
    bVar1 = IO8(0x403);
    IO8(0x403) = bVar1 | 0x10;
    bVar1 = IO8(0x503);
    IO8(0x503) = bVar1 & 0xef;
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 & 0xef;
    iVar2 = poll_flag_and_set_state(100);
    if (iVar2 == 0) {
      bVar1 = IO8(0x3);
      IO8(0x3) = bVar1 | 0x10;
      poll_flag_and_set_status(5);
    }
    bVar1 = IO8(0x403);
    IO8(0x403) = bVar1 & 0xef;
    bVar1 = IO8(0x503);
    IO8(0x503) = bVar1 | 0x10;
  }
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + ' ';
    lens_clear_flags_and_reset_state();
  }
  return IO8(0x3c122);
}

/* @k10d wait_for_flag_bits @ 0x000e1c70
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Polls DAT_00000003 until bits 4 and 7 are set, returning early if DAT_00000057 bit 2 is
 *   set.
 * summary:
 *   Calls store_scaled_value_and_flag once, then loops checking DAT_00000003 for bits 0x10
 *   and 0x80. If DAT_00000057 has bit 2 set during the wait, it sets DAT_0003c122 to 1 and
 *   returns 1. Otherwise returns the current value of DAT_0003c122 after the flags are set.
 * @end */
uint8_t __attribute__((noipa)) wait_for_flag_bits(uint32_t param_x0)

{
  cc_store_scaled_value_and_flag(param_x0);   /* stock: r4 = param_x0, unchanged */
  while (((DAT_00000003 & 0x10) == 0 || ((DAT_00000003 & 0x80) == 0))) {
    if ((DAT_00000057 & 4) != 0) {
      DAT_0003c122 = 1;
      return 1;
    }
  }
  return DAT_0003c122;
}

/* @k10d poll_flag_and_set_state @ 0x000e1cac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calls an initialization routine, then polls two global flags in a loop until a
 *   condition is met, returning a state value.
 * summary:
 *   The function first calls store_scaled_value_and_flag. It then enters a do-while loop
 *   that checks bit 7 of DAT_00000003 and bit 2 of DAT_00000057. If bit 7 of DAT_00000003
 *   is clear, it returns the current value of DAT_0003c122. Otherwise, it waits until bit 2
 *   of DAT_00000057 is set, then sets DAT_0003c122 to 5 and returns 5. The specific roles
 *   of the global variables are not determinable from the pseudocode alone.
 * @end */
uint8_t __attribute__((noipa)) poll_flag_and_set_state(uint32_t param_x0)

{
  cc_store_scaled_value_and_flag(param_x0);   /* stock: r4 = param_x0, unchanged */
  do {
    if ((DAT_00000003 & 0x80) == 0) {
      return DAT_0003c122;
    }
  } while ((DAT_00000057 & 4) == 0);
  DAT_0003c122 = 5;
  return 5;
}

/* @k10d poll_flag_and_set_status @ 0x000e1ce0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calls an initialization routine, then polls two global flags in a loop until a
 *   condition is met, returning a status value.
 * summary:
 *   The function first calls store_scaled_value_and_flag. It then enters a do-while loop
 *   that checks bit 7 of DAT_00000003; if set, it returns the current value of
 *   DAT_0003c122. The loop continues until bit 2 of DAT_00000057 is set. Upon exiting the
 *   loop, it sets DAT_0003c122 to 6 and returns 6. The specific hardware or logical meaning
 *   of the flags and status value is not determinable from the pseudocode alone.
 * @end */
uint8_t __attribute__((noipa)) poll_flag_and_set_status(uint32_t param_x0)

{
  cc_store_scaled_value_and_flag(param_x0);   /* stock: r4 = param_x0, unchanged */
  do {
    if ((DAT_00000003 & 0x80) != 0) {
      return DAT_0003c122;
    }
  } while ((DAT_00000057 & 4) == 0);
  DAT_0003c122 = 6;
  return 6;
}

/* @k10d wait_for_flag_and_set_state_000e1d14 @ 0x000e1d14
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls two global flags and returns a state value, setting it to 8 if both conditions
 *   are met.
 * summary:
 *   Calls compute_index_from_mode, then enters a loop checking bit 4 of DAT_00000003 and
 *   bit 2 of DAT_00000057. If bit 4 of DAT_00000003 is clear, it immediately returns the
 *   current value of DAT_0003c122. Otherwise, it waits until bit 2 of DAT_00000057 is set,
 *   then sets DAT_0003c122 to 8 and returns 8. The specific meaning of the flags and state
 *   value is not determinable from the pseudocode alone.
 * @end */
uint8_t __attribute__((noipa)) lens_write_3c122_2(uint32_t param_x0)

{
  byte bVar1;
  
  cc_compute_index_from_mode(param_x0);
  bVar1 = IO8(0x3);
  while( true ) {
    if ((bVar1 & 0x10) == 0) {
      return IO8(0x3c122);
    }
    bVar1 = IO8(0x57);
    if ((bVar1 & 4) != 0) break;
    bVar1 = IO8(0x3);
  }
  IO8(0x3c122) = 8;
  return 8;
}

/* @k10d wait_for_flag_and_set_state_000e1d48 @ 0x000e1d48
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls two global flags in a loop and returns a state value (9) once both conditions are
 *   met.
 * summary:
 *   Calls store_scaled_value_and_flag once, then enters a do-while loop. It exits early if
 *   bit 4 of DAT_00000003 is set, returning the current value of DAT_0003c122. Otherwise,
 *   it waits until bit 2 of DAT_00000057 is set, then sets DAT_0003c122 to 9 and returns 9.
 *   The specific hardware or logical meaning of these flags is not determinable from the
 *   pseudocode.
 * @end */
uint8_t __attribute__((noipa)) lens_poll_flags_and_return_state(uint32_t param_x0)

{
  cc_store_scaled_value_and_flag(param_x0);   /* stock: r4 = param_x0, unchanged */
  do {
    if ((DAT_00000003 & 0x10) != 0) {
      return DAT_0003c122;
    }
  } while ((DAT_00000057 & 4) == 0);
  DAT_0003c122 = 9;
  return 9;
}

/* @k10d check_bit_and_set_flag @ 0x000e1d7c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Tests bit 7 of DAT_0003c127 and conditionally sets DAT_0003c122 to 0x11 based on
 *   results from lens_subtract_popcount.
 * summary:
 *   The function checks if bit 7 of DAT_0003c127 is set. If so, it calls
 *   empty_stub_000e1dd8, set_two_byte_state_pair_000d5828, and
 *   lens_fill_buffer_repeated_byte with arguments derived from DAT_0003c100. It then calls
 *   lens_subtract_popcount twice with different parameters (DAT_0003c100 >> 3 and DAT_0003c10f &
 *   7). If either call returns non-zero, DAT_0003c122 is set to 0x11. Finally, FUN_000e1dda
 *   is called and DAT_0003c122 is returned.
 * @end */
uint8_t __attribute__((noipa)) check_bit_and_set_flag(void)

{
  int iVar1;
  
  if ((BITS8(0x3c127).b7 != 0)) {
    lens_empty_stub_1();
    cc_set_two_byte_state_pair();
    lens_fill_buffer_repeated_byte((volatile void *)&DAT_0003c100,0x20);
    iVar1 = lens_subtract_popcount(IO8(0x3c100) >> 3,2);
    if ((iVar1 != 0) || (iVar1 = lens_subtract_popcount(IO8(0x3c10f) & 7,2), iVar1 != 0)) {
      IO8(0x3c122) = 0x11;
    }
    lens_read_3c122();
  }
  return IO8(0x3c122);
}

/* @k10d empty_stub_000e1dd8 @ 0x000e1dd8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It performs no memory
 *   accesses, calls no other functions, and modifies no state. It is called from
 *   0x000e1d7c.
 * @end */
void __attribute__((noipa)) lens_empty_stub_1(void)

{
  return;
}

/* @k10d FUN_000e1dda @ 0x000e1dda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noipa)) lens_read_3c122(void)
{
  lens_set_ram_flags_counters();
  write_masked_field_and_call_two_routines(0x17, 0xf0);
  if (IO8(0x3c122) != 0) {
    lens_clear_flags_and_reset_state();
  }
  companion_write_ps(IO32(0x3c014));
}

/* @k10d check_key_enabled_and_dispatch @ 0x000e1e08
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks if a key code is enabled based on global flags and calls a dispatch sequence if
 *   so.
 * summary:
 *   The function validates the input parameter against a range (0xd3-0xdc) and specific bit
 *   flags in DAT_0003c127 and DAT_0003c128. If the key is considered active, it calls
 *   empty_stub_000e2100, FUN_000e2102 with the masked key code, and lens_set_503_b4. It
 *   returns the value of DAT_0003c122.
 * @end */
uint8_t __attribute__((noipa)) check_key_enabled_and_dispatch(uint param_1)

{
  bool bVar1;
  
  bVar1 = false;
  if ((BITS8(0x3c127).b7 != 0)) {
    if (((param_1 >= 0xd3) && (param_1 < 0xd5))) {
      bVar1 = (BITS8(0x3c128).b4 != 0);
    }
    else if (((param_1 >= 0xd5) && (param_1 < 0xda))) {
      bVar1 = (BITS8(0x3c128).b6 != 0);
    }
    else if ((param_1 < 0xd3) || (0xdc < param_1) || (BITS8(0x3c128).b7 != 0)) {
      bVar1 = true;
    }
  }
  if (bVar1) {
    lens_empty_stub_2();
    lens_set_0_b3_1(param_1 & 0xff);
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d dispatch_key_event @ 0x000e1e6c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Validates a key code against feature flags and routes it to a handler if enabled.
 * summary:
 *   Checks if key code param_1 is in the valid range (0x74-0x7a) and respects feature flags
 *   in DAT_0003c127/128. If valid, calls empty_stub_000e2100, looks up a handler via
 *   FUN_000e2102, and executes it with param_2 if found. Returns the value of DAT_0003c122.
 * @end */
uint8_t __attribute__((noipa)) dispatch_key_event(uint param_1,uint32_t param_2)

{
  int iVar1;
  bool bVar2;
  
  bVar2 = false;
  if ((BITS8(0x3c127).b7 != 0)) {
    if (((param_1 >= 0x74) && (param_1 < 0x78))) {
      bVar2 = (BITS8(0x3c128).b6 != 0);
    }
    else if ((param_1 < 0x74) || (0x7a < param_1) || (BITS8(0x3c128).b7 != 0)) {
      bVar2 = true;
    }
  }
  if (bVar2) {
    lens_empty_stub_2();
    iVar1 = lens_set_0_b3_1(param_1 & 0xff);
    if (iVar1 == 0) {
      increment_counter_and_flag((uint8_t *)(param_2));
    }
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d check_and_wait_for_byte @ 0x000e1ecc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a byte against a bitmask and waits for a flag to clear while calling a helper.
 * summary:
 *   The function first checks if param_1 is within a specific range (0x74-0x7a) or if
 *   certain bits in DAT_0003c127 and DAT_0003c128 are set. If the check passes, it calls
 *   empty_stub_000e2100 and FUN_000e2102, then enters a loop that calls
 *   increment_counter_and_flag with an incrementing parameter until param_3 is zero or
 *   DAT_0003c122 is non-zero. Finally, it calls lens_set_503_b4 and returns the value of
 *   DAT_0003c122.
 * @end */
signed char __attribute__((noipa)) check_and_wait_for_byte(uint param_1,int param_2,uint param_3)

{
  bool bVar1;
  
  bVar1 = false;
  if ((BITS8(0x3c127).b7 != 0)) {
    if (((param_1 >= 0x74) && (param_1 < 0x78))) {
      bVar1 = (BITS8(0x3c128).b6 != 0);
    }
    else if ((param_1 < 0x74) || (0x7a < param_1) || (BITS8(0x3c128).b7 != 0)) {
      bVar1 = true;
    }
  }
  if (bVar1) {
    lens_empty_stub_2();
    lens_set_0_b3_1(param_1 & 0xff);
    while ((param_3 != 0 && (IO8(0x3c122) == '\0'))) {
      increment_counter_and_flag((uint8_t *)(param_2));
      param_2 = param_2 + 1;
      param_3 = param_3 - 1 & 0xffff;
    }
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d check_key_and_dispatch @ 0x000e1f48
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Validates a key code against enabled key masks and dispatches it if valid.
 * summary:
 *   Checks if the key code (param_1) is within valid ranges (0xb3-0xba or 0xb9-0xb8) and if
 *   specific bits in DAT_0003c127/DAT_0003c128 are set. If valid, it calls
 *   empty_stub_000e2100, FUN_000e2102 with the key code, and conditionally FUN_000e2196
 *   with param_2, then calls lens_set_503_b4. Returns DAT_0003c122.
 * @end */
uint8_t __attribute__((noipa)) check_key_and_dispatch(uint param_1,uint32_t param_2)

{
  int iVar1;
  bool bVar2;
  
  bVar2 = false;
  if ((BITS8(0x3c127).b7 != 0)) {
    if (((param_1 >= 0xb3) && (param_1 < 0xb9))) {
      bVar2 = (BITS8(0x3c128).b6 != 0);
    }
    else if ((param_1 < 0xb3) || (0xba < param_1) || (BITS8(0x3c128).b7 != 0)) {
      bVar2 = true;
    }
  }
  if (bVar2) {
    lens_empty_stub_2();
    iVar1 = lens_set_0_b3_1(param_1 & 0xff);
    if (iVar1 == 0) {
      lens_set_0_b3_2(param_2);
    }
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d transmit_bytes_if_enabled @ 0x000e1fac
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Checks a global enable flag and parameter range, then sends a byte array via a helper
 *   function if conditions are met.
 * summary:
 *   The function first validates param_1 against specific ranges (0xb3-0xba, 0xb9, etc.)
 *   and checks bits in DAT_0003c127 and DAT_0003c128. If the validation passes, it calls
 *   empty_stub_000e2100 and FUN_000e2102, then iterates through param_2 (a byte array)
 *   calling FUN_000e2196 for each byte until param_3 is exhausted or DAT_0003c122 becomes
 *   non-zero. Finally, it calls lens_set_503_b4 and returns the value of DAT_0003c122.
 * @end */
signed char __attribute__((noipa)) transmit_bytes_if_enabled(uint param_1,volatile uint8_t *param_2,uint param_3)

{
  bool bVar1;
  
  bVar1 = false;
  if ((BITS8(0x3c127).b7 != 0)) {
    if (((param_1 >= 0xb3) && (param_1 < 0xb9))) {
      bVar1 = (BITS8(0x3c128).b6 != 0);
    }
    else if ((param_1 < 0xb3) || (0xba < param_1) || (BITS8(0x3c128).b7 != 0)) {
      bVar1 = true;
    }
  }
  if (bVar1) {
    lens_empty_stub_2();
    lens_set_0_b3_1(param_1 & 0xff);
    while ((param_3 != 0 && (IO8(0x3c122) == '\0'))) {
      lens_set_0_b3_2(*param_2);
      param_2 = param_2 + 1;
      param_3 = param_3 - 1 & 0xffff;
    }
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d send_two_byte_and_word_sequence @ 0x000e2028
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally transmits a 16-bit value and an integer via two helper functions,
 *   aborting if a status flag is set.
 * summary:
 *   Checks bit 7 of DAT_0003c127; if set, calls empty_stub_000e2100 and FUN_000e2102 with
 *   param_1. Then loops twice, calling FUN_000e2196 with successive bytes of param_2, and
 *   twice calling increment_counter_and_flag with param_3 and param_3+1, breaking early if
 *   DAT_0003c122 is non-zero. Finally calls lens_set_503_b4 and returns DAT_0003c122.
 * @end */
signed char __attribute__((noipa)) send_two_byte_and_word_sequence(uint8_t param_1,uint param_2,int param_3)

{
  short sVar1;
  
  if ((BITS8(0x3c127).b7 != 0)) {
    lens_empty_stub_2();
    lens_set_0_b3_1(param_1);
    sVar1 = 2;
    do {
      if (IO8(0x3c122) != '\0') break;
      lens_set_0_b3_2(param_2 & 0xff);
      param_2 = param_2 >> 8 & 0xffff;
      sVar1 = sVar1 + -1;
    } while (sVar1 != 0);
    sVar1 = 2;
    do {
      if (IO8(0x3c122) != '\0') break;
      increment_counter_and_flag((uint8_t *)(param_3));
      param_3 = param_3 + 1;
      sVar1 = sVar1 + -1;
    } while (sVar1 != 0);
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d send_two_bytes_if_flag_set @ 0x000e2094
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Conditionally transmits two bytes (from param_2 and param_3) via FUN_000e2196 when
 *   DAT_0003c127 bit 7 is set.
 * summary:
 *   Checks bit 7 of DAT_0003c127; if set, calls empty_stub_000e2100 and
 *   lens_set_0_b3_1(param_1), then loops up to twice sending the low byte of param_2 and the
 *   first byte of param_3 through FUN_000e2196, breaking early if DAT_0003c122 becomes non-
 *   zero. Finally calls lens_set_503_b4 and returns DAT_0003c122. The role of the DAT globals
 *   and callees is not independently verified.
 * @end */
signed char __attribute__((noipa)) send_two_bytes_if_flag_set(uint8_t param_1,uint param_2,volatile uint8_t *param_3)

{
  short sVar1;
  
  if ((BITS8(0x3c127).b7 != 0)) {
    lens_empty_stub_2();
    lens_set_0_b3_1(param_1);
    sVar1 = 2;
    do {
      if (IO8(0x3c122) != '\0') break;
      lens_set_0_b3_2(param_2 & 0xff);
      param_2 = param_2 >> 8 & 0xffff;
      sVar1 = sVar1 + -1;
    } while (sVar1 != 0);
    sVar1 = 2;
    do {
      if (IO8(0x3c122) != '\0') break;
      lens_set_0_b3_2(*param_3);
      param_3 = param_3 + 1;
      sVar1 = sVar1 + -1;
    } while (sVar1 != 0);
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d empty_stub_000e2100 @ 0x000e2100
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function body contains only a return statement. It performs no memory accesses,
 *   calls no other functions, and modifies no registers or flags. It is called by seven
 *   other functions in the 0x000e1e00-0x000e2100 range, but its role cannot be determined
 *   from the empty body alone.
 * @end */
void __attribute__((noipa)) lens_empty_stub_2(void)

{
  return;
}

/* @k10d FUN_000e2102 @ 0x000e2102
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
signed char __attribute__((noipa)) lens_set_0_b3_1(uint32_t param_1)

{
  byte bVar1;
  int iVar2;
  
  IO8(0x3c121) = (undefined1)param_1;
  BITS8(0x0).b3 = 0;
  BITS8(0x3).b4 = 0;
  iVar2 = poll_flag_and_set_state(0x32);
  if (iVar2 == 0) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 0x10;
    wait_and_write_byte_000e0fec(param_1);
    poll_flag_and_set_status(5);
  }
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + '0';
  }
  return IO8(0x3c122);
}
