/* motor_eeprom_ops_6.c - Companion Motor/EEPROM Operations Part 6 (0xed6a6..0xedfdc)
 * Consolidated from 25 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'motor'/'eeprom' only in module prefix, functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d clear_bit1_of_dat_00000005 @ 0x000ed6a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls FUN_000ed66c then clears bit 1 of the global DAT_00000005.
 * summary:
 *   The function invokes the single callee FUN_000ed66c, then performs a bitwise AND of
 *   DAT_00000005 with 0xef, which clears bit 1 (value 0x02) while leaving all other bits
 *   unchanged. No other side effects or MMIO accesses are visible in the pseudocode.
 * @end */
void me_write_5_2(void)

{
  byte bVar1;
  
  me_set_f_b3();
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0xef;
  return;
}

/* @k10d clear_bit_23_after_call @ 0x000ed6b4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calls FUN_000ed66c then clears bit 23 of the 32-bit value at DAT_00000005.
 * summary:
 *   Invokes the single callee FUN_000ed66c, then performs a bitwise AND with 0xe7ffffff on
 *   the global at DAT_00000005, which clears bit 23 (0x08000000) while preserving all other
 *   bits. The CONCAT13 idiom indicates a 32-bit read-modify-write on a global variable. No
 *   other side effects are visible in the pseudocode.
 * @end */
void clear_bit_23_after_call(void)

{
  byte bVar1;
  
  me_set_f_b3();
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0xe7;
  return;
}

/* @k10d FUN_000ed6c8 @ 0x000ed6c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_write_f_1(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xf);
  IO8(0xf) = bVar1 & 0xe7;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 | 0x18;
  cc_busy_wait_on_mode_flag(0x14);
  return;
}

/* @k10d clear_bit_5_of_dat_00000005 @ 0x000ed6ee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls FUN_000ed6c8 then clears bit 5 of the global DAT_00000005.
 * summary:
 *   The function first invokes FUN_000ed6c8, whose role is unknown. It then performs a
 *   bitwise AND of DAT_00000005 with 0xef, which clears bit 5 (value 0x20) while preserving
 *   all other bits. No other side effects or MMIO operations are visible in the pseudocode.
 * @end */
void me_write_5_3(void)

{
  byte bVar1;
  
  me_write_f_1();
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0xef;
  return;
}

/* @k10d clear_bit3_of_dat_00000005 @ 0x000ed6fc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls FUN_000ed6c8 then clears bit 3 of the global DAT_00000005.
 * summary:
 *   The function invokes the callee FUN_000ed6c8 and then performs a bitwise AND with 0xf7
 *   on DAT_00000005, which clears bit 3 (value 0x08) of that global variable. No other side
 *   effects or MMIO operations are visible in the pseudocode. The role of DAT_00000005 and
 *   FUN_000ed6c8 is not determinable from the provided information.
 * @end */
void me_write_5_4(void)

{
  byte bVar1;
  
  me_write_f_1();
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0xf7;
  return;
}

/* @k10d FUN_000ed70a @ 0x000ed70a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_write_5_5(void)

{
  byte bVar1;
  
  me_write_f_1();
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0xe7;
  return;
}

/* @k10d FUN_000ed71e @ 0x000ed71e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_write_f_2(void)

{
  byte bVar1;
  
  me_set_f_b3();
  bVar1 = IO8(0xf);
  IO8(0xf) = bVar1 | 0x18;
  return;
}

/* @k10d copy_and_mask_four_bytes @ 0x000ed732
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies four byte ae_values to a destination block and then masks/sets bits in the source
 *   bytes.
 * summary:
 *   The function reads four bytes from DAT_00000401, DAT_00000501, DAT_00000403, and
 *   DAT_00000503, storing them into DAT_0003c208, DAT_0003c20a, DAT_0003c209, and
 *   DAT_0003c20b respectively. It then modifies the original source bytes by applying
 *   bitwise AND and OR operations with constants 0x50, 0xaf, 0x9f, and 0x60. No callees are
 *   invoked, and the role of the specific data registers is not determinable from the
 *   pseudocode alone.
 * @end */
