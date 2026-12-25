/* lens_bus_ops_2.c - Companion Lens Bus IO Operations Part 2 (0xef260..0xeff50)
 * Consolidated from 22 single-function .c files in companion/src/999_unassigned/.
 * Bit-banged Port 0/1/4/5/A protocol + PPG/FRT helpers.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"
#include "lens_bus_io.h"

/* @k10d blink_status_flags @ 0x000ef260
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Sets and clears specific bits in global status variables with timed delays between
 *   states.
 * summary:
 *   The function initializes state via configure_timer_channels and
 *   write_masked_field_and_call_two_routines, then conditionally sets bits in DAT_00000001,
 *   DAT_00000004, and bRam00000000 based on flags in DAT_0003c003, DAT_0003c004, and
 *   DAT_00000005. It calls busy_wait_on_mode_flag with delay values (100, 500, 0x78) to
 *   create a timed sequence where the bits are set, held, and then cleared, suggesting a
 *   blinking or pulsing indicator behavior.
 * @end */
void __attribute__((noinline, noipa)) blink_status_flags(void)

{
  byte bVar1;
  
  configure_timer_channels();
  BITS8(0x405).b6 = 0;
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) | 4);
  cc_busy_wait_on_mode_flag(100);
  write_nibble_to_ram_region(0x14);
  clear_low_nibble_and_write();
  if ((BITS8(0x3c003).b4 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c003).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c003).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c003).b7 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c004).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c004).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c004).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 0x40) != 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(500);
  if ((BITS8(0x3c003).b4 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c003).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c003).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c003).b7 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c004).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c004).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c004).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 0x40) != 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(0x78);
  return;
}

/* @k10d toggle_bit_7_and_wait @ 0x000ef38e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets bit 7 of a control word, waits for a status bit to toggle, then clears bit 7.
 * summary:
 *   The function ORs 0x80 into DAT_0000000a, then polls DAT_00000005 until bit 2 (value 4)
 *   is set, and polls again until bit 2 is cleared. It calls toggle_two_register_states in
 *   the wait loops and once in a 5-iteration loop. It also modifies DAT_0003c009 and
 *   DAT_0003c00c and calls write_byte_to_ram_and_call_two_routines with arguments 8 and
 *   0xb. The specific hardware registers and the role of the callees are unknown.
 * @end */
void __attribute__((noinline, noipa)) toggle_bit_7_and_wait(void)

{
  byte bVar1;
  
  IO8(0x3c009) = IO8(0x3c009) | 0xf0;
  write_byte_to_ram_and_call_two_routines(8,IO8(0x3c009));
  bVar1 = 0;
  do {
    toggle_two_register_states();
    bVar1 = bVar1 + 1;
  } while (bVar1 < 5);
  BITS8(0xa).b7 = 1;
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) == 0) {
    toggle_two_register_states();
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) != 0) {
    toggle_two_register_states();
    bVar1 = IO8(0x5);
  }
  me_read_3c00b_2();
  IO8(0x3c00c) = IO8(0x3c00c) & 0xf;
  write_byte_to_ram_and_call_two_routines(0xb,IO8(0x3c00c));
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  return;
}

