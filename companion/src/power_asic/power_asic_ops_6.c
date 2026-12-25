/* power_asic_ops_6.c - Companion Power/ASIC Operations Part 6 (0xe7e0c..0xe8fc0)
 * Consolidated from 30 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'power'/'battery'/'charge'/'voltage'/'asic' only in module prefix (pa_), functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d check_state_condition @ 0x000e7e0c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 1 if a specific condition on four unknown state variables is met, otherwise 0.
 * summary:
 *   The function reads four global variables (DAT_0003c3ab, DAT_0003c064, DAT_0003c065,
 *   DAT_0003c062, DAT_0003c063) and evaluates a series of conditional branches. It returns
 *   1 if the state matches one of several defined patterns, otherwise it returns 0. No side
 *   effects or memory writes are observed.
 * @end */
uint32_t check_state_condition(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (IO8(0x3c3ab) == '\x01') {
    if ((IO8(0x3c064) == 1) && (IO8(0x3c065) != 1)) {
      uVar1 = 1;
    }
  }
  else if (IO8(0x3c3ab) == '\x02') {
    if (IO8(0x3c065) != 1) {
      uVar1 = 1;
    }
  }
  else if (IO8(0x3c064) == IO8(0x3c065)) {
    if (IO8(0x3c062) < IO8(0x3c063)) {
      uVar1 = 1;
    }
  }
  else if (IO8(0x3c064) < IO8(0x3c065)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d update_state_flags_and_dispatch @ 0x000e7e68
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates a cluster of global state variables and flag bits, conditionally dispatching
 *   events via write_byte_to_ram_and_call_two_routines.
 * summary:
 *   The function manipulates several global variables (DAT_0003c0xx) and calls
 *   reset_state_by_mode to derive new ae_values for them. It conditionally invokes
 *   write_byte_to_ram_and_call_two_routines with a constant first argument (10) and a
 *   modified flag byte, suggesting an event or notification mechanism. The function returns
 *   the updated value of DAT_0003c06b.
 * @end */
byte update_state_flags_and_dispatch(void)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  
  bVar1 = false;
  IO8(0x3c06b) = 0;
  IO8(0x3c02f) = 0;
  BITS8(0x3c067).b1 = 0;
  compute_status_code_from_flags();
  if ((BITS8(0x3c003).b4 == 0)) {
    if ((BITS8(0x3c086).b2 != 0)) {
      if ((BITS8(0x3c00f).b6 == 0)) {
        call_subroutine_with_arg_9();
      }
      IO8(0x3c064) = reset_state_by_mode(IO8(0x3c061),0);
      IO8(0x3c065) = IO8(0x3c24e);
      if ((IO8(0x3c066) & 1) == 0) {
        IO8(0x3c062) = IO8(0x3c244);
        IO8(0x3c076) = IO8(0x3c240);
        IO8(0x3c063) = IO8(0x3c245);
        IO8(0x3c077) = IO8(0x3c241);
      }
      else {
        IO8(0x3c062) = IO8(0x3c246);
        IO8(0x3c076) = IO8(0x3c242);
        IO8(0x3c063) = IO8(0x3c247);
        IO8(0x3c077) = IO8(0x3c243);
      }
    }
    IO8(0x3c060) = '\x04';
    if ((((BITS8(0x3c00b).b3 == 0)) || ((BITS8(0x3c00b).b1 != 0))) || ((BITS8(0x3c00b).b2 != 0))) {
      IO8(0x3c00b) = IO8(0x3c00b) & 0xf9 | 8;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    }
  }
  else {
    if ((BITS8(0x3c00f).b6 == 0)) {
      call_subroutine_with_arg_9();
    }
    bVar3 = IO8(0x3c065);
    bVar2 = IO8(0x3c064);
    if ((BITS8(0x3c086).b2 == 0)) {
      if ((BITS8(0x3c000).b6 == 0)) {
        if (IO8(0x3c060) == '\x02') {
          if ((BITS8(0x3c00b).b1 == 0)) {
            BITS8(0x3c00b).b3 = 1;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b2 = 0;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b1 = 1;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b3 = 0;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          }
          IO8(0x3c064) = reset_state_by_mode(IO8(0x3c061),1);
          if ((IO8(0x3c066) & 1) == 0) {
            IO8(0x3c062) = IO8(0x3c244);
            IO8(0x3c076) = IO8(0x3c240);
          }
          else {
            IO8(0x3c062) = IO8(0x3c246);
            IO8(0x3c076) = IO8(0x3c242);
          }
          IO8(0x3c06b) = IO8(0x3c064);
          if (IO8(0x3c064) < bVar2) {
            bVar1 = true;
          }
        }
        else {
          if ((BITS8(0x3c00b).b2 == 0)) {
            BITS8(0x3c00b).b3 = 1;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b1 = 0;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b2 = 1;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b3 = 0;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          }
          IO8(0x3c065) = reset_state_by_mode(IO8(0x3c061),2);
          if ((IO8(0x3c066) & 1) == 0) {
            IO8(0x3c063) = IO8(0x3c245);
            IO8(0x3c077) = IO8(0x3c241);
          }
          else {
            IO8(0x3c063) = IO8(0x3c247);
            IO8(0x3c077) = IO8(0x3c243);
          }
          IO8(0x3c06b) = IO8(0x3c065);
          if (IO8(0x3c065) < bVar3) {
            bVar1 = true;
          }
        }
      }
      else {
        IO8(0x3c060) = '\x02';
        if ((BITS8(0x3c00b).b1 == 0)) {
          BITS8(0x3c00b).b3 = 1;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          BITS8(0x3c00b).b2 = 0;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          BITS8(0x3c00b).b1 = 1;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          BITS8(0x3c00b).b3 = 0;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
        }
        IO8(0x3c064) = reset_state_by_mode(IO8(0x3c061),1);
        IO8(0x3c06b) = IO8(0x3c064);
        if ((IO8(0x3c066) & 1) == 0) {
          IO8(0x3c062) = IO8(0x3c244);
          IO8(0x3c076) = IO8(0x3c240);
        }
        else {
          IO8(0x3c062) = IO8(0x3c246);
          IO8(0x3c076) = IO8(0x3c242);
        }
      }
    }
    else {
      bVar1 = true;
    }
    if ((BITS8(0x3c00b).b3 != 0)) {
      BITS8(0x3c00b).b3 = 0;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    }
    if ((bVar1) && ((BITS8(0x3c067).b6 == 0))) {
      pa_set_3c067_b1();
    }
    else {
      update_status_flags_from_code();
    }
  }
  if ((IO8(0x3c066) & 0x40) == 0) {
    cc_check_flag_and_call_subroutine_a();
    write_conditional_byte_to_0x89();
  }
  if ((BITS8(0x3c02b).b7 != 0)) {
    if ((BITS8(0x3c003).b4 == 0)) {
      IO8(0x3c066) = IO8(0x3c066) & 0x7f;
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 0x80;
    }
    if ((BITS8(0x3c000).b6 == 0)) {
      BITS8(0x3c067).b3 = 0;
    }
    else {
      BITS8(0x3c067).b3 = 1;
    }
  }
  return IO8(0x3c06b);
}

/* @k10d compute_status_code_from_flags @ 0x000e8230
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Derives a 0-4 status code in DAT_0003c061 based on bit patterns in DAT_0003c02b and
 *   DAT_0003c391.
 * summary:
 *   The function first checks if specific bits in DAT_0003c066, DAT_0003c067, or
 *   DAT_0003c391 are set; if so, it forces DAT_0003c061 to 0. Otherwise, it evaluates the
 *   state of bit 7 in DAT_0003c02b. If that bit is clear, it maps the combination of bits 7
 *   and 6 in DAT_0003c391 to ae_values 0, 1, 2, or 3. If bit 7 of DAT_0003c02b is set, it sets
 *   DAT_0003c061 to 4. No external functions are called.
 * @end */
void compute_status_code_from_flags(void)

{
  if ((((BITS8(0x3c066).b6 != 0)) || ((BITS8(0x3c067).b6 != 0))) || ((BITS8(0x3c391).b1 != 0))) {
    IO8(0x3c061) = 0;
  }
  if ((BITS8(0x3c02b).b7 == 0)) {
    if (((BITS8(0x3c391).b7 == 0)) && ((BITS8(0x3c391).b6 == 0))) {
      IO8(0x3c061) = 0;
    }
    if (((BITS8(0x3c391).b7 == 0)) && ((BITS8(0x3c391).b6 != 0))) {
      IO8(0x3c061) = 1;
    }
    if (((BITS8(0x3c391).b7 != 0)) && ((BITS8(0x3c391).b6 == 0))) {
      IO8(0x3c061) = 2;
    }
    if (((BITS8(0x3c391).b7 != 0)) && ((BITS8(0x3c391).b6 != 0))) {
      IO8(0x3c061) = 3;
    }
  }
  else {
    IO8(0x3c061) = 4;
  }
  return;
}

/* @k10d update_status_flags_from_code @ 0x000e8290
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets bits in a status word based on the value of a code byte, with special handling for
 *   code 4.
 * summary:
 *   The function checks a flag at DAT_0003f3f2; if set, it initializes DAT_0003c06b and
 *   related bytes to 4. It then branches on the value of DAT_0003c06b (1-4) to set
 *   corresponding bits (1, 2, 4, 8) in DAT_0003c02f. For code 1, it also clears three
 *   adjacent bytes. For other ae_values, it clears bit 1 of DAT_0003c066. No callees are
 *   invoked.
 * @end */
void update_status_flags_from_code(void)

{
  if ((BITS8(0x3f3f2).b0 != 0)) {
    IO8(0x3c06b) = '\x04';
    IO8(0x3c064) = 4;
    IO8(0x3c065) = 4;
  }
  if (IO8(0x3c06b) == '\x01') {
    BITS8(0x3c02f).b0 = 1;
    BITS8(0x3c067).b1 = 1;
    IO8(0x3c072) = 0;
    IO8(0x3c073) = 0;
    IO8(0x3c074) = 0;
  }
  else if (IO8(0x3c06b) == '\x02') {
    BITS8(0x3c02f).b1 = 1;
  }
  else if (IO8(0x3c06b) == '\x03') {
    BITS8(0x3c02f).b2 = 1;
  }
  else if (IO8(0x3c06b) == '\x04') {
    BITS8(0x3c02f).b3 = 1;
  }
  else {
    BITS8(0x3c066).b4 = 0;
  }
  return;
}

/* @k10d update_status_flag_bits_000e8302 @ 0x000e8302
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Synchronizes multiple status flag bytes based on input condition bits and calls helper
 *   functions for state transitions.
 * summary:
 *   The function reads several condition bits from DAT_0003c000, DAT_0003c003, and
 *   DAT_0003c4d6 to determine which status flags to set or clear in DAT_0003c066,
 *   DAT_0003c067, and DAT_0003c07f. It conditionally invokes helper functions like
 *   check_and_run_state_transitions_000e8460 and cc_check_flag_and_call_subroutine_a
 *   when specific state transitions occur. The function also updates DAT_0003c082 to match
 *   DAT_0003c3ab and manages bit 4 of DAT_0003c086.
 * @end */
void pa_set_3c086_b2(void)

{
  if (((BITS8(0x3c030).b2 == 0)) || (IO8(0x3c081) == '\x01')) {
    if (((BITS8(0x3c003).b4 == 0)) && ((IO8(0x3c066) & 0x80) != 0)) {
      IO8(0x3c060) = 4;
      IO8(0x3c00b) = IO8(0x3c00b) & 0xf9 | 8;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
      IO8(0x3c06b) = 0;
      IO8(0x3c02f) = 0;
      IO8(0x3c067) = IO8(0x3c067) & 0xfd;
      if ((IO8(0x3c066) & 0x40) == 0) {
        pa_write_48c();
        IO8(0x3c066) = IO8(0x3c066) | 1;
        IO8(0x3c067) = IO8(0x3c067) | 1;
        cc_check_flag_and_call_subroutine_a();
        write_conditional_byte_to_0x89();
      }
    }
    else if (((((BITS8(0x3c003).b4 != 0)) && ((IO8(0x3c066) & 0x80) == 0)) ||
             (((BITS8(0x3c000).b6 == 0) && ((IO8(0x3c067) & 8) != 0)))) ||
            (((((BITS8(0x3c000).b6 != 0) && ((IO8(0x3c067) & 8) == 0)) &&
              ((BITS8(0x3c00b).b2 != 0))) ||
             (((IO8(0x3c082) != IO8(0x3c3ab) && ((IO8(0x3c07f) & 0x20) != 0)) &&
              ((BITS8(0x3c4d6).b4 != 0))))))) {
      BITS8(0x3c086).b2 = 1;
      if ((((BITS8(0x3c003).b4 == 0)) && (IO8(0x3c082) != IO8(0x3c3ab))) &&
         (((IO8(0x3c07f) & 0x20) != 0 && ((BITS8(0x3c4d6).b4 != 0))))) {
        update_state_flags_and_dispatch();
      }
      else {
        pa_set_3c067_b1();
        if ((IO8(0x3c066) & 0x40) == 0) {
          pa_write_48c();
          cc_check_flag_and_call_subroutine_a();
          write_conditional_byte_to_0x89();
        }
      }
      BITS8(0x3c1ea).b6 = 0;
    }
    BITS8(0x3c086).b2 = 0;
    if ((BITS8(0x3c003).b4 == 0)) {
      IO8(0x3c066) = IO8(0x3c066) & 0x7f;
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 0x80;
    }
    if ((BITS8(0x3c000).b6 == 0)) {
      IO8(0x3c067) = IO8(0x3c067) & 0xf7;
    }
    else {
      IO8(0x3c067) = IO8(0x3c067) | 8;
    }
    IO8(0x3c082) = IO8(0x3c3ab);
    if ((BITS8(0x3c02f).b0 == 0)) {
      IO8(0x3c067) = IO8(0x3c067) & 0xdf;
    }
    else {
      IO8(0x3c067) = IO8(0x3c067) | 0x20;
    }
  }
  if ((BITS8(0x3c4d6).b4 == 0)) {
    IO8(0x3c07f) = IO8(0x3c07f) & 0xdf;
  }
  else {
    IO8(0x3c07f) = IO8(0x3c07f) | 0x20;
  }
  return;
}

/* @k10d check_and_run_state_transitions_000e8460 @ 0x000e8460
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates multiple global flag bits to conditionally invoke a sequence of state-change
 *   functions.
 * summary:
 *   The function checks a combination of bits in DAT_0003c02f, DAT_0003c067, and
 *   DAT_0003c00b. If the initial condition is met, it calls call_subroutine_with_arg_9 and
 *   update_status_flag_bits_000e7ade. It then branches based on DAT_0003f3e1 and
 *   DAT_0003c066, either calling configure_and_wait_status_flags and potentially a group of
 *   functions (call_subroutine_with_arg_0x4e, call_d5afc_with_0x55, FUN_000d5ff0) or
 *   setting bit 1 of DAT_0003c066. It also clears DAT_0000048c if a specific bit in
 *   DAT_0003c020 is set.
 * @end */
void pa_write_48c(void)

{
  if (((((BITS8(0x3c02f).b0 == 0)) && ((BITS8(0x3c067).b5 != 0))) && ((BITS8(0x3c00b).b6 == 0)))
     && ((BITS8(0x3c02f).b0 == 0))) {
    call_subroutine_with_arg_9();
    pa_set_3c32c_b1_2();
    if (((BITS8(0x3f3e1).b7 == 0)) && ((IO8(0x3c066) & 1) != 0)) {
      configure_and_wait_status_flags();
      if ((((IO8(0x3c066) & 2) == 0) && ((IO8(0x3c066) & 1) != 0)) && ((BITS8(0x3c395).b5 == 0)))
      {
        cc_call_subroutine_with_arg_0x4e();
        cc_call_d5afc_with_0x55();
        cc_toggle_bit_and_dispatch_c();
      }
      if ((BITS8(0x3c020).b4 != 0)) {
        IO8(0x48c) = 0;
      }
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 2;
    }
  }
  return;
}

/* @k10d toggle_status_flags_and_wait @ 0x000e84da
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Modifies multiple status flag bytes and waits for a condition bit to clear before
 *   calling helper functions.
 * summary:
 *   The function sets bit 2 of DAT_00000501 and clears bit 2 of DAT_00000401, then clears
 *   specific bits in several DAT_0003cxxx globals. It conditionally calls FUN_000d60cc and
 *   check_and_clear_state_flags_000e6ca2 based on flag states. It then enters a wait loop
 *   polling DAT_0003c066 and DAT_0003c068, eventually calling call_d5678_with_0x14 and
 *   clear_status_flag_bits_000e63c2 before restoring the initial flag ae_values.
 * @end */
void toggle_status_flags_and_wait(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  short sVar5;
  
  uVar2 = IO8(0x401);
  uVar3 = IO8(0x501);
  BITS8(0x501).b2 = 1;
  BITS8(0x401).b2 = 0;
  IO8(0x3c068) = -1;
  BITS8(0x3c067).b4 = 0;
  BITS8(0x3c1ed).b0 = 0;
  BITS8(0x3c393).b0 = 0;
  sVar5 = 3;
  do {
    if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
      cc_toggle_bit_and_dispatch_g();
      iVar4 = pa_check_and_clear_state_flags();
      if (iVar4 == 1) {
        cc_toggle_bit_and_dispatch_a();
      }
    }
    IO8(0x48c) = 6;
    bVar1 = IO8(0x48c);
    while ((bVar1 & 0x80) == 0) {
      if (((BITS8(0x3c066).b0 == 0)) || ((BITS8(0x3c393).b0 != 0))) {
        IO8(0x3c068) = '\0';
        break;
      }
      bVar1 = IO8(0x48c);
    }
    bVar1 = IO8(0x48c);
    IO8(0x48c) = bVar1 & 0x7f;
    sVar5 = sVar5 + -1;
    if (IO8(0x3c068) == '\0') goto LAB_000e8586;
  } while (sVar5 != 0);
  if (IO8(0x3c068) == '\0') {
LAB_000e8586:
    cc_call_d5678_with_0x14();
    IO8(0x48c) = 2;
    while ((BITS8(0x3c066).b0 != 0)) {
      bVar1 = IO8(0x1);
      if ((bVar1 & 4) == 0) {
        if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))
           ) {
          cc_toggle_bit_and_dispatch_h();
        }
        BITS8(0x3c067).b4 = 1;
        break;
      }
      bVar1 = IO8(0x48c);
      if ((bVar1 & 0x80) != 0) {
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
        if (((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) &&
            ((BITS8(0x3c395).b5 == 0))) && (iVar4 = pa_check_and_clear_state_flags(), iVar4 == 1)) {
          BITS8(0x3c1ed).b0 = 1;
          cc_toggle_bit_and_dispatch_a();
        }
      }
    }
  }
  else if ((BITS8(0x3c066).b0 != 0)) {
    clear_status_bits_and_dispatch();
  }
  BITS8(0x3c1ed).b0 = 0;
  IO8(0x501) = uVar3;
  IO8(0x401) = uVar2;
  bVar1 = IO8(0x1);
  if ((bVar1 & 7) >> 2 == 0) {
    BITS8(0x3c030).b2 = 0;
  }
  else {
    BITS8(0x3c030).b2 = 1;
  }
  pa_set_3c32c_b1_1();
  return;
}