void copy_and_mask_four_bytes(void)

{
  byte bVar1;
  
  IO8(0x3c208) = IO8(0x401);
  IO8(0x3c20a) = IO8(0x501);
  IO8(0x3c209) = IO8(0x403);
  IO8(0x3c20b) = IO8(0x503);
  bVar1 = IO8(0x401);
  IO8(0x401) = bVar1 & 0x50;
  bVar1 = IO8(0x501);
  IO8(0x501) = bVar1 | 0xaf;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 & 0x9f;
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 | 0x60;
  return;
}

/* @k10d copy_four_bytes_between_dat @ 0x000ed784
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies four 16-bit ae_values from DAT_0003c208-0003c20b to DAT_00000401-00000503.
 * summary:
 *   The function performs four direct 16-bit assignments, moving ae_values from the source
 *   block at 0x0003c208 to the destination block at 0x00000401. No callees are invoked and
 *   no control flow is present. The specific roles of the DAT globals are not determinable
 *   from the pseudocode alone.
 * @end */
void copy_four_bytes_between_dat(void)

{
  IO8(0x401) = IO8(0x3c208);
  IO8(0x501) = IO8(0x3c20a);
  IO8(0x403) = IO8(0x3c209);
  IO8(0x503) = IO8(0x3c20b);
  return;
}

/* @k10d FUN_000ed7b6 @ 0x000ed7b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_write_3c207(void)

{
  IO8(0x3c207) = IO8(0x3c007);
  write_masked_field_and_call_two_routines(6,0xf);
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0xdf | 0x50);
  return;
}

/* @k10d copy_and_send_two_values @ 0x000ed7ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies DAT_0003c207 into DAT_0003c007 and sends both ae_values via
 *   write_masked_field_and_call_two_routines with fixed first arguments.
 * summary:
 *   The function performs a simple copy of the global DAT_0003c207 into DAT_0003c007. It
 *   then calls write_masked_field_and_call_two_routines twice: first with arguments (6,
 *   DAT_0003c207), and second with arguments (0x15, (DAT_0003c006 & 0x9f) | 0x10). The role
 *   of write_masked_field_and_call_two_routines and the specific globals is not
 *   determinable from the provided information.
 * @end */
void copy_and_send_two_values(void)

{
  IO8(0x3c007) = IO8(0x3c207);
  write_masked_field_and_call_two_routines(6,IO8(0x3c207));
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0x9f | 0x10);
  return;
}

/* @k10d call_e31d6_with_0x1b_and_low_nibble @ 0x000ed822
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls write_masked_field_and_call_two_routines with constant 0x1b and the low nibble of
 *   DAT_0003c00c.
 * summary:
 *   The function extracts the lower 4 bits of the global DAT_0003c00c and passes them as
 *   the second argument to write_masked_field_and_call_two_routines, along with the
 *   constant 0x1b. It performs no other operations and returns immediately. The role of
 *   write_masked_field_and_call_two_routines and DAT_0003c00c is not specified in the
 *   provided context.
 * @end */
void call_e31d6_with_0x1b_and_low_nibble(void)

{
  write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c) & 0xf);
  return;
}

/* @k10d call_e30ec_with_e_and_dat_3c010 @ 0x000ed83c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls write_byte_to_ram_and_call_two_routines with argument 0xe and the global
 *   _DAT_0003c010.
 * summary:
 *   This function is a one-line wrapper that invokes
 *   write_byte_to_ram_and_call_two_routines, passing the constant 0xe and the address of
 *   _DAT_0003c010. It has no other logic, local state, or side effects beyond that single
 *   call. The role of write_byte_to_ram_and_call_two_routines and _DAT_0003c010 is not
 *   established from the provided information.
 * @end */
void call_e30ec_with_e_and_dat_3c010(void)

{
  write_byte_to_ram_and_call_two_routines(0xe,IO16(0x3c010));
  return;
}