/* @k10d toggle_two_register_states @ 0x000ef416
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Writes two distinct sets of values to a group of control registers and memory
 *   locations.
 * summary:
 *   The function executes a two-phase sequence. In the first phase, it sets DAT_0003c00a to
 *   0x55, modifies DAT_0003c00b, and sets DAT_0003c00c to 0x40, calling helper functions
 *   write_byte_to_ram_and_call_two_routines, write_masked_field_and_call_two_routines, and
 *   update_ram_byte_bits. It also modifies bRam00000000 and calls busy_wait_on_mode_flag.
 *   In the second phase, it changes DAT_0003c00a to 0xaa, modifies DAT_0003c00b again,
 *   clears DAT_0003c00c, and repeats the helper calls with updated parameters. The specific
 *   roles of the DAT and bRam globals are not determinable from the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) toggle_two_register_states(void)

{
  byte bVar1;
  
  IO8(0x3c00a) = 0x55;
  write_byte_to_ram_and_call_two_routines(9,0x55);
  IO8(0x3c00b) = IO8(0x3c00b) & 0xce | 0x10;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  IO8(0x3c00c) = 0x40;
  write_masked_field_and_call_two_routines(0x1b,0x40);
  write_masked_field_and_call_two_routines(0xf,0x18);
  update_ram_byte_bits(0x1f);
  BITS8(0x0).b6 = 0;
  BITS8(0x0).b3 = 1;
  BITS8(0x0).b2 = 0;
  cc_busy_wait_on_mode_flag(0x1b8);
  BITS8(0x0).b6 = 1;
  IO8(0x3c00a) = 0xaa;
  write_byte_to_ram_and_call_two_routines(9,0xaa);
  IO8(0x3c00b) = IO8(0x3c00b) & 0xce | 0x20;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  IO8(0x3c00c) = 0;
  write_masked_field_and_call_two_routines(0x1b,0);
  write_masked_field_and_call_two_routines(0xf,0x18);
  update_ram_byte_bits(0x1f);
  BITS8(0x0).b6 = 0;
  BITS8(0x0).b3 = 1;
  BITS8(0x0).b2 = 1;
  cc_busy_wait_on_mode_flag(0x1ae);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}

/* @k10d wait_for_bit_toggle_sequence @ 0x000ef510
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Writes configuration values, polls a status bit until it toggles, and clears the bit.
 * summary:
 *   The function writes several values to DAT_0003c00d and DAT_0003c010 via
 *   write_byte_to_ram_and_call_two_routines and write_masked_field_and_call_two_routines.
 *   It then sets bit 7 of DAT_0000000a and polls DAT_00000005 bit 2 in two loops (waiting
 *   for it to clear, then for it to set), calling FUN_000ef5dc during the waits. Finally,
 *   it clears bit 7 of DAT_0000000a and writes additional values via
 *   write_masked_field_and_call_two_routines.
 * @end */
void __attribute__((noinline, noipa)) wait_for_bit_toggle_sequence(void)

{
  byte bVar1;
  
  IO8(0x3c00d) = 0x44;
  write_byte_to_ram_and_call_two_routines(0xc,0x44);
  IO16(0x3c010) = 0x200;
  write_byte_to_ram_and_call_two_routines(0xe,0x200);
  write_byte_to_ram_and_call_two_routines(7,0xcb);
  write_masked_field_and_call_two_routines(0x1c,IO8(0x3c00d) & 0x7f | 0x80);
  bVar1 = 0;
  do {
    lbus_poll_and_dispatch_a();
    bVar1 = bVar1 + 1;
  } while (bVar1 < 5);
  BITS8(0xa).b7 = 1;
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) == 0) {
    lbus_poll_and_dispatch_a();
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) != 0) {
    lbus_poll_and_dispatch_a();
    bVar1 = IO8(0x5);
  }
  pa_read_3c008(0);
  write_masked_field_and_call_two_routines(0x17,0xf0);
  write_masked_field_and_call_two_routines(0x17,0xc0);
  write_masked_field_and_call_two_routines(0x17,0);
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) & 3);
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  return;
}

