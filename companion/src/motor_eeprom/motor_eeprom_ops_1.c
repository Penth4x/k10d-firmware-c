/* motor_eeprom_ops_1.c - Companion Motor/EEPROM Operations Part 1 (0xe9036..0xe9ca4)
 * Consolidated from 23 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'motor'/'eeprom' only in module prefix, functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d clear_sixteen_byte_block @ 0x000e9036
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets sixteen consecutive bytes at 0x9c-0xab to zero.
 * summary:
 *   The function performs a simple memset-like operation on a 16-byte region in low memory
 *   (0x9c-0xab). It has no arguments and no return value. No callees are invoked, and the
 *   specific role of this memory block is not determinable from the pseudocode alone.
 * @end */
void clear_sixteen_byte_block(void)

{
  IO8(0x9c) = 0;
  IO8(0x9d) = 0;
  IO8(0x9e) = 0;
  IO8(0x9f) = 0;
  IO8(0xa0) = 0;
  IO8(0xa1) = 0;
  IO8(0xa2) = 0;
  IO8(0xa3) = 0;
  IO8(0xa4) = 0;
  IO8(0xa5) = 0;
  IO8(0xa6) = 0;
  IO8(0xa7) = 0;
  IO8(0xa8) = 0;
  IO8(0xa9) = 0;
  IO8(0xaa) = 0;
  IO8(0xab) = 0;
  return;
}

/* @k10d clear_sixteen_byte_buffer @ 0x000e9098
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets sixteen consecutive bytes at 0x9c-0xab to 0xff.
 * summary:
 *   The function writes the value 0xff to sixteen consecutive memory locations starting at
 *   0x9c. It has no arguments and no return value. The specific role of this memory region
 *   is not determinable from the provided pseudocode.
 * @end */
void clear_sixteen_byte_buffer(void)

{
  IO8(0x9c) = 0xff;
  IO8(0x9d) = 0xff;
  IO8(0x9e) = 0xff;
  IO8(0x9f) = 0xff;
  IO8(0xa0) = 0xff;
  IO8(0xa1) = 0xff;
  IO8(0xa2) = 0xff;
  IO8(0xa3) = 0xff;
  IO8(0xa4) = 0xff;
  IO8(0xa5) = 0xff;
  IO8(0xa6) = 0xff;
  IO8(0xa7) = 0xff;
  IO8(0xa8) = 0xff;
  IO8(0xa9) = 0xff;
  IO8(0xaa) = 0xff;
  IO8(0xab) = 0xff;
  return;
}

/* @k10d fill_sixteen_bytes_with_0xf0 @ 0x000e90fa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes the constant 0xf0 to sixteen consecutive bytes starting at DAT_0000009c.
 * summary:
 *   The function performs a simple store loop, setting DAT_0000009c through DAT_000000ab to
 *   0xf0. It has no parameters, no return value, and no callees. The role of the
 *   DAT_0000009c block is not determinable from this code alone.
 * @end */
void fill_sixteen_bytes_with_0xf0(void)

{
  IO8(0x9c) = 0xf0;
  IO8(0x9d) = 0xf0;
  IO8(0x9e) = 0xf0;
  IO8(0x9f) = 0xf0;
  IO8(0xa0) = 0xf0;
  IO8(0xa1) = 0xf0;
  IO8(0xa2) = 0xf0;
  IO8(0xa3) = 0xf0;
  IO8(0xa4) = 0xf0;
  IO8(0xa5) = 0xf0;
  IO8(0xa6) = 0xf0;
  IO8(0xa7) = 0xf0;
  IO8(0xa8) = 0xf0;
  IO8(0xa9) = 0xf0;
  IO8(0xaa) = 0xf0;
  IO8(0xab) = 0xf0;
  return;
}

/* @k10d fill_sixteen_bytes_with_0xf @ 0x000e915c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes the value 0xf to sixteen consecutive bytes starting at DAT_0000009c.
 * summary:
 *   The function performs a simple store loop, setting DAT_0000009c through DAT_000000ab
 *   each to 0xf. It has no parameters, no return value, and no callees. The role of the
 *   DAT_0000009c..DAT_000000ab region is not determinable from this code alone.
 * @end */
void fill_sixteen_bytes_with_0xf(void)

{
  IO8(0x9c) = 0xf;
  IO8(0x9d) = 0xf;
  IO8(0x9e) = 0xf;
  IO8(0x9f) = 0xf;
  IO8(0xa0) = 0xf;
  IO8(0xa1) = 0xf;
  IO8(0xa2) = 0xf;
  IO8(0xa3) = 0xf;
  IO8(0xa4) = 0xf;
  IO8(0xa5) = 0xf;
  IO8(0xa6) = 0xf;
  IO8(0xa7) = 0xf;
  IO8(0xa8) = 0xf;
  IO8(0xa9) = 0xf;
  IO8(0xaa) = 0xf;
  IO8(0xab) = 0xf;
  return;
}