/* @k10d clear_two_flag_bits_and_call_helpers @ 0x000e862a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in two global byte variables and calls a sequence of helper
 *   functions with constant arguments.
 * summary:
 *   The function masks off bits 1 and 0 of DAT_0003c066 and bits 2 and 1 of DAT_0000000a.
 *   It interleaves these bit-clearing operations with calls to cc_wait_for_mode_flag_and_toggle(with arguments
 *   5, 0x32, and 10), write_byte_to_ram_and_call_two_routines,
 *   clear_flag_bits_in_globals_000d5a9e, and clear_status_flag_bytes_000e86ce. The specific
 *   roles of the global variables and helper functions are not determinable from the
 *   provided context.
 * @end */
void clear_two_flag_bits_and_call_helpers(void)

{
  byte bVar1;
  
  IO8(0x3c066) = IO8(0x3c066) & 0xfc;
  BITS8(0xa).b1 = 0;
  cc_wait_for_mode_flag_and_toggle(5);
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0xfb;
  cc_wait_for_mode_flag_and_toggle(0x32);
  BITS8(0x3c00b).b6 = 0;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  cc_wait_for_mode_flag_and_toggle(5);
  cc_clear_flag_bits_in_globals();
  pa_set_3c067_b4();
  cc_wait_for_mode_flag_and_toggle(10);
  return;
}

