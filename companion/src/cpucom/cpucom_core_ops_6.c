/* cpucom_core_ops_6.c - Companion CPUCOM Core Part 6 (0xd6342..0xd651e)
 * Consolidated from 30 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (cc_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d FUN_000d6342 @ 0x000d6342
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_aq(void)

{
  cc_toggle_bit_and_call_two_routines(0xba);
  return;
}


/* @k10d FUN_000d6350 @ 0x000d6350
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_ar(void)

{
  cc_toggle_bit_and_call_two_routines(0xbb);
  return;
}


/* @k10d FUN_000d635e @ 0x000d635e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_as(void)

{
  cc_toggle_bit_and_call_two_routines(0xbc);
  return;
}


/* @k10d FUN_000d636c @ 0x000d636c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_at(void)

{
  cc_toggle_bit_and_call_two_routines(0xbd);
  return;
}


/* @k10d FUN_000d637a @ 0x000d637a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_au(void)

{
  cc_toggle_bit_and_call_two_routines(0xbe);
  return;
}


/* @k10d FUN_000d6388 @ 0x000d6388
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_av(void)

{
  cc_toggle_bit_and_call_two_routines(0xbf);
  return;
}


/* @k10d FUN_000d6396 @ 0x000d6396
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_aw(void)

{
  cc_toggle_bit_and_call_two_routines(0xc0);
  return;
}


/* @k10d call_d5afc_with_0xc1 @ 0x000d63a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes toggle_bit_and_call_two_routines with the constant argument 0xc1 and returns.
 * summary:
 *   The function is a one-line wrapper that passes the immediate value 0xc1 to
 *   toggle_bit_and_call_two_routines. No other registers, memory, or state are touched. The
 *   role of toggle_bit_and_call_two_routines is unknown, so the semantic meaning of this
 *   call cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_d5afc_with_0xc1(void)

{
  cc_toggle_bit_and_call_two_routines(0xc1);
  return;
}


/* @k10d FUN_000d63b2 @ 0x000d63b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_ax(void)

{
  cc_toggle_bit_and_call_two_routines(0xc2);
  return;
}


/* @k10d call_subroutine_with_arg_0xc3 @ 0x000d63c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls toggle_bit_and_call_two_routines with the constant argument 0xc3 and returns.
 * summary:
 *   This function is a one-line wrapper that invokes toggle_bit_and_call_two_routines
 *   passing the immediate value 0xc3. It has no other logic, side effects, or state
 *   manipulation. The role of toggle_bit_and_call_two_routines is unknown, so the specific
 *   behavior of this wrapper cannot be determined beyond the call itself.
 * @end */
void __attribute__((noinline, noipa)) cc_call_subroutine_with_arg_0xc3(void)

{
  cc_toggle_bit_and_call_two_routines(0xc3);
  return;
}


/* @k10d FUN_000d63ce @ 0x000d63ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_ay(void)

{
  cc_toggle_bit_and_call_two_routines(0xc4);
  return;
}


/* @k10d call_d5afc_with_0xc5 @ 0x000d63dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls toggle_bit_and_call_two_routines with the constant argument 0xc5 and returns.
 * summary:
 *   This function is a one-line wrapper that invokes toggle_bit_and_call_two_routines with
 *   the immediate value 0xc5. No other operations, memory accesses, or side effects are
 *   visible in the pseudocode. The role of toggle_bit_and_call_two_routines is unknown, so
 *   the specific behavior of this wrapper cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_d5afc_with_0xc5(void)

{
  cc_toggle_bit_and_call_two_routines(0xc5);
  return;
}


/* @k10d FUN_000d63ea @ 0x000d63ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_az(void)

{
  cc_toggle_bit_and_call_two_routines(0xc6);
  return;
}


/* @k10d FUN_000d63f8 @ 0x000d63f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_ba(void)

{
  cc_toggle_bit_and_call_two_routines(199);
  return;
}


/* @k10d FUN_000d6406 @ 0x000d6406
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_bb(void)

{
  cc_toggle_bit_and_call_two_routines(200);
  return;
}


/* @k10d FUN_000d6414 @ 0x000d6414
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_bc(void)

{
  cc_toggle_bit_and_call_two_routines(0xc9);
  return;
}


/* @k10d FUN_000d6422 @ 0x000d6422
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_bd(void)

{
  cc_toggle_bit_and_call_two_routines(0xca);
  return;
}


/* @k10d call_d5afc_with_0xcb @ 0x000d6430
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes toggle_bit_and_call_two_routines with the constant argument 0xcb.
 * summary:
 *   The function consists solely of a single call to toggle_bit_and_call_two_routines,
 *   passing the immediate value 0xcb. No other operations, side effects, or state
 *   modifications are visible in the pseudocode. The role of
 *   toggle_bit_and_call_two_routines is unknown, so the specific behavior of this wrapper
 *   cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_d5afc_with_0xcb(void)

{
  cc_toggle_bit_and_call_two_routines(0xcb);
  return;
}


/* @k10d FUN_000d643e @ 0x000d643e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_be(void)

{
  cc_toggle_bit_and_call_two_routines(0xcc);
  return;
}


/* @k10d FUN_000d644c @ 0x000d644c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_bf(void)

{
  cc_toggle_bit_and_call_two_routines(0xcf);
  return;
}


/* @k10d call_d5afc_with_0xd0 @ 0x000d645a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls toggle_bit_and_call_two_routines with the constant argument 0xd0.
 * summary:
 *   The function consists solely of a single call to toggle_bit_and_call_two_routines,
 *   passing the immediate value 0xd0. No other operations, side effects, or state
 *   modifications are visible in the pseudocode. The role of
 *   toggle_bit_and_call_two_routines is unknown, so the overall purpose cannot be
 *   determined beyond this mechanical call.
 * @end */