/* @k10d poll_status_bit_and_loop @ 0x000e91be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks a bit in a global flag, and if clear, runs a nested polling loop calling various
 *   subroutines until the bit is set.
 * summary:
 *   The function tests bit 24 of uRam00000000. If clear, it initializes several globals and
 *   enters a loop that repeatedly calls set_flag_and_write_two_bytes and waits for bit 17
 *   of uRam00000000. It updates counters and calls cc_busy_wait_on_mode_flag(100) in the inner
 *   loop. Returns 1 if the initial bit was clear, 0 otherwise.
 * @end */
uint32_t poll_status_bit_and_loop(void)

{
  byte bVar1;
  undefined4 uVar2;
  signed char cVar3;
  
  cVar3 = '\x01';
  bVar1 = IO8(0x0);
  if ((bVar1 & 1) == 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x66;
    IO8(0x400) = 0x7f;
    call_subroutine_with_arg_9();
    bVar1 = IO8(0x400);
    IO8(0x400) = bVar1 & 0xfe;
    BITS8(0xa).b0 = 1;
    bVar1 = IO8(0x40a);
    IO8(0x40a) = bVar1 | 1;
    clear_state_flags_and_set_bit();
    sm_process_state_flags_and_dispatch();
    fill_four_bytes_with_pattern(0);
    afs_dispatch_mode_transition_3(1,0);
    copy_and_mask_four_bytes();
    bVar1 = IO8(0x0);
    while ((bVar1 & 1) == 0) {
      bVar1 = IO8(0x400);
      IO8(0x400) = bVar1 | 1;
      bVar1 = IO8(0x40a);
      IO8(0x40a) = bVar1 & 0xfe;
      set_flag_and_write_two_bytes();
      bVar1 = IO8(0x6);
      IO8(0x6) = bVar1 & 0xcf;
      while( true ) {
        set_flag_and_write_two_bytes();
        bVar1 = IO8(0x1);
        while ((bVar1 & 2) == 0) {
          IO8(0x3f3e1) = IO8(0x3f3e1) | 0x80;
          me_run_state_machine_sequence();
          IO8(0x3f3e1) = IO8(0x3f3e1) & 0x7f;
          cc_wait_for_mode_flag_and_toggle(0x1e);
          bVar1 = IO8(0x1);
        }
        cc_wait_for_mode_flag_and_toggle(1);
        set_three_flag_bits_and_notify();
        cVar3 = cVar3 + '\x01';
        if (cVar3 == '\v') {
          cVar3 = '\0';
        }
        IO8(0x3c21f) = cVar3 + '\x04';
        pa_write_3c00a();
        bVar1 = IO8(0x400);
        IO8(0x400) = bVar1 & 0xfe;
        bVar1 = IO8(0x40a);
        IO8(0x40a) = bVar1 | 1;
        cc_busy_wait_on_mode_flag(100);
        bVar1 = IO8(0x0);
        if ((bVar1 & 1) != 0) break;
        bVar1 = IO8(0x400);
        IO8(0x400) = bVar1 | 1;
        bVar1 = IO8(0x40a);
        IO8(0x40a) = bVar1 & 0xfe;
        me_read_1();
      }
      bVar1 = IO8(0x0);
    }
    copy_four_bytes_between_dat();
    me_set_0_b7_1();
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d FUN_000e92b6 @ 0x000e92b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_read_1(void)

{
  byte bVar1;
  
  copy_and_mask_four_bytes();
  clear_state_flags_and_set_bit();
  bVar1 = IO8(0x1);
  if ((bVar1 & 1) == 0) {
    fill_four_bytes_with_pattern(1);
  }
  else {
    bVar1 = IO8(0x1);
    if ((bVar1 & 8) == 0) {
      fill_four_bytes_with_pattern(2);
    }
    else {
      fill_four_bytes_with_pattern(0);
    }
  }
  afs_dispatch_mode_transition_3(1,0);
  copy_four_bytes_between_dat();
  return;
}

/* @k10d accumulate_ten_sample_values_000e9304 @ 0x000e9304
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads ten values from a sequence of MMIO registers and passes their sum to a post-
 *   processing function.
 * summary:
 *   The function loops 10 times, selecting one of five register groups based on the value
 *   in _DAT_0003c21e. For each iteration, it waits for a specific status bit (0x40) to be
 *   set in a control register, clears a data register, and adds the value from a
 *   corresponding data register to an accumulator (_DAT_0003c210). After the loop, it calls
 *   divide_two_integers with the accumulated sum and the count 10, storing the result back
 *   into _DAT_0003c210. It also initializes several local variables and clears DAT_0000042c
 *   at the end.
 * @end */
void me_set_79_b7(void)

{
  byte bVar1;
  short sVar2;
  byte bVar3;
  
  IO16(0x3c210) = 0;
  IO16(0x7a) = 0x8223;
  IO16(0x86) = 0x8223;
  bVar3 = 0;
  do {
    if (IO16(0x3c21e) == 0) {
      IO16(0x78) = 0x200;
      BITS8(0x79).b7 = 1;
      BITS8(0x79).b1 = 1;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      IO16(0x78) = 0x200;
      sVar2 = IO16(0x7c);
      IO16(0x3c210) = sVar2 + IO16(0x3c210);
    }
    else if (IO16(0x3c21e) == 1) {
      IO16(0x78) = 0x1200;
      BITS8(0x79).b7 = 1;
      BITS8(0x79).b1 = 1;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      IO16(0x78) = 0x1200;
      sVar2 = IO16(0x7e);
      IO16(0x3c210) = sVar2 + IO16(0x3c210);
    }
    else if (IO16(0x3c21e) == 2) {
      IO16(0x78) = 0x2200;
      BITS8(0x79).b7 = 1;
      BITS8(0x79).b1 = 1;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      IO16(0x78) = 0x2200;
      sVar2 = IO16(0x80);
      IO16(0x3c210) = sVar2 + IO16(0x3c210);
    }
    else if (IO16(0x3c21e) == 3) {
      IO16(0x78) = 0x3200;
      BITS8(0x79).b7 = 1;
      BITS8(0x79).b1 = 1;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      IO16(0x78) = 0x3200;
      sVar2 = IO16(0x82);
      IO16(0x3c210) = sVar2 + IO16(0x3c210);
    }
    else if (IO16(0x3c21e) == 4) {
      IO16(0x84) = 0x200;
      BITS8(0x85).b7 = 1;
      BITS8(0x85).b1 = 1;
      bVar1 = IO8(0x85);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x85);
      }
      IO16(0x84) = 0x200;
      bVar1 = IO8(0x89);
      IO16(0x3c210) = (ushort)bVar1 + IO16(0x3c210);
    }
    bVar3 = bVar3 + 1;
  } while (bVar3 < 10);
  IO16(0x3c210) = divide_two_integers(IO16(0x3c210),10);
  IO8(0x42c) = 0;
  return;
}