/* @k10d clear_status_bits_and_dispatch @ 0x000e8680
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears specific bits in two global variables and calls a sequence of unverified helper
 *   functions.
 * summary:
 *   The function masks out bits 0 and 1 of DAT_0003c066 and bits 1 and 2 of DAT_0000000a.
 *   It interleaves these modifications with calls to cc_wait_for_mode_flag_and_toggle(with arguments 5 and
 *   0x32), write_byte_to_ram_and_call_two_routines, clear_flag_bits_in_globals_000d5a9e,
 *   and clear_status_flag_bytes_000e86ce. The specific roles of the global variables and
 *   callees are not determinable from the provided context.
 * @end */
void __attribute__((noipa)) clear_status_bits_and_dispatch(void)

{
  byte bVar1;
  
  IO8(0x3c066) = IO8(0x3c066) & 0xfc;
  BITS8(0xa).b1 = 0;
  cc_wait_for_mode_flag_and_toggle(5);
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0xfb;
  cc_wait_for_mode_flag_and_toggle(0x32);
  BITS8(0x3c00b).b6 = 0;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  cc_wait_for_mode_flag_and_toggle(5);
  cc_clear_flag_bits_in_globals();
  pa_set_3c067_b4();
  return;
}

/* @k10d clear_status_flag_bytes_000e86ce @ 0x000e86ce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Zeroes a block of 7 bytes and clears specific bits in three adjacent flag bytes.
 * summary:
 *   The function writes zero to DAT_0003c390 through DAT_0003c396. It then clears bit 5 of
 *   DAT_0003c067, bit 7 of DAT_0003c07e, and bit 4 of DAT_0003c07f. If bit 0 of
 *   DAT_0003c02f is set, it additionally zeroes DAT_0003c3ab and DAT_0003c082. It finally
 *   zeroes DAT_0003c081. No callees are invoked.
 * @end */