/* @k10d call_e31d6_with_0x1c @ 0x000ed850
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls write_masked_field_and_call_two_routines with arguments 0x1c and DAT_0003c00d.
 * summary:
 *   This function is a thin wrapper that invokes write_masked_field_and_call_two_routines,
 *   passing the constant 0x1c as the first argument and the global DAT_0003c00d as the
 *   second. It returns immediately after the call. The specific role of
 *   write_masked_field_and_call_two_routines and the meaning of the arguments are not
 *   determinable from the provided pseudocode and callee list.
 * @end */
void call_e31d6_with_0x1c(void)

{
  write_masked_field_and_call_two_routines(0x1c,IO8(0x3c00d));
  return;
}

/* @k10d clear_low_nibble_and_write @ 0x000ed864
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears the low nibble of DAT_0003c00d and writes the result with bit 3 set via
 *   write_masked_field_and_call_two_routines.
 * summary:
 *   The function masks DAT_0003c00d with 0xf0 to zero the lower four bits, then ORs in 0x8.
 *   It passes 0xc and the modified value to write_masked_field_and_call_two_routines. The
 *   role of DAT_0003c00d and write_masked_field_and_call_two_routines is not established by
 *   the provided context.
 * @end */
void clear_low_nibble_and_write(void)

{
  IO8(0x3c00d) = IO8(0x3c00d) & 0xf0;
  write_masked_field_and_call_two_routines(0xc,IO8(0x3c00d) | 8);
  return;
}

/* @k10d FUN_000ed88e @ 0x000ed88e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_write_3c00d(void)

{
  IO8(0x3c00d) = IO8(0x3c00d) & 0xf4;
  write_masked_field_and_call_two_routines(0xc,IO8(0x3c00d) | 8);
  return;
}

/* @k10d FUN_000ed8b8 @ 0x000ed8b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_read_3c00b_1(void)

{
  write_masked_field_and_call_two_routines(0x1a,IO8(0x3c00b) | 0x10);
  return;
}

/* @k10d clear_bit_in_dat_0003c00b @ 0x000ed8d2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears bit 4 of DAT_0003c00b and passes the result to
 *   write_masked_field_and_call_two_routines with argument 0x1a.
 * summary:
 *   The function reads the global DAT_0003c00b, masks it with 0xef to clear bit 4, and
 *   calls write_masked_field_and_call_two_routines with the constant 0x1a and the masked
 *   value. No other side effects are visible in the pseudocode. The role of DAT_0003c00b
 *   and write_masked_field_and_call_two_routines is not established by the provided
 *   information.
 * @end */
void me_read_3c00b_2(void)

{
  write_masked_field_and_call_two_routines(0x1a,IO8(0x3c00b) & 0xef);
  return;
}

/* @k10d clear_bit_3_of_global_a @ 0x000ed8ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 3 of the global variable at address 0x0000000a.
 * summary:
 *   The function performs a bitwise AND operation on the global variable DAT_0000000a with
 *   the mask 0xdf (0b11011111). This operation specifically clears bit 3 (value 0x08) while
 *   leaving all other bits unchanged. No other side effects or memory accesses are present.
 * @end */
void clear_bit_3_of_global_a(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0xdf;
  return;
}

/* @k10d set_bit5_in_global_flag @ 0x000ed8f4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 5 (0x20) of the global variable at 0x0000000a.
 * summary:
 *   The function performs a single read-modify-write operation on the global variable
 *   DAT_0000000a, ORing it with the constant 0x20 to set bit 5. It has no other side
 *   effects, no callees, and no return value. The role of DAT_0000000a is not determinable
 *   from the provided pseudocode.
 * @end */
void set_bit5_in_global_flag(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x20;
  return;
}