/* @k10d lbus_poll_and_dispatch_a @ 0x000ef5dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) lbus_poll_and_dispatch_a(void)

{
  IO8(0x3c00c) = 7;
  write_masked_field_and_call_two_routines(0xb,7);
  IO8(0x3c006) = IO8(0x3c006) & 0x8f | 0x50;
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006));
  cc_busy_wait_on_mode_flag(0x1db);
  IO8(0x3c00c) = 0xd;
  write_masked_field_and_call_two_routines(0xb,0xd);
  IO8(0x3c006) = IO8(0x3c006) & 0x8f | 0xa0;
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006));
  cc_busy_wait_on_mode_flag(0x1db);
  return;
}

/* @k10d lbus_poll_and_dispatch_b @ 0x000ef65e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) lbus_poll_and_dispatch_b(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  bVar3 = 0;
  do {
    toggle_status_flags_based_on_read();
    bVar3 = bVar3 + 1;
  } while (bVar3 < 5);
  BITS8(0xa).b7 = 1;
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) == 0) {
    toggle_status_flags_based_on_read();
    bVar3 = IO8(0x5);
  }
  bVar3 = IO8(0x5);
  while ((bVar3 & 4) != 0) {
    toggle_status_flags_based_on_read();
    bVar3 = IO8(0x5);
  }
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar3 = IO8(0xa);
  IO8(0xa) = bVar3 & 0x7f;
  return;
}

/* @k10d toggle_status_flags_based_on_read @ 0x000ef6bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Reads a value via me_set_79_b7 and sets or clears specific
 *   bits in DAT_00000001 and DAT_00000004 based on range checks.
 * summary:
 *   The function performs two sequences of operations. In each sequence, it calls
 *   write_masked_field_and_call_two_routines and me_set_79_b7 to
 *   read a value into _DAT_0003c210. It then checks if this value falls within specific
 *   ranges (100-0x83 or 0x22-0x2f) to set or clear bits 0, 1, and 4 in the global variables
 *   DAT_00000001 and DAT_00000004. It also calls cc_busy_wait_on_mode_flag(0x113) between the
 *   two sequences. The specific meaning of the flags and the read operation is not
 *   determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) toggle_status_flags_based_on_read(void)

{
  byte bVar1;
  
  write_masked_field_and_call_two_routines(0xf,2);
  IO16(0x3c21e) = 2;
  me_set_79_b7();
  if ((IO16(0x3c210) < 0x84) && (100 < IO16(0x3c210))) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  write_masked_field_and_call_two_routines(0xf,3);
  IO16(0x3c21e) = 2;
  me_set_79_b7();
  if ((IO16(0x3c210) < 0x84) && (100 < IO16(0x3c210))) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  IO16(0x3c21e) = 1;
  me_set_79_b7();
  if ((IO16(0x3c210) < 0x30) && (0x21 < IO16(0x3c210))) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  cc_busy_wait_on_mode_flag(0x113);
  write_masked_field_and_call_two_routines(0xf,2);
  IO16(0x3c21e) = 2;
  me_set_79_b7();
  if ((IO16(0x3c210) < 0x84) && (100 < IO16(0x3c210))) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  write_masked_field_and_call_two_routines(0xf,3);
  IO16(0x3c21e) = 2;
  me_set_79_b7();
  if ((IO16(0x3c210) < 0x84) && (100 < IO16(0x3c210))) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  IO16(0x3c21e) = 1;
  me_set_79_b7();
  if ((IO16(0x3c210) < 0x30) && (0x21 < IO16(0x3c210))) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  cc_busy_wait_on_mode_flag(0x113);
  return;
}

/* @k10d initialize_state_flags_and_counters @ 0x000ef7ca
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets multiple state flags, counters, and status variables based on conditional checks
 *   of global status bits.
 * summary:
 *   The function performs a series of conditional updates to global variables in the
 *   0x0003c000-0x0003c220 range. It clears specific bits in DAT_00000002 and DAT_0003c1e7,
 *   sets DAT_0003c1f4 to 0 or 0xff, and initializes counters like _DAT_0003c1f8 to 5000. It
 *   calls several unknown functions (FUN_000d5642, me_write_3c207, etc.) depending on the
 *   state of bits in DAT_0003c214, DAT_0003c1ed, and DAT_0003c003. The specific hardware or
 *   subsystem context is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) initialize_state_flags_and_counters(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c214).b0 != 0)) && ((BITS8(0x3c1ea).b1 == 0))) {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfd;
    cc_wait_for_mode_flag_and_toggle(0x14);
  }
  if ((BITS8(0x3c1ed).b7 == 0)) {
    me_write_3c207();
    cc_call_subroutine_with_100();
  }
  if ((BITS8(0x3c214).b0 == 0)) {
    call_subroutine_with_arg_9();
  }
  write_masked_field_and_call_two_routines(0xf,7);
  IO16(0x3c1f8) = 5000;
  IO16(0x3c1fa) = 0;
  IO8(0x3c200) = 0;
  me_write_4e_1();
  if ((BITS8(0x3c003).b7 == 0)) {
    IO8(0x3c1f4) = 0xff;
    IO8(0x3c1e7) = IO8(0x3c1e7) & 0xf9;
  }
  else {
    IO8(0x3c1f4) = 0;
    IO8(0x3c1e7) = IO8(0x3c1e7) & 0xfb | 2;
  }
  IO8(0x3c1f5) = 4;
  IO8(0x3c1fe) = 0;
  IO16(0x3c1e8) = 0;
  return;
}

/* @k10d wait_for_status_flag @ 0x000ef872
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status flag in DAT_0003c1e7 while managing a countdown timer and calling
 *   periodic maintenance routines.
 * summary:
 *   The function clears bit 3 of DAT_0003c1ea and conditionally sets bit 5. It then enters
 *   a loop that waits for bit 2 of DAT_0003c1e7 to be set. During the wait, it decrements a
 *   counter (DAT_0003c1f8), increments other counters, and calls process_state_machine.
 *   Every 5 iterations, it calls update_global_state_flags with a 1000 argument. The loop
 *   also includes a busy-wait on bit 2 of DAT_0000004f. Finally, it calls
 *   copy_and_send_two_values and adjust_value_by_flag_bits.
 * @end */
void __attribute__((noinline, noipa)) wait_for_status_flag(void)