void pa_set_3c067_b4(void)

{
  IO8(0x3c390) = 0;
  IO8(0x3c391) = 0;
  IO8(0x3c392) = 0;
  IO8(0x3c393) = 0;
  IO8(0x3c394) = 0;
  IO8(0x3c395) = 0;
  IO8(0x3c396) = 0;
  BITS8(0x3c067).b4 = 0;
  BITS8(0x3c07e).b7 = 0;
  if ((BITS8(0x3c02f).b0 != 0)) {
    IO8(0x3c3ab) = 0;
    IO8(0x3c082) = 0;
  }
  BITS8(0x3c07f).b5 = 0;
  IO8(0x3c081) = 0;
  return;
}

/* @k10d configure_and_wait_status_flags @ 0x000e873a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Modifies multiple global flag registers and waits for specific bits in a status word
 *   before calling a handler.
 * summary:
 *   The function performs a series of bitwise operations on global variables (DAT_0000000a,
 *   DAT_0000040a, etc.) to set or clear specific control bits. It then enters a busy-wait
 *   loop polling bit 9 (0x200) of _DAT_00000003. Depending on the state of other flags, it
 *   calls either clear_and_set_flag_bits_000d59c4 or branch_on_flag_bit7. The specific
 *   hardware or subsystem context is not identifiable from the provided pseudocode and
 *   unknown callees.
 * @end */
void configure_and_wait_status_flags(void)