/* @k10d compute_sixteen_byte_table @ 0x000ed9fa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Populates a 16-byte region with ae_values derived from a base counter and fixed
 *   multipliers.
 * summary:
 *   The function checks a mode flag (DAT_0003c25b) and, if it is 1 or 2, calls
 *   unsigned_divide sixteen times. Each call multiplies a base value (DAT_0003f3e8 or
 *   DAT_0003f3e9) by one of four constants (0x3b6, 0x3aa, 0x391, 0x3b1, 0x370) and adds 1
 *   or -1 to the result before storing it in consecutive bytes. The specific pattern of
 *   multipliers and the use of a counter suggest a lookup table or state machine
 *   initialization, but the exact purpose of the resulting bytes is not determinable from
 *   the pseudocode alone.
 * @end */
void compute_sixteen_byte_table(void)

{
  signed char cVar1;
  
  if (IO8(0x3c25b) == '\x01') {
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3b6,1000);
    IO8(0x3c230) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3aa,1000);
    IO8(0x3c231) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x391,1000);
    IO8(0x3c232) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3b6,1000);
    IO8(0x3c234) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3aa,1000);
    IO8(0x3c235) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x391,1000);
    IO8(0x3c236) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3b6,1000);
    IO8(0x3c238) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3aa,1000);
    IO8(0x3c239) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x391,1000);
    IO8(0x3c23a) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3b6,1000);
    IO8(0x3c23c) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3aa,1000);
    IO8(0x3c23d) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x391,1000);
    IO8(0x3c23e) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3b6,1000);
    IO8(0x3c22c) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3aa,1000);
    IO8(0x3c22d) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x391,1000);
    IO8(0x3c22e) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x3b1,1000);
    IO8(0x3c23f) = cVar1 + -1;
    cVar1 = unsigned_divide((uint)IO8(0x3f3e8) * 0x370,1000);
    IO8(0x3c254) = cVar1 + '\x01';
  }
  if (IO8(0x3c25b) == '\x02') {
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3b6,1000);
    IO8(0x3c230) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3aa,1000);
    IO8(0x3c231) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x391,1000);
    IO8(0x3c232) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3b6,1000);
    IO8(0x3c234) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3aa,1000);
    IO8(0x3c235) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x391,1000);
    IO8(0x3c236) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3b6,1000);
    IO8(0x3c238) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3aa,1000);
    IO8(0x3c239) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x391,1000);
    IO8(0x3c23a) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3b6,1000);
    IO8(0x3c23c) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3aa,1000);
    IO8(0x3c23d) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x391,1000);
    IO8(0x3c23e) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3b6,1000);
    IO8(0x3c22c) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3aa,1000);
    IO8(0x3c22d) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x391,1000);
    IO8(0x3c22e) = cVar1 + '\x01';
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x3b1,1000);
    IO8(0x3c23f) = cVar1 + -1;
    cVar1 = unsigned_divide((uint)IO8(0x3f3e9) * 0x370,1000);
    IO8(0x3c255) = cVar1 + '\x01';
  }
  return;
}

/* @k10d dispatch_event_by_code_000ede2c @ 0x000ede2c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears two flag bits in global state and dispatches to a handler based on the event
 *   code in param_1.
 * summary:
 *   The function masks bit 7 of DAT_0000000a and bit 2 of DAT_00000405, calls
 *   call_subroutine_with_arg_9 and cc_wait_for_mode_flag_and_toggle(10), then uses a switch statement on
 *   param_1 to call one of 21 different handler functions. The specific roles of the
 *   handlers and the meaning of the event codes are not determinable from the provided
 *   pseudocode and unverified callee names.
 * @end */
void me_set_a_b7(uint32_t param_1)