{
  byte bVar1;
  ushort uVar2;
  signed char cVar3;
  
  cVar3 = '\0';
  BITS8(0x3c1ea).b5 = 0;
  if ((IO8(0x3c1eb) & 4) != 0) {
    BITS8(0x3c1ea).b5 = 1;
    run_timed_polling_loop();
  }
  initialize_state_flags_and_counters();
  if (((BITS8(0x3c02f).b0 == 0)) || ((IO8(0x3c1ea) & 1) != 0)) {
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      IO8(0xdb) = 0x13;
      uVar2 = IO16(0xd8);
      IO32(0x3c26c) = (uint)uVar2 << 2;
      afs_update_global_state_flags((int)((uint)uVar2 << 2));   /* stock: r4 = the value just stored at 0x3c26c */
      cc_busy_wait_on_mode_flag(200);
    }
    while ((IO8(0x3c1e7) & 4) == 0) {
      IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
      if (IO8(0x3c1fe) < 4) {
        IO16(0x3c1fa) = IO16(0x3c1fa) + 1;
      }
      if ((IO8(0x3c1fe) == 2) || (IO8(0x3c1fe) == 3)) {
        IO8(0x3c200) = IO8(0x3c200) + '\x01';
      }
      IO16(0x3c1f8) = IO16(0x3c1f8) + -1;
      if (IO16(0x3c1f8) == 0) {
        me_set_f_b3();
        IO8(0x3c1e7) = IO8(0x3c1e7) | 0x24;
        __EI();
      }
      process_state_machine();
      if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
         (cVar3 = cVar3 + '\x01', cVar3 == '\x05')) {
        cVar3 = '\0';
        afs_update_global_state_flags(1000);
      }
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
    }
    if ((BITS8(0x3c1ed).b7 == 0)) {
      copy_and_send_two_values();
    }
    adjust_value_by_flag_bits();
  }
  return;
}

/* @k10d adjust_value_by_flag_bits @ 0x000ef97a
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Computes a value via divide_two_integers, adds 0x1a or 0x40 based on flag bits, and
 *   clears bit 3 of DAT_0003c1ea.
 * summary:
 *   Calls me_set_f_b3, then stores divide_two_integers(_DAT_0003c1e8,5) into
 *   _DAT_0003c1f2. Adds 0x1a if DAT_0003c447 or DAT_0003c44a is 1 or bit 5 of DAT_0003c4d0
 *   is set, otherwise adds 0x40. Calls write_masked_field_and_call_two_routines(0xf,0) and
 *   clears bit 3 of DAT_0003c1ea.
 * @end */
void __attribute__((noinline, noipa)) adjust_value_by_flag_bits(void)

{
  me_set_f_b3();
  IO16(0x3c1f2) = divide_two_integers(IO16(0x3c1e8),5);
  if (((IO8(0x3c447) == '\x01') || (IO8(0x3c44a) == '\x01')) || ((BITS8(0x3c4d0).b5 != 0))) {
    IO16(0x3c1f2) = IO16(0x3c1f2) + 0x1a;
  }
  else {
    IO16(0x3c1f2) = IO16(0x3c1f2) + 0x40;
  }
  write_masked_field_and_call_two_routines(0xf,0);
  BITS8(0x3c1ea).b5 = 0;
  return;
}

/* @k10d process_state_machine @ 0x000ef9dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Executes a state machine based on the value in DAT_0003c1fe, calling different
 *   functions for each state.
 * summary:
 *   The function checks a flag in DAT_0003c1e7 and then switches on the state variable
 *   DAT_0003c1fe. Depending on the current state (0-5), it calls various subroutines and
 *   updates the state variable or other data fields like DAT_0003c1fc. The specific
 *   behavior of the subroutines is unknown as they are not named.
 * @end */
void __attribute__((noinline, noipa)) process_state_machine(void)

{
  if ((BITS8(0x3c1e7).b2 == 0)) {
    lbus_update_timer_state_flags();
    switch(IO8(0x3c1fe)) {
    case 0:
      if ((IO8(0x3f3de) == '\0') || ((IO8(0x3c1ea) & 0x20) != 0)) {
        me_write_5_1();
      }
      else {
        me_set_f_b3();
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
        IO16(0x3c1fc) = (ushort)IO8(0x3f3c3);
        IO8(0x3c1fe) = 2;
      }
      break;
    case 2:
      decrement_timer_and_update_state();
      lbus_dispatch_on_state_flag();
      break;
    case 3:
      if ((IO8(0x3f3da) != '\0') && (IO8(0x3c1f4) != '\x03')) {
        increment_and_clear_flag();
      }
      lbus_dispatch_on_state_flag();
      break;
    case 4:
      decrement_timer_and_update_state();
      break;
    case 5:
      decrement_timer_and_update_state();
    }
  }
  return;
}