/* @k10d set_flag_and_write_two_bytes @ 0x000e9488
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 3 of a global byte and writes 0xff and 1 to two adjacent global bytes.
 * summary:
 *   The function performs three simple global memory writes. It modifies DAT_0000000f by
 *   clearing bit 2 and setting bit 3 (mask 0xef, OR 8). It then stores 0xff into
 *   DAT_00000096 and 1 into DAT_00000092. No callees are invoked, and the roles of these
 *   specific global variables are not determinable from the provided pseudocode.
 * @end */
void set_flag_and_write_two_bytes(void)

{
  byte bVar1;
  
  BITS8(0xf).b3 = 1;
  bVar1 = IO8(0xf);
  IO8(0xf) = bVar1 & 0xef;
  IO8(0x96) = 0xff;
  IO8(0x92) = 1;
  return;
}

/* @k10d wait_for_status_bit_clear_000e94a2 @ 0x000e94a2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls a status flag in DAT_00000001 until bit 2 is cleared, performing periodic
 *   register writes and delays in the loop.
 * summary:
 *   The function initializes several registers via write_byte_to_ram_and_call_two_routines
 *   and write_masked_field_and_call_two_routines, then enters a while loop that checks if
 *   bit 2 of DAT_00000001 is zero. Inside the loop, it calls delay functions
 *   (busy_wait_on_mode_flag, FUN_000d5642) and updates control registers based on the value
 *   of (DAT_0003c004 & 0x7f) >> 4. The loop exits when the status bit is cleared.
 * @end */
void me_set_3_b4(void)