{
  byte bVar1;
  
  BITS8(0xa).b7 = 0;
  call_subroutine_with_arg_9();
  bVar1 = IO8(0x405);
  IO8(0x405) = bVar1 & 0xfb;
  cc_wait_for_mode_flag_and_toggle(10);
  switch(param_1) {
  case 2:
    initialize_and_wait_for_state();
    break;
  case 4:
    lbus_toggle_bit_flags_and_wait();
    break;
  case 5:
    me_set_401_b0();
    break;
  case 8:
    wait_for_flag_transition();
    break;
  case 9:
    lbus_toggle_bit_wait_flag_e();
    break;
  case 10:
    lbus_toggle_bit_wait_flag_c();
    break;
  case 0xb:
    lbus_toggle_bit_wait_flag_d();
    break;
  case 0xc:
    wait_for_bit2_toggle();
    break;
  case 0xd:
    lbus_toggle_bit_wait_flag_a();
    break;
  case 0xe:
    wait_for_bit_toggle();
    break;
  case 0xf:
    lbus_toggle_bit_wait_flag_b();
    break;
  case 0x14:
    afs_toggle_bit_in_global_flags();
    break;
  case 0x18:
    wait_for_bit4_toggle();
    break;
  case 0x19:
    lbus_toggle_bit_wait_flag_f();
    break;
  case 0x1a:
    wait_for_bit_toggle_sequence();
    break;
  case 0x1b:
    toggle_bit_7_and_wait();
    break;
  case 0x1c:
    afs_accumulate_and_threshold_and_notify();
    break;
  case 0x1d:
    afs_toggle_gpio_pin_4();
    break;
  case 0x1e:
    lbus_poll_and_dispatch_b();
    break;
  case 0x1f:
    afs_update_status_and_dispatch_subcalls();
    break;
  default:
    break;
  }
  return;
}

/* @k10d initialize_and_wait_for_state @ 0x000edef8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Initializes a 1024-entry buffer, counts valid entries, and waits for a specific bit in
 *   a status register.
 * summary:
 *   The function first clears a counter and a flag bit in a global variable. It then
 *   iterates 1024 times, calling check_and_run_two_routines with an incrementing index and
 *   a constant value 0xa55a. It performs a second 1024-iteration loop, calling me_fn_0e9fd2
 *   and incrementing a counter if the result is not -0x5aa6. Finally, it calls
 *   toggle_bit7_with_delay five times, sets bit 7 of DAT_0000000a, and enters two busy-wait
 *   loops polling bit 2 of DAT_00000005 while calling toggle_bit7_with_delay, finally
 *   clearing bit 7 of DAT_0000000a.
 * @end */
void __attribute__((noipa)) initialize_and_wait_for_state(void)

{
  byte bVar1;
  
  IO16(0x3c1e8) = 0;
  BITS8(0x0).b7 = 0;
  IO16(0x3c21a) = 0;
  do {
    check_and_run_two_routines(IO16(0x3c21a),0xa55a);
    IO16(0x3c21a) = IO16(0x3c21a) + 1;
  } while (IO16(0x3c21a) < 0x400);
  IO16(0x3c21a) = 0;
  do {
    IO16(0x3c21e) = me_clear_flags_update_status_reverse_bits(IO16(0x3c21a));
    if (IO16(0x3c21e) != 0xa55a) {
      IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
    }
    IO16(0x3c21a) = IO16(0x3c21a) + 1;
  } while (IO16(0x3c21a) < 0x400);
  bVar1 = 0;
  do {
    toggle_bit7_with_delay();
    bVar1 = bVar1 + 1;
  } while (bVar1 < 5);
  BITS8(0xa).b7 = 1;
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) == 0) {
    toggle_bit7_with_delay();
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) != 0) {
    toggle_bit7_with_delay();
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  return;
}

/* @k10d toggle_bit7_with_delay @ 0x000edfa2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bit 7 of a RAM byte, waits, clears bit 7, and waits again.
 * summary:
 *   The function checks if global _DAT_0003c1e8 is zero. If so, it sets bit 7 (0x80) of
 *   bRam00000000, calls busy_wait_on_mode_flag with argument 500, clears bit 7 (0x7f mask),
 *   and calls busy_wait_on_mode_flag with argument 500 again. This pattern suggests a timed
 *   pulse or toggle operation on a status or control flag.
 * @end */
void toggle_bit7_with_delay(void)