{
  byte bVar1;
  
  BITS8(0xa).b7 = 0;
  BITS8(0xa).b6 = 0;
  BITS8(0x40a).b6 = 1;
  BITS8(0x42a).b6 = 0;
  BITS8(0x405).b0 = 0;
  BITS8(0xd1).b0 = 0;
  BITS8(0x402).b7 = 0;
  if ((BITS8(0x3c035).b7 == 0)) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 & 0xfd;
  }
  else {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 & 0xfc;
  }
  if ((BITS8(0x3c035).b7 == 0)) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 1;
    IO8(0x3c069) = '\x0f';
  }
  else {
    IO8(0x3c069) = '\x05';
  }
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 3;
  IO8(0x423) = 0;
  IO8(0x48c) = 6;
  BITS8(0x3c066).b1 = 0;
  if ((BITS8(0x3c020).b1 == 0)) {
    BITS8(0xa).b6 = 1;
    bVar1 = IO8(0x5);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(0x48c);
      if ((bVar1 & 0x80) != 0) {
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
        IO8(0x3c069) = IO8(0x3c069) + -1;
        if (IO8(0x3c069) < '\x01') {
          BITS8(0x3c066).b1 = 1;
          break;
        }
      }
      bVar1 = IO8(0x5);
    }
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xbf;
  }
  else {
    bVar1 = IO8(0x5);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(0x48c);
      if ((bVar1 & 0x80) != 0) {
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
        IO8(0x3c069) = IO8(0x3c069) + -1;
        if (IO8(0x3c069) < '\x01') {
          BITS8(0x3c066).b1 = 1;
          break;
        }
      }
      bVar1 = IO8(0x5);
    }
  }
  if ((((BITS8(0x3c020).b1 == 0)) || ((BITS8(0x3c066).b1 != 0))) ||
     (bVar1 = IO8(0x5), (bVar1 & 1) == 0)) {
    BITS8(0xa).b7 = 1;
    bVar1 = IO8(0x5);
    while ((bVar1 & 2) != 0) {
      bVar1 = IO8(0x48c);
      if ((bVar1 & 0x80) != 0) {
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
        IO8(0x3c069) = IO8(0x3c069) + -1;
        if (IO8(0x3c069) < '\x01') {
          BITS8(0x3c066).b1 = 1;
          break;
        }
      }
      bVar1 = IO8(0x5);
    }
    BITS8(0x48c).b7 = 0;
    cc_clear_and_set_flag_bits();
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
  }
  else {
    branch_on_flag_bit7();
  }
  if ((BITS8(0x3c066).b1 != 0)) {
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xfd;
  }
  return;
}

/* @k10d FUN_000e8966 @ 0x000e8966
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint pa_read_5(void)

{
  byte bVar1;
  int iVar2;
  
  if (((((BITS8(0x3c4d6).b2 == 0)) || ((BITS8(0x3c021).b1 != 0))) || ((BITS8(0x3c02f).b0 != 0))) ||
     (((bVar1 = IO8(0x5), (bVar1 & 4) != 0 || (iVar2 = pa_check_flag_bits_3c395(), iVar2 != 0)) ||
      ((BITS8(0x3c05d).b5 != 0))))) {
    clear_flag_4_and_call_helper();
  }
  else {
    set_flag_0x10_if_bit0_clear();
  }
  return (IO8(0x3c021) & 0x1f) >> 4;
}

/* @k10d set_flag_0x10_if_bit0_clear @ 0x000e89ae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets bit 4 of DAT_0003c021 and clears bit 6 of DAT_0003c022 when bit 0 of DAT_0003c02f
 *   is clear, after conditionally calling two helpers.
 * summary:
 *   The function first checks bit 4 of DAT_0003c021; if clear, it checks bit 6 of
 *   DAT_0003c00f and calls call_subroutine_with_arg_9 and update_state_flags_and_dispatch
 *   if that bit is also clear. It then checks bit 0 of DAT_0003c02f; if clear, it zeroes
 *   DAT_0003c024, clears bit 6 of DAT_0003c022, and sets bit 4 of DAT_0003c021. The callees
 *   are unnamed, so their specific roles are unknown.
 * @end */
void set_flag_0x10_if_bit0_clear(void)

{
  if ((BITS8(0x3c021).b4 == 0)) {
    if ((BITS8(0x3c00f).b6 == 0)) {
      call_subroutine_with_arg_9();
      update_state_flags_and_dispatch();
    }
    if ((BITS8(0x3c02f).b0 == 0)) {
      IO16(0x3c024) = 0;
      BITS8(0x3c022).b6 = 0;
      IO8(0x3c021) = IO8(0x3c021) | 0x10;
    }
  }
  return;
}

/* @k10d clear_flag_4_and_call_helper @ 0x000e89ec
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   If bit 4 of DAT_0003c021 is set, calls pa_write_6_3, zeroes
 *   DAT_0003c024, and clears bits 4 and 6 of DAT_0003c021/0003c022.
 * summary:
 *   Checks bit 4 (0x10) of the byte at DAT_0003c021. When set, it invokes the single callee
 *   pa_write_6_3, then resets the word at DAT_0003c024 to 0, masks
 *   DAT_0003c022 with 0xbf (clearing bit 6), and masks DAT_0003c021 with 0xef (clearing bit
 *   4). The DAT_0003c02x globals are unknown state/flag words; no MMIO or named subsystem
 *   is touched. Role is limited to this flag-clearing sequence.
 * @end */
void clear_flag_4_and_call_helper(void)

{
  if ((BITS8(0x3c021).b4 != 0)) {
    pa_write_6_3();
    IO16(0x3c024) = 0;
    BITS8(0x3c022).b6 = 0;
    IO8(0x3c021) = IO8(0x3c021) & 0xef;
  }
  return;
}

/* @k10d branch_on_two_flag_states @ 0x000e8a14
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Selects between two callees based on a compound condition over two unknown global flag
 *   words.
 * summary:
 *   Reads DAT_0003ce00 (bits 5-7) and DAT_0003c021/0x22/0x24 to form a boolean. If the
 *   first word's upper nibble is zero AND either (bit 4 of 0x3c021 set with low two bits of
 *   0x3c024 both set) OR (bit 7 of 0x3c022 set), it calls pa_write_6_2;
 *   otherwise it calls pa_write_6_3. No other side effects are visible.
 * @end */