/* @k10d decrement_timer_and_update_state @ 0x000efa8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Decrements a counter and adjusts a secondary value based on comparisons with stored
 *   limits, transitioning state flags when the counter reaches zero.
 * summary:
 *   The function decrements _DAT_0003c1fc. If specific conditions are met (DAT_0003c1fe ==
 *   4), it compares DAT_0003f3e2 against _DAT_0003c1fc and DAT_0003f3c4 to increment or
 *   decrement DAT_0003c1ff, storing results in _DAT_0000014a and _DAT_0000014c. When
 *   _DAT_0003c1fc reaches 0, it branches on DAT_0003c1fe (2, 4, or 5) to call helper
 *   functions and update state flags like DAT_0003c1fe and DAT_0003c1eb.
 * @end */
void __attribute__((noinline, noipa)) decrement_timer_and_update_state(void)

{
  byte bVar1;
  
  IO16(0x3c1fc) = IO16(0x3c1fc) - 1;
  if ((IO8(0x3f3e2) != 0) && (IO8(0x3c1fe) == '\x04')) {
    if ((uint)IO8(0x3f3e2) * 2 < (uint)IO8(0x3f3c4)) {
      if (IO8(0x3f3e2) < IO16(0x3c1fc)) {
        if (1 < IO8(0x3c1ff)) {
          IO8(0x3c1ff) = IO8(0x3c1ff) - 1;
          IO16(0x14a) = (ushort)IO8(0x3f3e2);
          IO16(0x14c) = (ushort)IO8(0x3c1ff);
        }
      }
      else if (IO16(0x3c1fc) < IO8(0x3f3e2)) {
        IO8(0x3c1ff) = IO8(0x3c1ff) + 1;
        IO16(0x14a) = (ushort)IO8(0x3f3e2);
        IO16(0x14c) = (ushort)IO8(0x3c1ff);
      }
    }
    else if ((uint)((int)(uint)IO8(0x3f3c4) >> 1) < (uint)IO16(0x3c1fc)) {
      if (1 < IO8(0x3c1ff)) {
        IO8(0x3c1ff) = IO8(0x3c1ff) - 1;
        IO16(0x14a) = (ushort)IO8(0x3f3e2);
        IO16(0x14c) = (ushort)IO8(0x3c1ff);
      }
    }
    else if ((uint)IO16(0x3c1fc) < (uint)((int)(uint)IO8(0x3f3c4) >> 1)) {
      IO8(0x3c1ff) = IO8(0x3c1ff) + 1;
      IO16(0x14a) = (ushort)IO8(0x3f3e2);
      IO16(0x14c) = (ushort)IO8(0x3c1ff);
    }
  }
  if (IO16(0x3c1fc) == 0) {
    if (IO8(0x3c1fe) == '\x02') {
      if (IO8(0x3f3da) == '\0') {
        me_write_5_1();
      }
      else {
        me_set_f_b3();
        copy_two_globals_and_set_flag();
        IO16(0x3c1fc) = 0;
      }
      IO8(0x3c1fe) = '\x03';
    }
    else if (IO8(0x3c1fe) == '\x04') {
      bVar1 = IO8(0x425);
      IO8(0x425) = bVar1 & 0xe7;
      clear_bit_23_after_call();
      IO16(0x3c1fc) = (ushort)IO8(0x3f3c5);
      IO8(0x3c1fe) = '\x05';
      __EI();
    }
    else if (IO8(0x3c1fe) == '\x05') {
      BITS8(0x3c1eb).b2 = 0;
      IO8(0x3c1e7) = IO8(0x3c1e7) & 0xcf | 4;
      IO8(0x3c1fe) = '\x06';
    }
  }
  return;
}

/* @k10d lbus_dispatch_on_state_flag @ 0x000efbb2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a state byte and calls one of two handlers based on a secondary flag, then
 *   updates two status fields.
 * summary:
 *   The function tests DAT_0003c1f4 for the value 3. If true, it branches to
 *   me_write_5_2 or FUN_000efc4a depending on whether DAT_0003f3e2 is zero.
 *   It then copies DAT_0003f3c4 to _DAT_0003c1fc and sets DAT_0003c1fe to 4. The specific
 *   roles of the callees and data globals are not provided.
 * @end */