void __attribute__((noinline, noipa)) cc_call_d5afc_with_0xd0(void)

{
  cc_toggle_bit_and_call_two_routines(0xd0);
  return;
}


/* @k10d FUN_000d6468 @ 0x000d6468
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_bg(void)

{
  cc_toggle_bit_and_call_two_routines(0xd1);
  return;
}


/* @k10d FUN_000d6476 @ 0x000d6476
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_bh(void)

{
  cc_toggle_bit_and_call_two_routines(0xd2);
  return;
}


/* @k10d call_single_argument_function_000d6484 @ 0x000d6484
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls toggle_bit_and_call_two_routines with the constant argument 0xd3.
 * summary:
 *   The function consists solely of a call to toggle_bit_and_call_two_routines passing the
 *   immediate value 0xd3. No other operations, side effects, or state modifications are
 *   visible in the pseudocode. The role of toggle_bit_and_call_two_routines is unknown, so
 *   the specific behavior of this wrapper cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_single_argument_function_4(void)

{
  cc_toggle_bit_and_call_two_routines(0xd3);
  return;
}


/* @k10d FUN_000d6492 @ 0x000d6492
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_bi(void)

{
  cc_toggle_bit_and_call_two_routines(0xd4);
  return;
}


/* @k10d call_single_argument_wrapper_000d64a0 @ 0x000d64a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls toggle_bit_and_call_two_routines with the constant argument 0xd5 and returns.
 * summary:
 *   This function is a one-line wrapper that invokes toggle_bit_and_call_two_routines with
 *   the immediate value 0xd5. No other operations, memory accesses, or side effects are
 *   visible in the pseudocode. The role of toggle_bit_and_call_two_routines is unknown, so
 *   the specific behavior of this wrapper cannot be determined beyond the mechanical call.
 * @end */
void __attribute__((noinline, noipa)) cc_call_single_argument_wrapper_1(void)

{
  cc_toggle_bit_and_call_two_routines(0xd5);
  return;
}


/* @k10d call_d5afc_with_0xd6 @ 0x000d64ae
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls toggle_bit_and_call_two_routines with the constant argument 0xd6.
 * summary:
 *   The function consists solely of a single call to toggle_bit_and_call_two_routines,
 *   passing the immediate value 0xd6. No other operations, side effects, or state
 *   modifications are visible in the pseudocode. The role of
 *   toggle_bit_and_call_two_routines is unknown.
 * @end */
void __attribute__((noinline, noipa)) cc_call_d5afc_with_0xd6(void)

{
  cc_toggle_bit_and_call_two_routines(0xd6);
  return;
}


/* @k10d call_single_argument_function_000d64bc @ 0x000d64bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes toggle_bit_and_call_two_routines with the constant argument 0xd7.
 * summary:
 *   The function consists solely of a call to toggle_bit_and_call_two_routines passing the
 *   immediate value 0xd7. No other operations, side effects, or state modifications are
 *   visible in the pseudocode. The role of toggle_bit_and_call_two_routines is unknown, so
 *   the specific behavior of this wrapper cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_single_argument_function_5(void)

{
  cc_toggle_bit_and_call_two_routines(0xd7);
  return;
}


/* @k10d dispatch_state_handler_000d64ca @ 0x000d64ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads a state value from DAT_0003c31a and calls one of several handlers based on that
 *   value.
 * summary:
 *   The function calls shift_right_four_bits with DAT_0003c31a to obtain an integer state
 *   code. It then uses a switch statement to dispatch to different handler functions
 *   (FUN_000d5b38, set_bit2_if_param_is_0x50, dispatch_event_by_code_000d6552,
 *   call_function_from_table_000d65f4, call_function_from_table_000d671a,
 *   call_function_from_table_000d6732) depending on whether the state is 4, 5, 6, 7, 8-11,
 *   or 12-13. The specific behavior of each handler is unknown as their names are not
 *   verified.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_state_handler(void)

{
  undefined4 uVar1;
  
  uVar1 = cc_shift_right_four_bits(IO8(0x3c31a));
  switch(uVar1) {
  case 4:
    cc_init_globals_and_dispatch_event(IO8(0x3c31a));
    break;
  case 5:
    cc_set_bit2_if_param_is_0x50(IO8(0x3c31a));
    cc_init_globals_and_dispatch_event(IO8(0x3c31a));
    break;
  case 6:
    cc_dispatch_event_by_code(IO8(0x3c31a));
    break;
  case 7:
    cc_call_function_from_table(IO8(0x3c31a));
    break;
  case 8:
  case 9:
  case 10:
  case 0xb:
    cc_call_function_from_table_1(IO8(0x3c31a));
    break;
  case 0xc:
  case 0xd:
    cc_call_function_from_table_2(IO8(0x3c31a));
    break;
  default:
    break;
  }
  return;
}


/* @k10d shift_right_four_bits @ 0x000d651e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the input value shifted right by 4 bits.
 * summary:
 *   A one-line helper that takes param_1 and returns param_1 >> 4. No memory accesses, no
 *   callees, no side effects. The caller at 0x000d64ca uses the result, but the specific
 *   meaning of the shift (e.g. extracting a nibble) is not determinable from this function
 *   alone.
 * @end */
int __attribute__((noinline, noipa)) cc_shift_right_four_bits(int param_1)

{
  return param_1 >> 4;
}