{
  byte bVar1;
  
  write_byte_to_ram_and_call_two_routines(7,IO8(0x3c008) | 4);
  cc_busy_wait_on_mode_flag(100);
  write_masked_field_and_call_two_routines(0x18,IO8(0x3c009) | 0x20);
  write_masked_field_and_call_two_routines(0x17,0xf0);
  write_masked_field_and_call_two_routines(0x17,0xc0);
  write_masked_field_and_call_two_routines(0x17,0);
  BITS8(0x3).b4 = 0;
  BITS8(0x3).b7 = 0;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 0x10;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 0x80;
  bVar1 = IO8(0x1);
  while ((bVar1 & 4) == 0) {
    cc_wait_for_mode_flag_and_toggle(0x31);
    write_byte_to_ram_and_call_two_routines(7,IO8(0x3c008) | 4);
    cc_busy_wait_on_mode_flag(0x32);
    write_nibble_to_ram_region(0x14);
    BITS8(0x3).b4 = 0;
    BITS8(0x3).b7 = 0;
    write_masked_field_and_call_two_routines(0x1a,IO8(0x3c00b) & 0xdf);
    write_byte_to_ram_and_call_two_routines(7,0xc0);
    write_byte_to_ram_and_call_two_routines(7,0);
    switch((IO8(0x3c004) & 0x7f) >> 4) {
    case 0:
      BITS8(0x3).b4 = 1;
      BITS8(0x3).b7 = 1;
      break;
    case 1:
      BITS8(0x3).b4 = 1;
      break;
    case 2:
      write_masked_field_and_call_two_routines(0x1a,IO8(0x3c00b) | 0x20);
      break;
    case 3:
      write_masked_field_and_call_two_routines(0x1a,IO8(0x3c00b) | 0x20);
      write_byte_to_ram_and_call_two_routines(7,200);
      break;
    case 4:
      BITS8(0x3).b7 = 1;
      break;
    case 6:
      write_byte_to_ram_and_call_two_routines(7,200);
      break;
    case 7:
      BITS8(0x3).b4 = 1;
      bVar1 = IO8(0x3);
      IO8(0x3) = bVar1 | 0x80;
      write_masked_field_and_call_two_routines(0x1a,IO8(0x3c00b) | 0x20);
      write_byte_to_ram_and_call_two_routines(7,200);
    }
    bVar1 = IO8(0x1);
  }
  return;
}

/* @k10d poll_keypad_until_release @ 0x000e962e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a key state byte in a loop until a release code (0xfe) or a specific high-range
 *   code is detected.
 * summary:
 *   The function initializes several status flags and enters a polling loop that repeatedly
 *   calls clear_and_set_status_flags_000e9c42 and poll_status_bit_sequence to update a key
 *   state variable (DAT_0003c219). It handles specific key codes: 0xff triggers
 *   clear_two_flag_bits_and_call_helpers, 0xfe triggers call_subroutine_with_ten and
 *   returns, and codes in the range 0xf6-0xfd may trigger
 *   dispatch_state_transition_000e996a. Other codes trigger dispatch_by_state_range. The
 *   loop exits on release or a specific condition, returning 1 if the loop was entered.
 * @end */
uint32_t poll_keypad_until_release(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uStack_18;
  
  uVar3 = 0;
  uStack_18 = companion_read_ps();
  __DI();
  BITS8(0x400).b0 = 0;
  BITS8(0xa).b0 = 1;
  BITS8(0x40a).b0 = 1;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x10;
  cc_call_d5678_with_0x14();
  iVar2 = poll_status_bit_and_loop();
  if (iVar2 == 0) {
    BITS8(0x0).b7 = 1;
    cc_call_d5678_with_0x14();
    bVar1 = IO8(0x0);
    if ((bVar1 & 1) == 0) {
      me_set_0_b7_1();
      call_subroutine_with_arg_9();
      me_write_3c217_1();
      set_global_to_eight_and_call_helper();
      uVar3 = 1;
      while( true ) {
        me_set_0_b7_1();
        IO8(0x3c214) = IO8(0x3c214) | 1;
        poll_status_bit_sequence();
        IO8(0x3c219) = IO8(0x3c21f);
        if (IO8(0x3c21f) == 0xff) {
          clear_two_flag_bits_and_call_helpers();
          pa_read_484();
          bVar1 = IO8(0x481);
          IO8(0x481) = bVar1 & 0xef;
        }
        if (IO8(0x3c219) == 0xfe) {
          cc_call_subroutine_with_ten();
          me_set_0_b7_1();
          IO8(0x3c214) = IO8(0x3c214) & 0xfe;
          goto LAB_000e9702;
        }
        if (((0xf6 < IO8(0x3c219)) && (IO8(0x3c219) < 0xfe)) && (iVar2 = me_write_3c219_4(), iVar2 == 1)
           ) break;
        if ((IO8(0x3c219) == 0) || ((IO8(0x3c219) != 0 && (IO8(0x3c219) < 0xf4)))) {
          dispatch_by_state_range();
        }
      }
      me_set_0_b7_1();
    }
    else {
      me_set_0_b7_1();
    }
  }
LAB_000e9702:
  companion_write_ps(uStack_18);
  return uVar3;
}