void branch_on_two_flag_states(void)

{
  if (((IO8(0x3ce00) & 0xe0) == 0) &&
     ((((BITS8(0x3c021).b4 != 0) && ((IO16(0x3c024) & 6) == 6)) || ((BITS8(0x3c022).b7 != 0)))))
  {
    pa_write_6_2();
  }
  else {
    pa_write_6_3();
  }
  return;
}

/* @k10d check_and_run_gated_sequence @ 0x000e8a4e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks four global flag bits and, if all pass, calls a sequence of three functions
 *   returning a 0-2 status code.
 * summary:
 *   The function tests bit 4 of DAT_0003c021, bit 4 of DAT_00000001, bit 6 of DAT_0003c022,
 *   and bits 5-7 of DAT_0003ce00. If the combined condition is true, it calls
 *   set_char_and_length_globals, then check_value_in_range_99_699, and if that returns non-
 *   zero, poll_until_nonzero_seven_times. If poll_until_nonzero_seven_times returns zero,
 *   it calls set_flag_based_on_state_value and returns 2; otherwise it returns 1. If the
 *   initial flag check fails, it returns 0. The specific roles of the callees and the
 *   meaning of the global flags are not determinable from the provided information.
 * @end */
uint32_t check_and_run_gated_sequence(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uStack_c;
  
  uVar3 = 0;
  if (((((BITS8(0x3c021).b4 != 0)) && (bVar1 = IO8(0x1), (bVar1 & 0x10) == 0)) &&
      ((BITS8(0x3c022).b6 == 0))) && ((IO8(0x3ce00) & 0xe0) == 0)) {
    uStack_c = companion_read_ps();
    __DI();
    cc_set_char_and_length_globals();
    uVar3 = 1;
    iVar2 = check_value_in_range_99_699();
    if ((iVar2 != 0) && (iVar2 = poll_until_nonzero_seven_times(), iVar2 == 0)) {
      set_flag_based_on_state_value();
      uVar3 = 2;
    }
    companion_write_ps(uStack_c);
  }
  return uVar3;
}

/* @k10d check_value_in_range_99_699 @ 0x000e8a9a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls poll_until_transfer_complete to populate two shorts, then returns 1 if the first
 *   short is between 100 and 699 inclusive.
 * summary:
 *   Initializes a local array of two shorts to zero and passes it to
 *   poll_until_transfer_complete with a constant argument of 700. It sets DAT_0003c040 to
 *   0x40 if the first short returned by poll_until_transfer_complete is in the range [100,
 *   699], otherwise it remains 0. The function returns 1 if the range check passes, 0
 *   otherwise.
 * @end */
uint32_t __attribute__((noipa)) check_value_in_range_99_699(void)

{
  undefined4 uVar1;
  ushort auStack_14 [2];
  
  uVar1 = 0;
  auStack_14[0] = 0;
  auStack_14[1] = 0;
  poll_until_transfer_complete(0,auStack_14,auStack_14 + 1,700);
  IO8(0x3c040) = 0;
  if ((99 < auStack_14[0]) && (auStack_14[0] < 0x2bd)) {
    IO8(0x3c040) = 0x40;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d poll_until_nonzero_seven_times @ 0x000e8ae4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls FUN_000e8afe up to seven times, returning early if it returns a non-zero value.
 * summary:
 *   The function initializes a counter to 7 and enters a do-while loop. Each iteration
 *   calls FUN_000e8afe and decrements the counter. If FUN_000e8afe returns a non-zero
 *   value, the loop exits immediately. If the counter reaches zero, the function returns.
 *   The role of FUN_000e8afe is unknown, so the specific hardware or logical condition
 *   being polled is not determinable.
 * @end */
int __attribute__((noipa)) poll_until_nonzero_seven_times(void)

{
  int iVar1;
  short sVar2;
  
  sVar2 = 7;
  do {
    iVar1 = pa_poll_transfer_complete_loop();
    sVar2 = sVar2 + -1;
    if (sVar2 == 0) {
      return iVar1;
    }
  } while (iVar1 == 0);
  return iVar1;
}

/* @k10d FUN_000e8afe @ 0x000e8afe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noipa)) pa_poll_transfer_complete_loop(void)

{
  uint32_t uVar1;
  /* stock frame offsets 0x1a..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    ushort uStack_1a;
    short sStack_18;
    ushort uStack_16;
  } frame_;
  uVar1 = 1;
  frame_.uStack_1a = 0;
  frame_.sStack_18 = 0;
  frame_.uStack_16 = 0;
  do {
    frame_.sStack_18 = frame_.sStack_18 + frame_.uStack_16;
    poll_until_transfer_complete(1,&frame_.uStack_1a,&frame_.sStack_18,0xd7);
    frame_.uStack_16 = 0;
    poll_until_transfer_complete(0,&frame_.uStack_1a,&frame_.uStack_16,0xd7);
    if (0xd7 < frame_.uStack_1a) break;
  } while (frame_.uStack_16 < 0x23);
  if (((0x54 < frame_.uStack_1a) && (frame_.uStack_1a < 0xd8)) && (frame_.uStack_16 < 0x42)) {
    if (frame_.uStack_1a < 0x96) {
      DAT_0003c040 = DAT_0003c040 << 1 | 0x40;
    }
    else {
      DAT_0003c040 = DAT_0003c040 << 1 | 0x41;
    }
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d set_flag_based_on_state_value @ 0x000e8b98
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets a specific bit in one of two global variables depending on the value of a third
 *   global.
 * summary:
 *   Checks the value of DAT_0003c040. If it is -0x40, it sets bit 6 (0x40) in DAT_0003c022.
 *   If it is -0x10, it sets bit 0 (1) in DAT_0003f326. No other actions are taken.
 * @end */
void __attribute__((noipa)) set_flag_based_on_state_value(void)

{
  if (IO8(0x3c040) == 0xc0) {
    BITS8(0x3c022).b6 = 1;
  }
  else if (IO8(0x3c040) == 0xf0) {
    BITS8(0x3f326).b0 = 1;
  }
  return;
}

/* @k10d poll_until_transfer_complete @ 0x000e8bbc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Repeatedly calls a helper until it returns non-zero, incrementing two counters and
 *   clearing a status bit between attempts.
 * summary:
 *   The function checks if the value pointed to by param_2 is less than or equal to
 *   param_4. If so, it enters a loop calling decrement_counter_on_mismatch with param_1 and
 *   a local variable set to 5. While the callee returns 0, it increments *param_2 and
 *   *param_3, waits for bit 2 of DAT_00000057 to be set, then clears that bit. The loop
 *   exits when decrement_counter_on_mismatch returns non-zero or when *param_2 exceeds
 *   param_4.
 * @end */
void __attribute__((noipa)) poll_until_transfer_complete(short param_1,ushort *param_2,short *param_3,int param_4)

{
  byte bVar1;
  int iVar2;
  undefined2 uStack_1e;
  
  uStack_1e = 5;
  if ((int)(uint)*param_2 <= param_4) {
    iVar2 = decrement_counter_on_mismatch((int)param_1,&uStack_1e);
    while (iVar2 == 0) {
      *param_2 = *param_2 + 1;
      *param_3 = *param_3 + 1;
      bVar1 = IO8(0x57);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x57);
      }
      bVar1 = IO8(0x57);
      IO8(0x57) = bVar1 & 0xfb;
      if (param_4 < (int)(uint)*param_2) {
        return;
      }
      iVar2 = decrement_counter_on_mismatch((int)param_1,&uStack_1e);
    }
  }
  return;
}