void __attribute__((noinline, noipa)) lbus_dispatch_on_state_flag(void)

{
  if (IO8(0x3c1f4) == '\x03') {
    if (IO8(0x3f3e2) == '\0') {
      me_write_5_2();
    }
    else {
      lbus_update_state_and_wait();
    }
    IO16(0x3c1fc) = (ushort)IO8(0x3f3c4);
    IO8(0x3c1fe) = 4;
    __DI();
  }
  return;
}

/* @k10d lbus_update_timer_state_flags @ 0x000efbec
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a counter and state flags based on a condition bit in DAT_0003c003.
 * summary:
 *   Calls write_nibble_to_ram_region with argument 0x13. Checks bit 1 of DAT_0003c1e7 and
 *   bit 7 of DAT_0003c003 to determine whether to increment DAT_0003c1f4, clear or set bit
 *   1 of DAT_0003c1e7, or decrement DAT_0003c1f5. If DAT_0003c1f5 is not decremented, it is
 *   reset to 4.
 * @end */
void __attribute__((noinline, noipa)) lbus_update_timer_state_flags(void)

{
  bool bVar1;
  
  bVar1 = false;
  write_nibble_to_ram_region(0x13);
  if ((IO8(0x3c1e7) & 2) == 0) {
    if ((BITS8(0x3c003).b7 != 0)) {
      if (IO8(0x3c1f5) == '\0') {
        IO8(0x3c1f4) = IO8(0x3c1f4) + '\x01';
        IO8(0x3c1e7) = IO8(0x3c1e7) | 2;
      }
      else {
        IO8(0x3c1f5) = IO8(0x3c1f5) + -1;
        bVar1 = true;
      }
    }
  }
  else if ((BITS8(0x3c003).b7 == 0)) {
    IO8(0x3c1f4) = IO8(0x3c1f4) + '\x01';
    IO8(0x3c1e7) = IO8(0x3c1e7) & 0xfd;
  }
  if (!bVar1) {
    IO8(0x3c1f5) = '\x04';
  }
  return;
}

/* @k10d lbus_update_state_and_wait @ 0x000efc4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) lbus_update_state_and_wait(void)

{
  byte bVar1;
  
  me_set_f_b3();
  IO16(0x14e) = 0xc00;
  IO16(0x14a) = (ushort)IO8(0x3f3e2);
  IO16(0x14c) = (ushort)IO8(0x3f3e3);
  IO8(0x3c1ff) = IO8(0x3f3e3);
  IO16(0x14e) = 0xcc00;
  bVar1 = IO8(0x425);
  IO8(0x425) = bVar1 | 0x10;
  return;
}

/* @k10d copy_two_globals_and_set_flag @ 0x000efc92
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies two 16-bit values from DAT_0003f3de/df into globals and sets bit 3 of
 *   DAT_00000425.
 * summary:
 *   The function performs a small block of global assignments: DAT_0003c1ff and
 *   DAT_00000144 are set to DAT_0003f3df, DAT_00000142 is set to DAT_0003f3de, and
 *   _DAT_00000146 is set to 0xcc00. It then ORs bit 3 (value 8) into DAT_00000425. No MMIO,
 *   no callees, no branching.
 * @end */
void __attribute__((noinline, noipa)) copy_two_globals_and_set_flag(void)

{
  byte bVar1;
  
  IO8(0x3c1ff) = IO8(0x3f3df);
  IO16(0x146) = 0xc00;
  IO16(0x142) = (ushort)IO8(0x3f3de);
  IO16(0x144) = (ushort)IO8(0x3f3df);
  IO16(0x146) = 0xcc00;
  bVar1 = IO8(0x425);
  IO8(0x425) = bVar1 | 8;
  return;
}