/* @k10d dispatch_by_state_range @ 0x000e970c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Checks a global state value against several numeric ranges and calls a specific handler
 *   for each matching range.
 * summary:
 *   The function reads DAT_0003c219 and evaluates it against seven distinct integer ranges.
 *   Depending on which range the value falls into, it invokes one or more of the provided
 *   callee functions. It does not modify the state variable itself and returns void.
 * @end */
void dispatch_by_state_range(void)

{
  if ((0x2f < IO8(0x3c219)) && (IO8(0x3c219) < 0x40)) {
    lens_read_3c219();
  }
  if ((0x1f < IO8(0x3c219)) && (IO8(0x3c219) < 0x30)) {
    sm_dispatch_table_entry();
  }
  if ((0xf < IO8(0x3c219)) && (IO8(0x3c219) < 0x20)) {
    dispatch_on_state_word();
    me_write_3c219_3();
  }
  if ((7 < IO8(0x3c219)) && (IO8(0x3c219) < 0x10)) {
    me_write_3c219_1();
    me_write_3c219_2();
  }
  if ((1 < IO8(0x3c219)) && (IO8(0x3c219) < 8)) {
    process_command_stream();
  }
  if ((IO8(0x3c219) == 0) || (IO8(0x3c219) == 1)) {
    me_write_3c219_1();
  }
  if ((0xef < IO8(0x3c219)) && (IO8(0x3c219) < 0xf4)) {
    poll_status_and_transfer_bytes();
  }
  return;
}

/* @k10d dispatch_on_byte_flag_000e9798 @ 0x000e9798
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Branches on the value of DAT_0003c219 to call one of several handler functions.
 * summary:
 *   Reads the byte at DAT_0003c219 and performs a switch-like dispatch: 0 calls
 *   FUN_000e9a62, 1 calls write_three_values_to_dat_0003c21e, 8 calls
 *   poll_status_bit_sequence twice then write_byte_to_ram_and_call_two_routines with values
 *   from _DAT_0003c21e, 9 calls poll_status_bit_sequence, lens_set_0_b6, and FUN_000e9d46,
 *   and 10 calls update_low_address_byte_state, configure_timer_channels, and
 *   lens_update_state_machine_flags. No other branches are present. The role of the flag and the
 *   callees is not determinable from the given information.
 * @end */
void me_write_3c219_1(void)

{
  ushort uVar1;
  byte bVar2;
  
  if (IO8(0x3c219) == '\0') {
    me_poll_status_and_read_3c218();
  }
  else if (IO8(0x3c219) == '\x01') {
    me_write_3c21e();
  }
  else if (IO8(0x3c219) == '\b') {
    poll_status_bit_sequence();
    uVar1 = IO16(0x3c21e);
    poll_status_bit_sequence();
    write_byte_to_ram_and_call_two_routines(uVar1,IO16(0x3c21e));
  }
  else if (IO8(0x3c219) == '\t') {
    poll_status_bit_sequence();
    bVar2 = lens_set_0_b6(IO16(0x3c21e));
    IO16(0x3c21e) = (ushort)bVar2;
    me_read_3c218();
  }
  else if (IO8(0x3c219) == '\n') {
    update_low_address_byte_state();
    configure_timer_channels();
    lens_update_state_machine_flags();
  }
  return;
}

/* @k10d dispatch_state_transition_000e9812 @ 0x000e9812
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Dispatches to different handler functions based on the value of a state variable.
 * summary:
 *   The function checks the value of DAT_0003c219 and calls a specific sequence of
 *   functions depending on whether it equals 0x0b, 0x0c, 0x0d, 0x0e, or 0x0f. It modifies
 *   _DAT_0003c21e in some branches. The specific roles of the callees are unknown.
 * @end */
void me_write_3c219_2(void)