/* @k10d decrement_counter_on_mismatch @ 0x000e8c1a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 1 if the counter is zero; otherwise decrements it or sets it to 5 if param_1
 *   matches a specific constant.
 * summary:
 *   Checks if the short value pointed to by param_2 is zero. If non-zero, it compares
 *   param_1 against a constant derived from DAT_00000001 (bit 3 test). If they match, it
 *   sets the counter to 5; otherwise, it decrements the counter. Returns 0 in both non-zero
 *   cases, 1 if the counter was initially zero.
 * @end */
uint32_t decrement_counter_on_mismatch(int param_1,short *param_2)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 1;
  if (*param_2 != 0) {
    bVar1 = IO8(0x1);
    if (-((int)((uint)bVar1 << 0x1b) >> 0x1f) == param_1) {
      *param_2 = 5;
    }
    else {
      *param_2 = *param_2 + -1;
    }
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d dispatch_on_flag_state @ 0x000e8c40
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calls an initialization routine then branches on a global flag to invoke a handler with
 *   argument 2 or 0.
 * summary:
 *   The function first calls poll_status_bit_sequence unconditionally. It then checks the
 *   global variable _DAT_0003c21e; if it equals 1, it calls
 *   pa_read_3c008 with argument 2, otherwise it calls
 *   pa_read_3c008 with argument 0. No other side effects or memory
 *   writes are visible in the pseudocode.
 * @end */
void dispatch_on_flag_state(void)

{
  poll_status_bit_sequence();
  if (IO16(0x3c21e) == 1) {
    pa_read_3c008(2);
  }
  else {
    pa_read_3c008(0);
  }
  return;
}

/* @k10d dispatch_state_machine_000e8c68 @ 0x000e8c68
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Executes a state machine by switching on a global state variable and calling specific
 *   handlers for each state.
 * summary:
 *   The function reads the value of _DAT_0003c21e and branches to one of ten cases. Each
 *   case performs a sequence of operations including calling helper functions (e.g.,
 *   poll_status_bit_sequence, run_timed_polling_loop) and modifying various global flags
 *   and data structures (e.g., DAT_00000002, DAT_0003c1ed). The specific behavior depends
 *   entirely on the current state value.
 * @end */
void pa_set_2_b0(void)

{
  byte bVar1;
  
  poll_status_bit_sequence();
  call_subroutine_with_arg_9();
  switch(IO16(0x3c21e)) {
  case 0:
    run_timed_polling_loop();
    BITS8(0x2).b0 = 0;
    break;
  case 1:
    wait_for_status_flag();
    break;
  case 2:
    IO8(0x3c214) = IO8(0x3c214) | 2;
    run_timed_polling_loop();
    BITS8(0x2).b0 = 0;
    IO8(0x3c214) = IO8(0x3c214) & 0xfd;
    break;
  case 3:
    me_set_3c1eb_b4();
    break;
  case 4:
    run_timed_wait_loop();
    break;
  case 5:
    IO8(0x3c1ed) = IO8(0x3c1ed) | 0x20;
    me_run_state_machine_sequence();
    IO8(0x3c1ed) = IO8(0x3c1ed) & 0xdf;
    break;
  case 6:
    cc_wait_for_mode_flag_and_toggle(10);
    poll_status_bit_sequence();
    IO8(0x3c1e6) = IO8(0x3c21f);
    IO8(0x3c1ed) = IO8(0x3c1ed) | 0x40;
    me_run_state_machine_sequence();
    IO8(0x3c1ed) = IO8(0x3c1ed) & 0xbf;
    me_read_3c00b_2();
    break;
  case 7:
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 3;
    poll_status_bit_sequence();
    IO16(0x3f3e6) = IO16(0x3c21e);
    me_write_3c1e2();
    process_camera_state_update();
    break;
  case 8:
    cc_wait_for_mode_flag_and_toggle(10);
    poll_status_bit_sequence();
    IO8(0x3c1ea) = IO8(0x3c1ea) | 2;
    me_set_3c4bf_b3();
    IO8(0x3c1ea) = IO8(0x3c1ea) & 0xfd;
    break;
  case 9:
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 3;
    poll_status_bit_sequence();
    IO8(0x3c564) = IO8(0x3c21f);
    me_write_3c1e2();
    process_camera_state_update();
  }
  return;
}

/* @k10d dispatch_on_state_value_000e8d7c @ 0x000e8d7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls a common routine then branches to one of three handlers based on the value of
 *   _DAT_0003c21e.
 * summary:
 *   The function first calls poll_status_bit_sequence unconditionally. It then checks the
 *   global _DAT_0003c21e: if it is less than 4, it calls dispatch_on_state_index_000e8db2;
 *   if it is between 4 and 7, it calls dispatch_state_machine_000e8df4; and if it equals
 *   0xc (12), it calls me_write_f_2. The specific roles of the callees and the global
 *   variable are unknown, so the function acts as a simple state-based dispatcher.
 * @end */
void pa_write_3c21e_1(void)

{
  poll_status_bit_sequence();
  if (IO16(0x3c21e) < 4) {
    pa_write_3c21e_2();
  }
  if ((3 < IO16(0x3c21e)) && (IO16(0x3c21e) < 8)) {
    pa_write_3c21e_3();
  }
  if (IO16(0x3c21e) == 0xc) {
    me_write_f_2();
  }
  return;
}

/* @k10d dispatch_on_state_index_000e8db2 @ 0x000e8db2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Selects and calls one of four handler functions based on the value of a 4-state index
 *   variable.
 * summary:
 *   Reads the global _DAT_0003c21e and branches to me_set_f_b3,
 *   me_write_5_1, me_write_5_2, or clear_bit_23_after_call for
 *   ae_values 0 through 3 respectively. No other side effects or data modifications are
 *   visible in this function. The specific meaning of the state index and the handlers'
 *   roles are not determinable from the provided pseudocode and unnamed callees.
 * @end */
void pa_write_3c21e_2(void)

{
  if (IO16(0x3c21e) == 0) {
    me_set_f_b3();
  }
  else if (IO16(0x3c21e) == 1) {
    me_write_5_1();
  }
  else if (IO16(0x3c21e) == 2) {
    me_write_5_2();
  }
  else if (IO16(0x3c21e) == 3) {
    clear_bit_23_after_call();
  }
  return;
}

/* @k10d dispatch_state_machine_000e8df4 @ 0x000e8df4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Routes execution to one of five handlers based on the value of global state variable
 *   _DAT_0003c21e.
 * summary:
 *   Checks the integer value of _DAT_0003c21e and calls a specific handler function for
 *   ae_values 4 through 7. For value 8, it updates _DAT_0003c21e by calling
 *   check_and_run_two_routines with _DAT_0003c21a and 8 as arguments. The function acts as
 *   a simple switch statement dispatcher for a state machine.
 * @end */
void pa_write_3c21e_3(void)

{
  if (IO16(0x3c21e) == 4) {
    me_write_f_1();
  }
  else if (IO16(0x3c21e) == 5) {
    me_write_5_3();
  }
  else if (IO16(0x3c21e) == 6) {
    me_write_5_4();
  }
  else if (IO16(0x3c21e) == 7) {
    me_write_5_5();
  }
  else if (IO16(0x3c21e) == 8) {
    IO16(0x3c21e) = check_and_run_two_routines(IO16(0x3c21a),8);
  }
  return;
}

/* @k10d FUN_000e8e52 @ 0x000e8e52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void pa_write_3c00a(void)

{
  IO8(0x3c00a) = IO8(0x3c00a) & 2;
  write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
  switch(IO8(0x3c21f)) {
  case 4:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x14;
    break;
  case 5:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x18;
    break;
  case 6:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x11;
    break;
  case 7:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x84;
    break;
  case 8:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x24;
    break;
  case 9:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x28;
    break;
  case 10:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x21;
    break;
  case 0xb:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x81;
    break;
  case 0xc:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x44;
    break;
  case 0xd:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x48;
    break;
  case 0xe:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x41;
  }
  write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
  return;
}

/* @k10d set_three_flag_bits_and_notify @ 0x000e8f60
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Sets bit 0 of two byte globals, masks a third to 2 bits, and calls two notification
 *   functions with the updated ae_values.
 * summary:
 *   The function ORs 1 into DAT_0003c009 and DAT_0003c00b, ANDs DAT_0003c00a with 3, then
 *   calls write_byte_to_ram_and_call_two_routines with arguments (8, DAT_0003c009) and (9,
 *   DAT_0003c00a), and write_masked_field_and_call_two_routines with (10, DAT_0003c00b).
 *   The callees' roles are unknown, so the specific subsystem is not determinable.
 * @end */
void set_three_flag_bits_and_notify(void)

{
  IO8(0x3c009) = IO8(0x3c009) | 1;
  write_byte_to_ram_and_call_two_routines(8,IO8(0x3c009));
  IO8(0x3c00b) = IO8(0x3c00b) | 1;
  write_masked_field_and_call_two_routines(10,IO8(0x3c00b));
  IO8(0x3c00a) = IO8(0x3c00a) & 3;
  write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
  return;
}

/* @k10d dispatch_mode_transition_000e8fc0 @ 0x000e8fc0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calls a sequence of initialization routines and branches on a mode index to invoke a
 *   specific handler.
 * summary:
 *   The function executes a fixed sequence of calls to poll_status_bit_sequence,
 *   process_state_flags_and_dispatch_000cb0c6, and others. It checks the value of
 *   _DAT_0003c21e (0-3) to call either clear_state_flags_and_set_bit or
 *   fill_four_bytes_with_pattern with an adjusted index. It finishes by setting bits 4 and
 *   5 of DAT_00000006 and calling write_byte_to_ram_and_call_two_routines with argument 9.
 * @end */
void pa_write_3c21e_4(void)

{
  byte bVar1;
  
  poll_status_bit_sequence();
  sm_process_state_flags_and_dispatch();
  if (IO16(0x3c21e) == 0) {
    clear_state_flags_and_set_bit();
  }
  if (IO16(0x3c21e) == 1) {
    fill_four_bytes_with_pattern(0);
  }
  if (IO16(0x3c21e) == 2) {
    fill_four_bytes_with_pattern(1);
  }
  if (IO16(0x3c21e) == 3) {
    fill_four_bytes_with_pattern(2);
  }
  afs_dispatch_mode_transition_3(1,0);
  call_subroutine_with_arg_9();
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0x30;
  write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
  set_flag_and_write_two_bytes();
  return;
}