/* @k10d increment_and_clear_flag @ 0x000efccc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Increments a counter and, upon reaching 0x19, clears bit 2 of a global and calls a
 *   helper.
 * summary:
 *   The function increments the global _DAT_0003c1fc. If the counter is below 0x19 and
 *   DAT_0003c1ff is greater than 1, it decrements DAT_0003c1ff and updates DAT_00000144 and
 *   DAT_00000142. When the counter equals 0x19, it clears bit 2 of DAT_00000425 and calls
 *   me_write_5_1. The specific roles of the globals and the callee are not
 *   determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) increment_and_clear_flag(void)

{
  byte bVar1;
  
  IO16(0x3c1fc) = IO16(0x3c1fc) + 1;
  if ((IO16(0x3c1fc) < 0x19) && (1 < IO8(0x3c1ff))) {
    IO8(0x3c1ff) = IO8(0x3c1ff) - 1;
    IO16(0x142) = (ushort)IO8(0x3f3de);
    IO16(0x144) = (ushort)IO8(0x3c1ff);
  }
  if (IO16(0x3c1fc) == 0x19) {
    bVar1 = IO8(0x425);
    IO8(0x425) = bVar1 & 0xf7;
    me_write_5_1();
  }
  return;
}

/* @k10d run_gated_state_loop @ 0x000efd1e
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Executes a multi-step loop gated by a state flag and a counter, calling a series of
 *   unverified functions.
 * summary:
 *   The function checks a counter and a bit in DAT_0003c038. If active, it sets bit 0 of
 *   DAT_0003c023 and enters a loop that calls a series of unverified functions, waits for
 *   bit 6 of DAT_000000ed, and clears it. It exits the loop if FUN_000efee0 returns non-
 *   zero or the counter reaches zero. Finally, it clears bit 0 of DAT_0003c023 and returns
 *   a status flag.
 * @end */
uint32_t __attribute__((noinline, noipa)) run_gated_state_loop(void)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  short sStack_16;
  
  uVar4 = 0;
  set_flag_from_byte_state(&sStack_16);
  if ((sStack_16 != 0) && ((BITS8(0x3c038).b5 == 0))) {
    IO8(0x3c023) = IO8(0x3c023) | 1;
    pa_write_3c021_1();
    clear_and_reset_flag_bytes();
    uVar2 = IO8(0x3c447);
    __EI();
    IO8(0xdb) = 0x1f;
    IO16(0xd8) = 0;
    IO16(0xea) = 0x7a12;
    IO16(0xec) = 1;
    IO8(0xdb) = 0xb;
    while (sStack_16 != 0) {
      sStack_16 = sStack_16 + -1;
      set_flag_if_conditions_met(&sStack_16);
      cc_conditional_power_read_shifted(sStack_16);
      cc_dispatch_on_flag_bits(sStack_16);
      update_low_address_byte_state();
      configure_timer_channels();
      pa_set_3c086_b2();
      update_two_counter_deltas();
      cc_update_camera_state_flags();
      iVar3 = lbus_check_exit_condition(uVar2);
      if (iVar3 != 0) {
        uVar4 = 1;
        break;
      }
      afs_dispatch_state_transition_3();
      pa_set_3c022_b2();
      lens_call_four_helpers_seq1();
      afs_dispatch_status_and_write_nibbles();
      process_camera_state_flags_000c4a56();
      afs_dispatch_mode_transition_sequence();
      if ((BITS8(0x3f504).b2 != 0)) {
        cc_process_pending_event_flags();
        poll_keypad_until_release();
      }
      check_state_and_dispatch();
      cc_dispatch_state_transition(0);
      sm_process_state_flags_and_dispatch();
      afs_dispatch_mode_transition_3(1,0);
      if (((IO8(0x3c023) & 4) == 0) && ((BITS8(0x3f50e).b0 != 0))) {
        IO8(0x3c054) = 0xff;
        IO8(0x96) = 0xff;
      }
      else {
        update_value_if_flags_set();
      }
      process_pending_state_flags();
      bVar1 = IO8(0xed);
      while ((bVar1 & 0x40) == 0) {
        afs_update_state_flag_and_dispatch();
        bVar1 = IO8(0xed);
      }
      bVar1 = IO8(0xed);
      IO8(0xed) = bVar1 & 0xbf;
      increment_state_counters();
    }
    pa_set_3_b3();
    check_flag_and_call_sub();
    pa_write_6_3();
    iVar3 = afs_set_flag_and_call_helper();
    if (iVar3 != 0) {
      cc_call_d5642_with_100();
    }
    IO8(0x3c023) = IO8(0x3c023) & 0xfe;
  }
  return uVar4;
}

/* @k10d set_flag_from_byte_state @ 0x000efe98
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes 0 or 0x60 to the first word of param_1 based on the value of DAT_0003c447.
 * summary:
 *   The function initializes the first 16-bit field of param_1 to 0. It then checks the
 *   global byte DAT_0003c447; if it equals 0x02 (and is not 0x03, which is redundant), it
 *   overwrites the field with 0x60. No other side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) set_flag_from_byte_state(uint16_t *param_1)

{
  *param_1 = 0;
  if (IO8(0x3c447) == '\x02') {
    *param_1 = 0x60;
  }
  return;
}

/* @k10d set_flag_if_conditions_met @ 0x000efeb2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Sets the low nibble of a ushort to 0x10 if several global flag bits are clear and the
 *   value is below 0x10.
 * summary:
 *   Checks four global flag bits (DAT_0003c036 bit 0, DAT_0003c58b bits 1, 6, 7) and the
 *   input value. If all flags are clear and *param_1 < 0x10, it masks the low 2 bits and
 *   adds 0x10. No callees are invoked. The role of the global flags is not determinable
 *   from this code alone.
 * @end */