{
  if (IO8(0x3c219) == '\v') {
    poll_status_bit_sequence();
    me_set_79_b7();
    IO16(0x3c21e) = IO16(0x3c210);
    me_read_3c218();
  }
  else if (IO8(0x3c219) == '\f') {
    lens_update_state_machine_flags();
    afs_dispatch_state_transition_3();
  }
  else if (IO8(0x3c219) == '\r') {
    afs_dispatch_status_and_write_nibbles();
    process_camera_state_flags_000c4a56();
    cc_call_subroutine_with_ten();
    afs_dispatch_mode_transition_sequence();
    cc_call_subroutine_with_ten();
    afs_dispatch_status_and_write_nibbles();
    process_camera_state_flags_000c4a56();
    cc_call_subroutine_with_ten();
    afs_dispatch_mode_transition_sequence();
  }
  else if (IO8(0x3c219) == '\x0e') {
    dispatch_on_flag_state();
  }
  else if (IO8(0x3c219) == '\x0f') {
    poll_status_bit_sequence();
    IO16(0x3c21e) = afs_dispatch_command_by_index(IO16(0x3c21e));
  }
  return;
}

/* @k10d dispatch_on_state_word @ 0x000e98b2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Switches on DAT_0003c219 and calls one of several handlers based on the value.
 * summary:
 *   Reads the 16-bit state word at DAT_0003c219 and branches on values 0x10-0x16. For 0x10
 *   it checks bit 4 of DAT_0003c003 to choose between reset_state_by_mode and
 *   update_state_flags_and_dispatch. For 0x13 it updates _DAT_0003c21e via
 *   check_and_run_two_routines. Other cases call single handlers. No MMIO or known
 *   subsystem registers are touched directly.
 * @end */
void dispatch_on_state_word(void)

{
  switch(IO8(0x3c219)) {
  case 0x10:
    if ((BITS8(0x3c003).b4 == 0)) {
      reset_state_by_mode(0,0);
    }
    else {
      update_state_flags_and_dispatch();
    }
    break;
  case 0x11:
    lens_call_four_helpers_seq1();
    break;
  case 0x12:
    process_camera_state_flags_000c4a56();
    break;
  case 0x13:
    IO16(0x3c21e) = check_and_run_two_routines(IO16(0x3c21a),IO16(0x3c21e));
    break;
  case 0x15:
    pa_set_2_b0();
    break;
  case 0x16:
    pa_write_3c21e_1();
  }
  return;
}

/* @k10d dispatch_on_state_byte_000e9924 @ 0x000e9924
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Branches on the value of DAT_0003c219 to call one of two handler routines.
 * summary:
 *   Checks the byte at DAT_0003c219. If it equals 0x1d, calls
 *   pa_write_3c21e_4. If it equals 0x1f, calls
 *   lens_set_6_b6_1 and process_camera_state_flags_000c4a56, copies
 *   DAT_0003c520 to DAT_0003c21f, clears DAT_0003c21e, and calls FUN_000e9d46. No other
 *   values are handled.
 * @end */
void me_write_3c219_3(void)

{
  if (IO8(0x3c219) == '\x1d') {
    pa_write_3c21e_4();
  }
  else if (IO8(0x3c219) == '\x1f') {
    lens_set_6_b6_1();
    process_camera_state_flags_000c4a56();
    IO8(0x3c21f) = IO8(0x3c520);
    IO8(0x3c21e) = 0;
    me_read_3c218();
  }
  return;
}

/* @k10d dispatch_state_transition_000e996a @ 0x000e996a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Dispatches actions based on the value of DAT_0003c219, calling specific handlers and
 *   updating state flags.
 * summary:
 *   The function checks the integer value stored at DAT_0003c219 against several negative
 *   constants (-9, -6, -5, -3). Depending on the match, it calls different subroutines
 *   (FUN_000e9d46, poll_status_bit_sequence, busy_wait_on_mode_flag, FUN_000d5642) and
 *   modifies global state variables like DAT_0003c022 and DAT_000000d8. It returns 1 only
 *   in the -3 case, otherwise 0.
 * @end */
uint32_t me_write_3c219_4(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (IO8(0x3c219) == 0xf7) {
    IO16(0x3c21e) = (ushort)IO8(0x3c018);
    me_read_3c218();
  }
  else if (IO8(0x3c219) == 0xfa) {
    poll_status_bit_sequence();
    cc_busy_wait_on_mode_flag(IO16(0x3c21e));
  }
  else if (IO8(0x3c219) == 0xfb) {
    poll_status_bit_sequence();
    cc_wait_for_mode_flag_and_toggle(IO16(0x3c21e));
  }
  else if (IO8(0x3c219) == 0xfd) {
    uVar1 = 1;
    IO8(0xdb) = 0x1f;
    IO16(0xd8) = 0;
    IO16(0xea) = 32000;
    IO16(0xe8) = 0x100;
    IO16(0xec) = 3;
    IO8(0xdb) = 0xb;
    poll_status_bit_sequence();
    if (IO8(0x3c21f) == '\0') {
      IO16(0x3c058) = 0;
      pa_set_b_b3();
      IO8(0x3c022) = IO8(0x3c022) & 0xf7;
    }
    if (IO8(0x3c21f) == '\x01') {
      IO8(0x3c022) = IO8(0x3c022) | 8;
    }
    if (IO8(0x3c21f) == '\x02') {
      IO8(0x3c022) = IO8(0x3c022) & 0xf7;
    }
    if (IO8(0x3c21f) == '\x03') {
      pa_read_484();
      uVar1 = 0;
    }
  }
  return uVar1;
}