{
  byte bVar1;
  
  if (IO16(0x3c1e8) == 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  cc_busy_wait_on_mode_flag(500);
  if (IO16(0x3c1e8) == 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  cc_busy_wait_on_mode_flag(500);
  return;
}

/* @k10d toggle_bit_flags_and_wait_000edfdc @ 0x000edfdc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets and clears specific bits in global flag variables while polling a status bit with
 *   a delay loop.
 * summary:
 *   The function saves the current state of several global bytes (DAT_00000004-0x0000000b,
 *   DAT_00000401-0x00000427), then modifies them by ORing and ANDing specific bit masks. It
 *   calls clear_bit2_of_dat_00000005, executes a fixed 5-iteration loop calling
 *   increment_counter_and_toggle_flags, and then polls DAT_00000005 bit 2 (value 4) in two
 *   separate while loops, calling increment_counter_and_toggle_flags during the wait.
 *   Finally, it restores the original ae_values of the modified globals and calls
 *   FUN_000ed66c.
 * @end */
void __attribute__((noipa)) me_set_401_b0(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined1 uVar13;
  undefined1 uVar14;
  byte bVar15;
  
  uVar6 = IO8(0x401);
  uVar1 = IO8(0x1);
  uVar7 = IO8(0x402);
  uVar2 = IO8(0x2);
  uVar11 = IO8(0x422);
  uVar8 = IO8(0x404);
  uVar3 = IO8(0x4);
  uVar12 = IO8(0x424);
  uVar9 = IO8(0x406);
  uVar4 = IO8(0x6);
  uVar13 = IO8(0x426);
  uVar10 = IO8(0x407);
  uVar5 = IO8(0x7);
  uVar14 = IO8(0x427);
  BITS8(0x401).b0 = 1;
  BITS8(0x401).b1 = 1;
  BITS8(0x401).b3 = 1;
  BITS8(0x401).b4 = 1;
  BITS8(0x401).b5 = 1;
  BITS8(0x401).b6 = 1;
  BITS8(0x401).b7 = 1;
  BITS8(0x402).b3 = 1;
  BITS8(0x402).b4 = 1;
  BITS8(0x402).b5 = 1;
  BITS8(0x402).b6 = 1;
  BITS8(0x6).b5 = 1;
  BITS8(0x407).b0 = 1;
  BITS8(0x407).b1 = 1;
  BITS8(0x407).b2 = 1;
  BITS8(0x407).b3 = 1;
  bVar15 = IO8(0x422);
  IO8(0x422) = bVar15 & 0x97;
  bVar15 = IO8(0x424);
  IO8(0x424) = bVar15 & 0xf7;
  BITS8(0x404).b3 = 1;
  BITS8(0xb).b0 = 1;
  IO16(0x3c1e8) = 0;
  me_write_5_1();
  bVar15 = 0;
  do {
    increment_counter_and_toggle_flags();
    bVar15 = bVar15 + 1;
  } while (bVar15 < 5);
  BITS8(0xa).b7 = 1;
  bVar15 = IO8(0x5);
  while ((bVar15 & 4) == 0) {
    increment_counter_and_toggle_flags();
    bVar15 = IO8(0x5);
  }
  bVar15 = IO8(0x5);
  while ((bVar15 & 4) != 0) {
    increment_counter_and_toggle_flags();
    bVar15 = IO8(0x5);
  }
  BITS8(0xa).b7 = 0;
  me_set_f_b3();
  bVar15 = IO8(0xb);
  IO8(0xb) = bVar15 & 0xfe;
  IO8(0x401) = uVar6;
  IO8(0x1) = uVar1;
  IO8(0x402) = uVar7;
  IO8(0x2) = uVar2;
  IO8(0x422) = uVar11;
  IO8(0x404) = uVar8;
  IO8(0x4) = uVar3;
  IO8(0x424) = uVar12;
  IO8(0x406) = uVar9;
  IO8(0x6) = uVar4;
  IO8(0x426) = uVar13;
  IO8(0x407) = uVar10;
  IO8(0x7) = uVar5;
  IO8(0x427) = uVar14;
  return;
}