void __attribute__((noinline, noipa)) set_flag_if_conditions_met(ushort *param_1)

{
  if (((((BITS8(0x3c036).b0 == 0)) && ((BITS8(0x3c58b).b1 == 0))) && ((BITS8(0x3c58b).b6 == 0))) &&
     (((BITS8(0x3c58b).b7 == 0) && (*param_1 < 0x10)))) {
    *param_1 = *param_1 & 3;
    *param_1 = *param_1 + 0x10;
  }
  return;
}

/* @k10d lbus_check_exit_condition @ 0x000efee0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) lbus_check_exit_condition(uint param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if (((((IO8(0x3c447) == param_1) && (iVar2 = pa_set_3c030_b2(), iVar2 == 0)) &&
       ((BITS8(0x3c021).b1 == 0))) &&
      ((iVar2 = pa_set_3c066_b4_2(), iVar2 == 0 && ((BITS8(0x3c198).b4 == 0))))) &&
     ((BITS8(0x3c02f).b0 == 0))) {
    if (((BITS8(0x3f3e1).b7 == 0)) &&
       ((bVar1 = IO8(0x5), (bVar1 & 4) != 0 || (iVar2 = pa_check_flag_bits_3c395(), iVar2 != 0)))) {
      IO8(0x3c022) = IO8(0x3c022) & 0xbf;
      uVar3 = 1;
    }
  }
  else {
    IO8(0x3c022) = IO8(0x3c022) & 0xbf;
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d poll_status_flag_with_timeout @ 0x000eff50
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Polls a status flag in a loop with a timeout, calling helper functions each iteration.
 * summary:
 *   Checks a mode byte and flag bit to determine if a polling sequence should run. If
 *   active, it sets a local flag, initializes several global state variables, and enters a
 *   loop that decrements a counter (0x10 or 0x18 iterations). Each iteration calls
 *   cc_conditional_power_read_shifted and cc_dispatch_on_flag_bits, then checks cc_write_masked_fields_and_check_flags. If that
 *   returns non-zero, it calls cc_update_camera_state_flags and exits with success. Otherwise,
 *   it waits for a bit in DAT_000000ed to be set, with a timeout mechanism involving
 *   update_status_flags_and_counters_000de274. Finally, it calls cleanup functions and
 *   clears the local flag.
 * @end */
uint32_t __attribute__((noinline, noipa)) poll_status_flag_with_timeout(void)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  if ((IO8(0x3c447) == '\x03') || ((IO8(0x3c447) == '\x05' && ((BITS8(0x3c022).b6 != 0))))) {
    BITS8(0x3c023).b0 = 1;
    pa_write_3c021_1();
    BITS8(0x401).b2 = 0;
    sVar3 = 0x10;
    if ((IO8(0x3c447) == '\x05') && ((BITS8(0x3c022).b6 != 0))) {
      sVar3 = 0x18;
    }
    IO8(0xdb) = 0x1f;
    IO16(0xd8) = 0;
    IO16(0xea) = 0x7a12;
    IO16(0xec) = 1;
    IO8(0xdb) = 0xb;
    while (sVar3 != 0) {
      sVar3 = sVar3 + -1;
      cc_conditional_power_read_shifted(sVar3);
      cc_dispatch_on_flag_bits(sVar3);
      iVar2 = cc_write_masked_fields_and_check_flags();
      if (iVar2 != 0) {
        cc_update_camera_state_flags();
        uVar4 = 1;
        break;
      }
      bVar1 = IO8(0xed);
      while ((bVar1 & 0x40) == 0) {
        if ((((BITS8(0x3f3e1).b0 == 0)) && ((BITS8(0x3c396).b4 == 0))) &&
           (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
          bVar1 = IO8(0x4f);
          IO8(0x4f) = bVar1 & 0xfb;
          afs_update_status_flags_and_counters(1000);
        }
        bVar1 = IO8(0xed);
      }
      bVar1 = IO8(0xed);
      IO8(0xed) = bVar1 & 0xbf;
    }
    check_flag_and_call_sub();
    pa_write_6_3();
    BITS8(0x3c023).b0 = 0;
  }
  return uVar4;
}