/* @k10d write_three_values_to_dat_0003c21e @ 0x000e9a36
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets DAT_0003c21e to three distinct constants in sequence, calling FUN_000e9d46 after
 *   each assignment.
 * summary:
 *   The function performs three iterations of a pattern: assign a constant (DAT_000ffbfc,
 *   DAT_000ffbf8, DAT_000ffbfa) to the global DAT_0003c21e, then invoke FUN_000e9d46. The
 *   role of DAT_0003c21e and FUN_000e9d46 is not determinable from the provided pseudocode
 *   and callees, so no subsystem or device-specific name is assigned.
 * @end */
void __attribute__((noipa)) me_write_3c21e(void)

{
  IO16(0x3c21e) = DAT_000ffbfc;
  me_read_3c218();
  IO16(0x3c21e) = DAT_000ffbf8;
  me_read_3c218();
  IO16(0x3c21e) = DAT_000ffbfa;
  me_read_3c218();
  return;
}

/* @k10d FUN_000e9a62 @ 0x000e9a62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noipa)) me_poll_status_and_read_3c218(void)

{
  poll_status_bit_sequence();
  me_read_3c218();
  return;
}

/* @k10d process_command_stream @ 0x000e9a6c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Iterates through a command buffer, dispatching on command codes to read/write data via
 *   helper functions.
 * summary:
 *   The function initializes a pointer to a data buffer (DAT_0003c223) and enters a loop
 *   that polls a status register (DAT_0003c218) until a specific bit is clear. It then
 *   reads a command code from DAT_0003c219 and executes one of seven cases: reading
 *   byte/word data, writing byte/word data, calling a function with a parameter, or calling
 *   a two-argument function. The loop continues until a termination condition (bit 2 of
 *   status) is met. All callees are unverified, but the pattern strongly suggests a command
 *   interpreter or protocol handler.
 * @end */
/* stock keeps a byte pointer in the word at 0x3c220 (0x30000 + a 16-bit offset) and addresses it as 0x3c223:
   FR word accesses ignore the low two address bits, so `ld @0x3c223` reads 0x3c220. Ghidra made that an
   odd-addressed ushort*; written from stock. */
#define LINK_PTR (*(volatile uint8_t * volatile *)0x3c220)
void process_command_stream(void)

{
  uint8_t st;

  poll_status_bit_sequence();
  IO16(0x3c222) = IO16(0x3c21e);
  IO32(0x3c220) = IO16(0x3c21e) + 0x30000;
  IO16(0x3c21a) = IO16(0x3c21e);
  for (;;) {
    me_write_3c217_1();
    do {
      set_global_to_eight_and_call_helper();
    } while (IO8(0x3c218) & 2);
    st = IO8(0x3c218);
    me_write_3c217_1();
    IO8(0x3c218) = st;
    if (IO8(0x3c218) & 4) break;
    switch (IO8(0x3c219)) {
    case 2:
      IO8(0x3c21f) = *LINK_PTR;
      IO8(0x3c21e) = 0;
      me_read_3c218();
      break;
    case 3:
      IO8(0x3c21e) = *LINK_PTR;
      LINK_PTR = LINK_PTR + 1;
      IO8(0x3c21f) = *LINK_PTR;
      me_read_3c218();
      break;
    case 4:
      poll_status_bit_sequence();
      *LINK_PTR = IO8(0x3c21f);
      break;
    case 5:
      poll_status_bit_sequence();
      *LINK_PTR = IO8(0x3c21e);
      LINK_PTR = LINK_PTR + 1;
      *LINK_PTR = IO8(0x3c21f);
      break;
    case 6:
      IO16(0x3c21e) = (uint16_t)me_clear_flags_update_status_reverse_bits(IO16(0x3c21a));
      me_read_3c218();
      break;
    case 7:
      poll_status_bit_sequence();
      check_and_run_two_routines(IO16(0x3c21a), IO16(0x3c21e));
      break;
    }
    LINK_PTR = LINK_PTR + 1;
    IO16(0x3c21a) = IO16(0x3c21a) + 1;
  }
}

/* @k10d poll_status_and_transfer_bytes @ 0x000e9b66
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Polls a status flag and transfers bytes between a register pair and a memory buffer
 *   based on a command code.
 * summary:
 *   The function waits for bit 1 of DAT_0003c218 to clear, then reads a command code from
 *   DAT_0003c219. Depending on the code (-0x10 to -0xd), it either reads a byte or word
 *   from the buffer into registers, or writes registers to the buffer. It calls helper
 *   functions poll_status_bit_sequence, FUN_000e9d46, set_global_to_eight_and_call_helper,
 *   and set_flag_and_call_helper_000e9e08 during the process. The loop terminates when bit
 *   2 of the status register is set.
 * @end */
void poll_status_and_transfer_bytes(void)

{
  uint8_t st;

  poll_status_bit_sequence();
  IO16(0x3c220) = IO16(0x3c21e);
  poll_status_bit_sequence();
  IO16(0x3c222) = IO16(0x3c21e);
  for (;;) {
    me_write_3c217_1();
    do {
      set_global_to_eight_and_call_helper();
    } while (IO8(0x3c218) & 2);
    st = IO8(0x3c218);
    me_write_3c217_1();
    IO8(0x3c218) = st;
    if (IO8(0x3c218) & 4) break;
    if (IO8(0x3c219) == 0xf0) {
      IO8(0x3c21f) = *LINK_PTR;
      IO8(0x3c21e) = 0;
      me_read_3c218();
    }
    else if (IO8(0x3c219) == 0xf1) {
      IO8(0x3c21e) = *LINK_PTR;
      LINK_PTR = LINK_PTR + 1;
      IO8(0x3c21f) = *LINK_PTR;
      me_read_3c218();
    }
    else if (IO8(0x3c219) == 0xf2) {
      poll_status_bit_sequence();
      *LINK_PTR = IO8(0x3c21f);
    }
    else if (IO8(0x3c219) == 0xf3) {
      poll_status_bit_sequence();
      *LINK_PTR = IO8(0x3c21e);
      LINK_PTR = LINK_PTR + 1;
      *LINK_PTR = IO8(0x3c21f);
    }
    LINK_PTR = LINK_PTR + 1;
    IO16(0x3c21a) = IO16(0x3c21a) + 1;
  }
}

/* @k10d clear_and_set_status_flags_000e9c42 @ 0x000e9c42
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets a global counter, clears bit 0 of a status word, and sets bits in two other
 *   global variables.
 * summary:
 *   The function writes 0 to DAT_00000420, clears the least significant bit of
 *   bRam00000000, calls wait_if_flag_is_two, then clears bit 0 of DAT_0000040a, sets bits 1
 *   and 2 of bRam00000000, sets bit 0 of DAT_00000400, and writes 0x10 to DAT_00000062. The
 *   specific roles of these globals are not determinable from the pseudocode alone.
 * @end */
void me_set_0_b7_1(void)

{
  byte bVar1;
  
  IO8(0x420) = 0;
  BITS8(0x0).b7 = 0;
  cc_wait_if_flag_is_two();
  BITS8(0x40a).b0 = 0;
  BITS8(0x0).b2 = 1;
  BITS8(0x0).b1 = 1;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 1;
  IO8(0x62) = 0x10;
  return;
}

/* @k10d FUN_000e9c7a @ 0x000e9c7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_40a_b0(void)

{
  byte bVar1;
  
  write_initial_state_flags();
  wait_and_copy_byte();
  BITS8(0x40a).b0 = 0;
  BITS8(0x0).b2 = 1;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 1;
  IO8(0x62) = 0x10;
  IO8(0x420) = 0;
  return;
}

/* @k10d write_initial_state_flags @ 0x000e9ca4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets a fixed set of global variables to specific initial values and toggles two bits.
 * summary:
 *   The function writes the constant 0xf to DAT_00000064, 2 to DAT_00000067, 0xb2 to
 *   DAT_00000063, 0x13 to DAT_00000062, 0 to DAT_00000060, and 6 to DAT_00000420. It also
 *   clears bit 0 of DAT_00000400 and sets bit 0 of DAT_0000000a and DAT_0000040a. No
 *   callees are invoked.
 * @end */
void write_initial_state_flags(void)

{
  byte bVar1;
  
  IO8(0x67) = 0;
  IO16(0x64) = 0xf;
  BITS8(0x67).b1 = 1;
  BITS8(0x400).b0 = 0;
  BITS8(0xa).b0 = 1;
  bVar1 = IO8(0x40a);
  IO8(0x40a) = bVar1 | 1;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x13;
  IO8(0x60) = 0;
  IO8(0x420) = 6;
  return;
}
