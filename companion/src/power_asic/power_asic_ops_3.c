/* power_asic_ops_3.c - Companion Power/ASIC Operations Part 3 (0xe49a4..0xe5f86)
 * Consolidated from 20 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'power'/'battery'/'charge'/'voltage'/'asic' only in module prefix (pa_), functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d poll_status_with_retry_000e49a4 @ 0x000e49a4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Polls a status flag via update_state_flag_and_dispatch_000db35a up to four times,
 *   clearing a local bit and calling check_and_run_gated_sequence on success.
 * summary:
 *   The function first checks two flag bits in DAT_0003c036 and DAT_0003c02f, calling
 *   check_state_and_dispatch if both are clear. It then calls
 *   update_state_flag_and_dispatch_000db35a; if non-zero, it writes to DAT_00000401 and
 *   DAT_00000501, calls call_d5678_with_0x14, and enters a retry loop (max 4 iterations)
 *   that re-polls update_state_flag_and_dispatch_000db35a and calls
 *   check_and_run_gated_sequence while certain bits in DAT_0003c022 and DAT_0003c330 are
 *   clear. It clears bit 7 of DAT_0000048c each iteration and resets DAT_00000001,
 *   DAT_00000401, and DAT_00000501 before returning 1 on success or 0 on failure.
 * @end */
uint32_t pa_write_401(void)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  undefined4 uVar4;
  
  sVar3 = 4;
  uVar4 = 0;
  if (((BITS8(0x3c036).b0 == 0)) && ((BITS8(0x3c02f).b0 == 0))) {
    check_state_and_dispatch();
  }
  iVar2 = afs_update_state_flag_and_dispatch();
  if (iVar2 != 0) {
    IO8(0x401) = (IO8(0x3c034) | 0x70) ^ 0xff;
    IO8(0x501) = IO8(0x3c034);
    cc_call_d5678_with_0x14();
    do {
      sVar3 = sVar3 + -1;
      bVar1 = IO8(0x48c);
      while ((bVar1 & 0x80) == 0) {
        iVar2 = afs_update_state_flag_and_dispatch();
        if (iVar2 == 0) {
          sVar3 = 0;
          break;
        }
        check_and_run_gated_sequence();
        if (((((BITS8(0x3c022).b6 != 0)) || ((IO8(0x3c330) & 1) != 0)) ||
            ((IO8(0x3c330) & 2) != 0)) ||
           (((IO8(0x3c330) & 4) != 0 || (iVar2 = test_and_clear_bit(), iVar2 != 0)))) {
          uVar4 = 1;
          sVar3 = 0;
          break;
        }
        bVar1 = IO8(0x48c);
      }
      bVar1 = IO8(0x48c);
      IO8(0x48c) = bVar1 & 0x7f;
    } while (sVar3 != 0);
    IO8(0x1) = 0;
    IO8(0x401) = 0x8f;
    IO8(0x501) = 0;
  }
  return uVar4;
}

/* @k10d poll_status_with_retry_000e4a6c @ 0x000e4a6c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status condition with a retry loop, updating control flags and calling helper
 *   functions until a timeout or success.
 * summary:
 *   The function checks several bit flags in DAT_0003c021, DAT_0003c07e, and DAT_0003c193
 *   to determine an execution path. It then enters a loop (up to 4 iterations) that calls
 *   pa_read_484 and check_and_run_gated_sequence, while checking
 *   DAT_0003c022 and DAT_0003c330 bits and calling test_and_clear_bit to test for a
 *   condition. It updates various DAT_0000xxxx and DAT_0003c0xx flags during the process
 *   and returns 1 if the final status check indicates a specific state.
 * @end */
uint32_t pa_set_0_b0(void)

{
  volatile uint8_t standby_rd;   /* fcc drops a discarded volatile read */
  byte bVar1;
  int iVar3;
  short sVar4;
  undefined4 uVar5;
  
  sVar4 = 4;
  uVar5 = 0;
  if ((BITS8(0x3c193).b7 == 0)) {
    if ((((BITS8(0x3c021).b4 == 0)) && ((BITS8(0x3c07e).b5 != 0))) &&
       (pa_read_484(), (BITS8(0x3c021).b7 != 0))) {
      if ((BITS8(0x3f50e).b1 == 0)) {
        bVar1 = IO8(0xd);
        IO8(0xd) = bVar1 | 1;
      }
      else {
        bVar1 = IO8(0xd);
        IO8(0xd) = bVar1 & 0xfe;
      }
    }
    BITS8(0x0).b0 = 0;
    BITS8(0x48c).b6 = 1;
    IO8(0x401) = (IO8(0x3c034) | 0x70) ^ 0xff;
    IO8(0x501) = IO8(0x3c034);
    cc_call_d5678_with_0x14();
    if (((BITS8(0x3c021).b4 == 0)) && ((BITS8(0x3c07e).b5 != 0))) {
      if (((BITS8(0x3c393).b0 == 0)) || ((BITS8(0x3c067).b4 == 0))) {
        IO8(0x40) = 0;
        IO8(0x41) = IO8(0x3c034);
      }
      else {
        IO8(0x41) = 0;
      }
      do {
        sVar4 = sVar4 + -1;
        BITS8(0x48c).b6 = 1;
        BITS8(0x3c05d).b3 = 1;
        pa_read_484();
        IO8(0x481) = 0x91;
        standby_rd = IO8(0x481);   /* stock: STBC written, read back twice, 5 NOPs */
        (void)standby_rd;
        standby_rd = IO8(0x481);
        (void)standby_rd;
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        BITS8(0x3c05d).b3 = 0;
        BITS8(0x48c).b6 = 0;
        bVar1 = IO8(0x48c);
        while ((bVar1 & 0x80) == 0) {
          check_and_run_gated_sequence();
          if (((((IO8(0x3c022) & 0x40) != 0) || ((IO8(0x3c330) & 1) != 0)) ||
              ((IO8(0x3c330) & 2) != 0)) ||
             (((IO8(0x3c330) & 4) != 0 || (iVar3 = test_and_clear_bit(), iVar3 != 0)))) {
            uVar5 = 1;
            sVar4 = 0;
            break;
          }
          bVar1 = IO8(0x48c);
        }
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
      } while (sVar4 != 0);
      IO8(0x41) = 0;
      __EI();
    }
    else {
      IO8(0x40) = 0;
      IO8(0x41) = IO8(0x3c034) | 0x10;
      do {
        sVar4 = sVar4 + -1;
        BITS8(0x48c).b6 = 1;
        IO8(0x481) = 0x51;
        (void)IO8(0x481);
        (void)IO8(0x481);
        BITS8(0x48c).b6 = 0;
        __EI();
        BITS8(0x48c).b6 = 0;
        bVar1 = IO8(0x48c);
        while ((bVar1 & 0x80) == 0) {
          check_and_run_gated_sequence();
          if ((((IO8(0x3c022) & 0x40) != 0) || ((IO8(0x3c330) & 1) != 0)) ||
             (((IO8(0x3c330) & 2) != 0 ||
              (((IO8(0x3c330) & 4) != 0 || (iVar3 = test_and_clear_bit(), iVar3 != 0)))))) {
            uVar5 = 1;
            sVar4 = 0;
            break;
          }
          bVar1 = IO8(0x48c);
        }
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
      } while (sVar4 != 0);
      IO8(0x41) = 0;
      __EI();
    }
    check_and_run_gated_sequence();
    if ((((IO8(0x3c022) & 0x40) != 0) || ((IO8(0x3c330) & 1) != 0)) ||
       (((IO8(0x3c330) & 2) != 0 ||
        (((IO8(0x3c330) & 4) != 0 || (iVar3 = test_and_clear_bit(), iVar3 != 0)))))) {
      uVar5 = 1;
    }
    IO8(0x1) = 0;
    IO8(0x401) = 0x8f;
    IO8(0x501) = 0;
    bVar1 = IO8(0x40);
    if ((bVar1 & 0x40) != 0) {
      bVar1 = IO8(0x40);
      IO8(0x40) = bVar1 & 0xbf;
      BITS8(0x3c02b).b1 = 1;
    }
    bVar1 = IO8(0x3);
    if (((((bVar1 & 4) != 0) && (bVar1 = IO8(0x3), (bVar1 & 8) != 0)) &&
        (bVar1 = IO8(0x3), (bVar1 & 0x20) != 0)) && (bVar1 = IO8(0x3), (bVar1 & 0x40) != 0))
    {
      BITS8(0x3c02b).b1 = 0;
    }
  }
  return uVar5;
}

/* @k10d wait_for_status_bit_7 @ 0x000e4cb0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls DAT_0000048c for bit 7 to be set, repeating up to 4 times with a write to
 *   DAT_00000481.
 * summary:
 *   The function initializes a counter to 4 and calls pa_read_484. It
 *   conditionally toggles bit 0 of DAT_0000000d based on bits in DAT_0003c021 and
 *   DAT_0003f50e. It then enters a loop that calls pa_read_484, writes
 *   0x91 to DAT_00000481, and waits for bit 7 of DAT_0000048c to be set before clearing it.
 *   Finally, it resets several global variables (DAT_00000041, DAT_00000001, DAT_00000501)
 *   and sets DAT_00000401 to 0x8f.
 * @end */
uint32_t wait_for_status_bit_7(void)

{
  volatile uint8_t standby_rd;   /* fcc drops a discarded volatile read */
  byte bVar1;
  short sVar3;
  
  sVar3 = 4;
  pa_read_484();
  if ((BITS8(0x3c021).b7 != 0)) {
    if ((BITS8(0x3f50e).b1 == 0)) {
      bVar1 = IO8(0xd);
      IO8(0xd) = bVar1 | 1;
    }
    else {
      bVar1 = IO8(0xd);
      IO8(0xd) = bVar1 & 0xfe;
    }
  }
  BITS8(0x0).b0 = 0;
  BITS8(0x48c).b6 = 1;
  do {
    pa_read_484();
    sVar3 = sVar3 + -1;
    BITS8(0x48c).b6 = 1;
    IO8(0x481) = 0x91;
    standby_rd = IO8(0x481);   /* stock: STBC written, read back twice, 5 NOPs */
    (void)standby_rd;
    standby_rd = IO8(0x481);
    (void)standby_rd;
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    BITS8(0x48c).b6 = 0;
    bVar1 = IO8(0x48c);
    while ((bVar1 & 0x80) == 0) {
      bVar1 = IO8(0x48c);
    }
    bVar1 = IO8(0x48c);
    IO8(0x48c) = bVar1 & 0x7f;
  } while (sVar3 != 0);
  IO8(0x41) = 0;
  __EI();
  IO8(0x1) = 0;
  IO8(0x401) = 0x8f;
  IO8(0x501) = 0;
  return 0;
}

/* @k10d FUN_000e4d52 @ 0x000e4d52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t pa_set_3c020_b5(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  BITS8(0x3c020).b5 = 1;
  uVar3 = 0;
  BITS8(0x3c07f).b3 = 0;
  BITS8(0x3c02b).b3 = 0;
  set_flags_if_bit3_set();
  BITS8(0x41).b6 = 0;
  bVar1 = IO8(0x40);
  IO8(0x40) = bVar1 & 0xbf;
  iVar2 = afs_set_flag_and_call_helper_1();
  if (iVar2 == 1) {
    cc_call_d5642_with_100();
  }
  afs_read_ps_and_dispatch_on_flag();
  call_subroutine_with_arg_9();
  initialize_status_flags_000c8950();
  cc_check_and_run_state_transitions();
  if (((BITS8(0x3c00b).b6 == 0)) && ((IO8(0x3c02f) & 1) == 0)) {
    pa_set_3c32c_b1_2();
    if (((BITS8(0x3f3e1).b7 == 0)) && ((IO8(0x3c066) & 1) != 0)) {
      configure_and_wait_status_flags();
      cc_call_subroutine_with_arg_0x4e();
      cc_call_d5afc_with_0x52();
      cc_call_d5afc_with_0x55();
      cc_toggle_bit_and_dispatch_c();
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 2;
    }
  }
  lens_read_bytes_if_enabled(0x60,(volatile void *)&DAT_0003c12c,1);
  cc_call_subroutine_with_arg_two();
  afs_read_ps_and_dispatch_on_flag();
  if (((BITS8(0x3c003).b4 == 0)) && ((BITS8(0x3c030).b2 == 0))) {
    BITS8(0x3c00b).b3 = 1;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  }
  if ((((IO8(0x3c066) & 2) == 0) && ((IO8(0x3c066) & 1) != 0)) && ((BITS8(0x3c395).b5 == 0))) {
    cc_toggle_bit_and_dispatch_a();
  }
  if ((BITS8(0x3c067).b7 == 0)) {
    update_state_flags_and_dispatch();
  }
  if (((IO8(0x3c02f) & 1) == 0) && (iVar2 = pa_read_3c003(), iVar2 != 0)) {
    lens_set_3c130_b3();
    lens_set_flag_two_bits();
    afs_dispatch_status_and_write_nibbles();
    ae_toggle_flag_and_call_two_routines();
    afs_dispatch_sequential_subroutines();
    iVar2 = poll_status_and_set_flags();
    if (iVar2 == 0) {
      cc_call_subroutine_with_ten();
      cc_call_subroutine_with_ten();
      BITS8(0x3c32c).b1 = 0;
      uVar3 = 1;
    }
    else {
      pa_read_484();
    }
  }
  IO8(0x3c020) = IO8(0x3c020) & 0xdf;
  return uVar3;
}

/* @k10d run_camera_state_loop_000e4eaa @ 0x000e4eaa
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Executes a continuous state machine loop that updates camera status flags and calls
 *   subsystem handlers based on current conditions.
 * summary:
 *   The function initializes several global state variables and enters an infinite loop.
 *   Each iteration calls a sequence of handler functions, checks status flags in
 *   DAT_0003c023 and DAT_0003f50e, and conditionally invokes further processing or exits
 *   the loop. It manipulates bit flags in DAT_0003c020, DAT_0003c066, and DAT_0003c07e to
 *   track state transitions.
 * @end */
void pa_set_3c020_b6(void)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  
  BITS8(0x3c020).b6 = 1;
  handle_15bit_event_code(*(const ushort *)(0xfc5e0 + (uint)IO8(0x3c467) * 2));
  bVar1 = IO8(0x403);
  if ((bVar1 & 0x6c) != 0) {
    clear_and_reset_flag_bytes();
  }
  IO8(0x3c066) = IO8(0x3c066) & 0xcf;
  IO8(0x3c07e) = IO8(0x3c07e) & 0xef | 0x20;
  __EI();
  IO16(0x3ce7a) = 0;
  afs_update_state_flags_and_status_byte(0);
  update_state_word_from_flags();
  IO8(0xdb) = 0x1f;
  IO16(0xd8) = 0;
  IO16(0xea) = 32000;
  IO16(0xe8) = 0x100;
  IO16(0xec) = 3;
  IO8(0xdb) = 0xb;
  do {
    update_low_address_byte_state();
    configure_timer_channels();
    pa_set_3c086_b2();
    dispatch_on_flag_bit2();
    pa_set_3c066_b4_1();
    update_two_counter_deltas();
    cc_update_camera_state_flags();
    iVar3 = pa_set_3c07e_b4();
    if ((iVar3 != 0) || (iVar3 = check_two_flag_bits_clear(), iVar3 != 0)) {
      if ((BITS8(0x3f55e).b4 != 0)) {
        afs_clear_state_block_and_dispatch();
      }
LAB_000e51c8:
      BITS8(0x3c020).b6 = 0;
      return;
    }
    pa_read_5();
    branch_on_two_flag_states();
    check_and_run_gated_sequence();
    afs_dispatch_state_transition_3();
    pa_set_3c022_b2();
    if ((((BITS8(0x3ce01).b0 == 0)) || ((BITS8(0x3ce05).b0 != 0))) && ((BITS8(0x3ce06).b0 == 0))) {
      if (((IO8(0x3c023) & 4) != 0) && ((BITS8(0x3f50e).b5 == 0))) {
        if ((IO8(0x3c023) & 4) != 0) {
          bVar1 = IO8(0x147);
          while (((bVar1 & 0x10) == 0 && (sm_adjust_and_call_subroutine(), (IO8(0x3c023) & 4) != 0))) {
            bVar1 = IO8(0x147);
          }
        }
        clear_state_flags_and_notify();
        sVar2 = IO16(0x3ce18);
        do {
          sm_adjust_and_call_subroutine();
        } while ((IO16(0x3ce18) - sVar2 & 0xffU) < (ushort)IO8(0x3f51c));
      }
      sm_adjust_and_call_subroutine_wrapper();
      lens_empty_stub_3();
      lens_set_79_b7_1();
      lens_set_79_b7_2();
      check_and_run_gated_sequence();
      iVar3 = check_unknown_flag_condition();
      if (iVar3 == 0) {
        BITS8(0x3c07f).b3 = 0;
      }
      if ((BITS8(0x3c07f).b3 == 0)) {
        if ((((BITS8(0x3f55e).b4 == 0)) && ((BITS8(0x3c02b).b3 == 0))) &&
           ((BITS8(0x3c07e).b6 == 0))) {
          lens_set_6_b6_1();
        }
        else {
          lens_set_6_b6_2(0);
        }
        check_and_run_gated_sequence();
      }
      else {
        BITS8(0x3c02b).b3 = 0;
      }
      sm_adjust_and_call_subroutine_wrapper();
      afs_dispatch_status_and_write_nibbles();
      process_camera_state_flags_000c4a56();
      afs_dispatch_mode_transition_sequence();
      if (((IO8(0x3c392) == '\x02') && ((IO8(0x3c066) & 1) != 0)) &&
         ((IO16(0x3c024) & 0x1ff) == 0x1ff)) {
        update_state_flags_and_dispatch();
      }
      if ((BITS8(0x3f504).b0 != 0)) {
        cc_process_pending_event_flags();
        poll_keypad_until_release();
      }
    }
    else {
      process_camera_state_flags_000c4a56();
    }
    check_state_and_dispatch();
    if ((((BITS8(0x3c038).b7 == 0)) || ((BITS8(0x3f3e1).b7 != 0))) || ((IO8(0x3c066) & 1) == 0))
    {
      cc_dispatch_state_transition(1);
    }
    else if (IO16(0x3c024) == 0) {
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) != 0) {
        iVar3 = pa_check_flag_bits_3c395();
        if (iVar3 == 1) {
          bVar1 = IO8(0xa);
          IO8(0xa) = bVar1 & 0x7f;
          break;
        }
        bVar1 = IO8(0x1);
        if ((bVar1 & 4) != 0) break;
        sm_adjust_and_call_subroutine_wrapper();
        bVar1 = IO8(0x5);
      }
      cc_store_param_and_call_sequence(1);
    }
    else {
      BITS8(0x3c038).b7 = 0;
    }
    process_mode_transition_request();
    clear_flag_and_run_cleanup();
    sm_process_state_flags_and_dispatch();
    afs_dispatch_mode_transition_3(1,0);
    update_value_if_flags_set();
    process_pending_state_flags();
    afs_call_if_flag_0x12_set();
    pa_set_f6_b7();
    iVar3 = poll_status_until_clear();
    if (iVar3 == 0) {
      sm_run_event_dispatch_loop();
    }
    BITS8(0x3c022).b1 = 0;
    iVar3 = decrement_and_check_counter();
    if (iVar3 == 0) {
      if ((BITS8(0x3f55e).b4 != 0)) {
        afs_clear_state_block_and_dispatch();
      }
      goto LAB_000e51c8;
    }
    increment_state_counters();
  } while( true );
}

/* @k10d poll_status_until_clear @ 0x000e51d4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Sets a flag, polls a status function in a loop until it returns non-1 or a condition is
 *   met, and clears the flag.
 * summary:
 *   The function sets bit 2 of DAT_0003c07f and calls FUN_000cdeb8. It then checks several
 *   flag bits in DAT_0003ce01, DAT_0003ce05, and DAT_0003ce06. If the conditions are met,
 *   it calls update_state_flag_and_dispatch_000db35a and
 *   process_camera_state_flags_000c4a56. If update_state_flag_and_dispatch_000db35a returns
 *   1, it enters a loop that repeatedly calls update_state_flag_and_dispatch_000db35a,
 *   process_camera_state_flags_000c4a56, check_and_run_gated_sequence, and FUN_000cdeb8,
 *   checking evaluate_state_transition and flag bits to determine when to exit. It clears
 *   bit 6 of DAT_000000ed and bit 2 of DAT_0003c07f before returning the last value from
 *   update_state_flag_and_dispatch_000db35a.
 * @end */
int poll_status_until_clear(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  BITS8(0x3c07f).b2 = 1;
  iVar3 = 0;
  sm_adjust_and_call_subroutine_wrapper();
  if ((((BITS8(0x3ce01).b0 == 0)) || ((BITS8(0x3ce05).b0 != 0))) && ((BITS8(0x3ce06).b0 == 0))) {
    iVar3 = afs_update_state_flag_and_dispatch();
    process_camera_state_flags_000c4a56();
    if (iVar3 == 1) {
      bVar1 = IO8(0xed);
      if ((((bVar1 & 0x40) != 0) && (iVar2 = evaluate_state_transition(), iVar2 == 4)) &&
         ((IO8(0x3ce62) & 2) == 0)) {
        afs_clear_flag_and_reset_state();
        afs_set_flag_and_call_helper_1();
        iVar3 = 0;
      }
      if (iVar3 == 1) {
        bVar1 = IO8(0xed);
        while ((bVar1 & 0x40) == 0) {
          iVar3 = afs_update_state_flag_and_dispatch();
          process_camera_state_flags_000c4a56();
          check_and_run_gated_sequence();
          sm_adjust_and_call_subroutine_wrapper();
          iVar2 = evaluate_state_transition();
          if (((iVar2 == 4) && (iVar3 == 1)) && ((IO8(0x3ce62) & 2) == 0)) {
            afs_clear_flag_and_reset_state();
            afs_set_flag_and_call_helper_1();
            iVar3 = 0;
          }
          sm_check_and_clear_flag_bit();
          sm_adjust_and_call_subroutine_wrapper();
          if (iVar3 != 1) break;
          bVar1 = IO8(0xed);
        }
      }
    }
    bVar1 = IO8(0xed);
    IO8(0xed) = bVar1 & 0xbf;
  }
  IO8(0x3c07f) = IO8(0x3c07f) & 0xfb;
  return iVar3;
}

/* @k10d conditional_call_on_flag_bit2 @ 0x000e52aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls FUN_000cdeb8 if bit 2 of DAT_0003c07f is set.
 * summary:
 *   Checks bit 2 (value 4) of the global byte DAT_0003c07f. If set, invokes the single
 *   callee FUN_000cdeb8 and returns. No other side effects or arguments are visible.
 * @end */
void conditional_call_on_flag_bit2(void)

{
  if ((BITS8(0x3c07f).b2 != 0)) {
    sm_adjust_and_call_subroutine_wrapper();
  }
  return;
}

/* @k10d FUN_000e52be @ 0x000e52be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void pa_set_3c020_b7(void)

{
  BITS8(0x3c020).b7 = 1;
  clear_multiple_status_flags();
  afs_clear_bit7_and_call_helper();
  lens_handle_flag_80_event();
  lens_clear_flag_both_bits();
  sm_reset_state_flags_and_call_initializers();
  clear_flag_bit_and_counter();
  pa_write_3c021_1();
  clear_three_status_bits();
  write_byte_to_ram_and_call_two_routines(0xb,1);
  write_masked_field_and_call_two_routines(0xf,0);
  IO8(0x3c020) = IO8(0x3c020) & 0x7f;
  return;
}

/* @k10d clear_dat_0003c01e @ 0x000e5314
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets the global variable DAT_0003c01e to zero.
 * summary:
 *   The function performs a single write operation, assigning the value 0 to the global
 *   variable DAT_0003c01e. It has no other side effects, does not call any other functions,
 *   and returns immediately. The specific role or meaning of DAT_0003c01e is not
 *   determinable from the provided pseudocode.
 * @end */
void pa_write_3c01e(void)

{
  __DI();
  __set_il(0x11);
  IO8(0x3c01e) = 0;
  return;
}

/* @k10d set_flags_if_bit3_set @ 0x000e5322
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets three global variables to specific values if bit 3 of DAT_0003f50e is set.
 * summary:
 *   Checks if bit 3 (value 8) of the global variable DAT_0003f50e is set. If it is, it sets
 *   DAT_00007004 to 1, DAT_00000486 to 1, DAT_00000487 to 0xf0, and DAT_0000048a to 0. No
 *   other actions are taken.
 * @end */
void set_flags_if_bit3_set(void)

{
  if ((BITS8(0x3f50e).b3 != 0)) {
    DAT_00007004 = 1;
    IO8(0x486) = 1;
    IO8(0x487) = 0xf0;
    IO8(0x48a) = 0;
  }
  return;
}

/* @k10d initialize_global_state @ 0x000e534c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a large set of constant values to global data variables and calls two helper
 *   functions.
 * summary:
 *   The function sets numerous DAT_ globals to specific constants, including zeros and
 *   small integers. It calls initialize_ram_control_words and FUN_000e5524 early in the
 *   sequence. It conditionally calls clear_bit_flags_in_dat_block based on a bit in
 *   DAT_0003c066.
 * @end */
void initialize_global_state(void)

{
  IO8(0x481) = 0x11;
  IO8(0x486) = 1;
  IO8(0x487) = 0xf0;
  IO8(0x48a) = 0;
  initialize_ram_control_words();
  pa_write_9a();
  IO16(0x64) = 3;
  IO8(0x67) = 2;
  IO16(0x62) = 0x10b2;
  IO8(0x60) = 0;
  IO16(0x72) = 0x10b2;
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  IO16(0x96) = 0;
  IO16(0x92) = 0;
  IO8(0x42d) = 0;
  IO16(0x4e) = 0;
  IO16(0x56) = 0;
  IO16(0x5e) = 0;
  IO16(0xce) = 0;
  IO8(0xd7) = 0x10;
  IO8(0xdb) = 0x10;
  IO16(0xee) = 0;
  IO16(0xec) = 0;
  IO8(0xe3) = 0;
  if ((BITS8(0x3c05d).b6 == 0)) {
    IO16(0x126) = 0;
    IO16(0x12e) = 0;
    IO16(0x136) = 0;
  }
  IO16(0x13e) = 0x200;
  IO16(0x146) = 0;
  if ((IO8(0x3c066) & 1) == 0) {
    IO16(0x14e) = 0;
  }
  IO16(0x118) = 0;
  IO16(0x11a) = 0;
  IO16(0x13a) = 0x3c0;
  IO16(0x13c) = 0x2f;
  IO8(0xb7) = 0;
  IO8(0xbb) = 0;
  IO16(0xb0) = 0;
  IO16(0xb4) = 0x800;
  IO16(0xb8) = 0x800;
  IO16(0x42) = 0;
  IO16(0xd2) = 2;
  IO8(0x466) = 0x14;
  IO8(0x45d) = 0x10;
  IO8(0x449) = 0x10;
  IO8(0x460) = 0x14;
  IO8(0x461) = 0x13;
  IO8(0x46e) = 0x14;
  IO8(0x46b) = 0x14;
  IO8(0x46c) = 0x14;
  IO8(0x45a) = 0x14;
  IO8(0x440) = 0x15;
  IO8(0x441) = 0x15;
  IO8(0x442) = 0x15;
  IO8(0x443) = 0x15;
  IO8(0x445) = 0x15;
  IO8(0x455) = 0x10;
  IO8(0x444) = 0x15;
  IO8(0x446) = 0x15;
  IO8(0x462) = 0x1f;
  IO8(0x463) = 0x1f;
  if ((IO8(0x3c066) & 1) == 0) {
    cc_clear_bit_flags_in_dat_block();
  }
  return;
}

/* @k10d FUN_000e5524 @ 0x000e5524
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void pa_write_9a(void)

{
  byte bVar1;
  
  IO8(0x9a) = 0x10;
  IO8(0x9b) = 0;
  IO8(0x98) = 0;
  afs_dispatch_mode_transition_3(0,0);
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0x40;
  return;
}

/* @k10d initialize_ram_control_words @ 0x000e554c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a fixed set of constants and conditionally masked values to a block of RAM
 *   control/status words.
 * summary:
 *   The function performs a series of direct stores to addresses in the
 *   0x00000000-0x00000503 range. It uses bits from DAT_0003c066, DAT_0003c00f,
 *   DAT_0003c05d, and DAT_0003c021/22 to conditionally set or clear specific fields in the
 *   target words. No callees are invoked, and the function returns void.
 * @end */
void initialize_ram_control_words(void)
{
  byte bVar1;
  
  IO8(0x0) = 0x60;
  IO8(0x400) = 0xff;
  IO8(0x420) = 0;
  IO8(0x1) = 0;
  IO8(0x401) = 0x8f;
  if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x2) = 0;
  }
  else {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0x80;
  }
  IO8(0x402) = 0x7f;
  IO8(0x422) = 0;
  if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x3) = 0;
    IO8(0x403) = 0x93;
    IO8(0x503) = 0x6c;
    IO8(0x423) = 0;
  }
  else {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 & 3;
    IO8(0x403) = 0x93;
    IO8(0x503) = 0x6c;
    bVar1 = IO8(0x423);
    IO8(0x423) = bVar1 & 3;
  }
  IO8(0xac) = 0;
  IO8(0x4) = 0;
  IO8(0x404) = 0xff;
  IO8(0x424) = 0x8f;
  if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x5) = 0x18;
  }
  else {
    bVar1 = IO8(0x5);
    IO8(0x5) = bVar1 | 0x18;
    bVar1 = IO8(0x5);
    IO8(0x5) = bVar1 & 0x1f;
  }
  IO8(0x405) = 0x98;
  IO8(0x425) = 0;
  if ((BITS8(0x3c00f).b6 == 0)) {
    IO8(0x6) = 0;
  }
  IO8(0x406) = 0xf0;
  IO8(0x426) = 0;
  IO8(0x7) = 0;
  IO8(0x407) = 0;
  IO8(0x427) = 0;
  if ((BITS8(0x3c05d).b6 == 0)) {
    IO8(0x8) = 1;
  }
  IO8(0x408) = 0xfb;
  IO8(0x428) = 0;
  IO8(0x9) = 0xb1;
  IO8(0x409) = 0xff;
  IO8(0x429) = 0;
  if ((BITS8(0x3c066).b0 == 0)) {
    if ((BITS8(0x3c067).b0 == 0)) {
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0x18;
    }
    else {
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0x1c;
    }
  }
  else {
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xde;
  }
  bVar1 = IO8(0x8);
  if ((bVar1 & 1) == 0) {
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 | 0x10;
  }
  else {
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xef;
  }
  IO8(0x40a) = 0xfe;
  IO8(0x42a) = 0;
  bVar1 = IO8(0xb);
  IO8(0xb) = bVar1 & 8;
  if ((BITS8(0x3c022).b0 == 0)) {
    IO8(0xb) = 0;
  }
  IO8(0x40b) = 0xf;
  IO8(0x42b) = 0;
  IO8(0xc) = 0;
  IO8(0x40c) = 0;
  IO8(0x42c) = 0;
  if ((BITS8(0x3c00f).b6 == 0)) {
    IO8(0xd) = 0;
  }
  if ((BITS8(0x3c021).b7 == 0)) {
    IO8(0x40d) = 2;
  }
  else {
    IO8(0x40d) = 3;
  }
  IO8(0xf) = 0x18;
  IO8(0x40f) = 0x18;
  IO8(0x42f) = 0;
  return;
}

/* @k10d configure_gpio_port_bits @ 0x000e579a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Writes specific bit patterns to GPIO port registers based on state flags.
 * summary:
 *   The function reads several state flags from DAT_0003c0xx and calls
 *   write_byte_to_ram_and_call_two_routines and write_masked_field_and_call_two_routines
 *   with computed values. It appears to configure output levels or directions for a byte-
 *   addressed GPIO port, likely the key port at 0x40060000, by masking and combining flag
 *   bits. The final call to pa_read_3c008(0) may trigger an update or
 *   interrupt.
 * @end */
void configure_gpio_port_bits(void)

{
  if ((BITS8(0x3c067).b0 == 0)) {
    write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0x9f | 0x10);
  }
  else {
    write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0x9f | 0x90);
  }
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b) & 0xce);
  write_byte_to_ram_and_call_two_routines(8,IO8(0x3c009) | 0xdf);
  write_byte_to_ram_and_call_two_routines(6,0x50);
  if ((IO8(0x3c066) & 1) == 0) {
    if ((BITS8(0x3c067).b0 == 0)) {
      write_byte_to_ram_and_call_two_routines(10,0);
    }
    else {
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b) & 0xe);
    }
  }
  else {
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b) & 0xce);
  }
  write_byte_to_ram_and_call_two_routines(9,0x70);
  write_byte_to_ram_and_call_two_routines(8,0xff);
  pa_read_3c008(0);
  write_byte_to_ram_and_call_two_routines(0xb,1);
  if ((BITS8(0x3c00f).b6 == 0)) {
    write_byte_to_ram_and_call_two_routines(0xc,0);
  }
  write_masked_field_and_call_two_routines(0xf,0);
  return;
}

/* @k10d update_low_address_byte_state @ 0x000e58ea
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Conditionally writes a set of byte values to low-address globals based on state flags.
 * summary:
 *   The function checks bit 3 of DAT_0003c395 and, if clear, updates several bytes at
 *   addresses 0x401, 0x403, 0x501, and 0x503. It calls call_d5678_with_0x14 three times and
 *   manipulates bit fields from DAT_0003c126 and DAT_0003c143 to determine the final value
 *   written to DAT_00000503. It also sets bits 2 and 3 of DAT_0003c066.
 * @end */
void __attribute__((noinline)) update_low_address_byte_state(void)

{
  byte bVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar5;
  
  if ((BITS8(0x3c395).b3 == 0)) {
    bVar3 = IO8(0x403);
    bVar1 = IO8(0x503);
    IO8(0x401) = 0;
    IO8(0x501) = 0xaf;
    IO8(0x403) = 3;
    IO8(0x503) = 0xfc;
    cc_call_d5678_with_0x14();
    cc_call_d5678_with_0x14();
    cc_call_d5678_with_0x14();
    IO8(0x3c080) = IO8(0x7);
    IO16(0x3c032) = IO16(0x3c030);
    uVar5 = IO8(0x1);
    uVar2 = IO8(0x3);
    IO16(0x3c030) = CONCAT11(uVar5,uVar2) & 0xfffc;
    if (((BITS8(0x3c126).b5 == 0)) || ((BITS8(0x3c143).b6 == 0))) {
      bVar4 = 0x6c;
    }
    else {
      bVar4 = 0xfc;
    }
    IO8(0x503) = bVar1 & bVar4;
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x40;
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 & 3;
    if ((BITS8(0x3c022).b0 == 0)) {
      uVar5 = 0x8f;
      IO8(0x501) = 0;
    }
    else {
      uVar5 = 0x80;
      IO8(0x501) = 0xf;
    }
    IO8(0x401) = uVar5;
    IO8(0x403) = bVar3 | 3;
    IO8(0x3c066) = IO8(0x3c066) | 0xc;
  }
  return;
}

/* @k10d configure_timer_channels @ 0x000e59e4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Configures multiple timer channels by writing control values and copying state
 *   registers.
 * summary:
 *   The function checks a flag in DAT_0003c395 and, if clear, calls
 *   write_masked_field_and_call_two_routines and write_byte_to_ram_and_call_two_routines
 *   with various parameters to configure timer-like hardware. It copies several
 *   DAT_0003c0xx values to other locations and calls lens_set_0_b6 with indices 0, 1, and 2.
 *   The specific hardware subsystem is not identified in the brief, so the name reflects
 *   the mechanical pattern of configuring multiple channels.
 * @end */
void configure_timer_channels(void)

{
  if ((BITS8(0x3c395).b3 == 0)) {
    write_masked_field_and_call_two_routines(6,0xf);
    write_byte_to_ram_and_call_two_routines(8,0xdf);
    write_masked_field_and_call_two_routines(0x16,0x50);
    write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0xef | 0x60);
    cc_call_d5678_with_0x14();
    IO8(0x3c03b) = IO8(0x3c000);
    IO8(0x3c03c) = IO8(0x3c001);
    IO8(0x3c03d) = IO8(0x3c003);
    IO8(0x3c039) = IO8(0x3c035);
    IO8(0x3c03a) = IO8(0x3c036);
    lens_set_0_b6(0);
    lens_set_0_b6(1);
    IO8(0x3c035) = IO8(0x3c001);
    write_nibble_to_ram_region(0x13);
    lens_set_0_b6(2);
    if ((BITS8(0x3c002).b5 == 0)) {
      BITS8(0x3c129).b0 = 0;
    }
    else {
      BITS8(0x3c129).b0 = 1;
    }
    write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0xdf | 0x50);
    cc_call_d5678_with_0x14();
    lens_set_0_b6(1);
    IO8(0x3c036) = IO8(0x3c001);
    write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0xbf | 0x30);
    cc_call_d5678_with_0x14();
    lens_set_0_b6(1);
    if ((((IO8(0x3c001) & 7) >> 2 ^ 0xffffffff) & 1) == 0) {
      IO8(0x3c037) = IO8(0x3c001) & 0xfb;
    }
    else {
      IO8(0x3c037) = IO8(0x3c001) | 4;
    }
    write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0x9f | 0x10);
    write_masked_field_and_call_two_routines(6,0);
    write_masked_field_and_call_two_routines(0x16,0x50);
    write_byte_to_ram_and_call_two_routines(8,0xff);
    if ((BITS8(0x3c000).b2 != 0)) {
      BITS8(0x3c05d).b5 = 0;
    }
  }
  return;
}

/* @k10d update_status_flags_000e5cc2 @ 0x000e5cc2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears and conditionally sets bits in a cluster of status/control bytes based on
 *   complex logical conditions.
 * summary:
 *   The function initializes DAT_0003c034 to 0 and clears specific bits in DAT_0003c022,
 *   DAT_0003c05d, DAT_0003c067, and DAT_0003c021. It then evaluates a series of bitwise
 *   conditions on various DAT_0003cxxx globals to set specific bits in these registers,
 *   including setting DAT_0003c034 to 0x4b or 0xb. Finally, it clears bit 3 of DAT_0003c021
 *   and calls update_status_flag_bit0.
 * @end */
void pa_set_3c022_b2(void)

{
  IO8(0x3c034) = 0;
  BITS8(0x3c022).b2 = 0;
  BITS8(0x3c05d).b0 = 0;
  BITS8(0x3c067).b7 = 0;
  BITS8(0x3c021).b1 = 0;
  if (((BITS8(0x3c030).b2 == 0)) && ((BITS8(0x3c02f).b0 == 0))) {
    if (((IO8(0x3c02b) & 2) == 0) && ((BITS8(0x3c020).b4 != 0))) {
      IO8(0x3c034) = 0x4b;
    }
    else {
      IO8(0x3c034) = 0xb;
    }
    if ((((((IO8(0x3c030) & 0xb) != 0xb) || ((IO8(0x3c000) & 0xb6) != 0xb6)) ||
         ((IO8(0x3c035) & 0x9f) != 0x9f)) ||
        (((IO8(0x3c035) & 0x7f) >> 5 != (IO8(0x3c039) & 0x7f) >> 5 ||
         ((int)((uint)IO8(0x3c021) << 0x1a) < 0)))) ||
       (((IO8(0x3c037) & 0x4b) != 0x4b ||
        (((IO8(0x3c036) & 0x80) != 0x80 || ((IO8(0x3c036) & 0x1e) != (IO8(0x3c03a) & 0x1e))))))) {
      IO8(0x3c022) = IO8(0x3c022) | 4;
    }
    if (IO8(0x3c081) == '\x05') {
      IO8(0x3c081) = '\0';
      IO8(0x3c022) = IO8(0x3c022) | 4;
    }
    if (((IO8(0x3c022) & 4) != 0) || ((BITS8(0x3c000).b0 == 0))) {
      IO8(0x3c05d) = IO8(0x3c05d) | 1;
    }
    if (((BITS8(0x3c035).b7 == 0)) || ((BITS8(0x3c000).b5 == 0))) {
      IO8(0x3c067) = IO8(0x3c067) | 0x80;
    }
    if (((BITS8(0x3f504).b4 == 0)) &&
       ((((((BITS8(0x3c129).b0 != 0) && ((BITS8(0x3c127).b0 == 0))) && (IO8(0x3c3b5) == '\0')) ||
         ((((BITS8(0x3c4d3).b3 != 0) && ((BITS8(0x3c07f).b0 == 0))) && ((IO8(0x3c393) & 2) != 0)))) ||
        (((((IO8(0x3c02b) & 0x20) != 0 && (((IO8(0x3c393) & 2) != 0 || ((IO8(0x3c393) & 4) != 0))))
          || ((IO8(0x3c393) & 8) != 0)) || (((BITS8(0x3c4df).b0 != 0) && ((IO8(0x3c393) & 2) != 0))))
        )))) {
      IO8(0x3c021) = IO8(0x3c021) | 2;
    }
  }
  IO8(0x3c021) = IO8(0x3c021) & 0xdf;
  update_status_flag_bit0();
  return;
}

/* @k10d update_status_flag_bit0 @ 0x000e5e40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 0 of DAT_0003c021 and conditionally sets it based on a complex state machine
 *   of other DAT globals.
 * summary:
 *   The function first clears bit 0 of DAT_0003c021. It then evaluates a nested series of
 *   bitwise checks on DAT_0003c037, DAT_0003c127, DAT_0003c126, DAT_0003c143, DAT_0003c101,
 *   and DAT_0003c12c. If specific combinations of these bits are met, it sets bit 0 of
 *   DAT_0003c021. No external functions are called.
 * @end */
void update_status_flag_bit0(void)

{
  BITS8(0x3c021).b0 = 0;
  if ((IO8(0x3c037) & 0x3f) >> 4 != 1) {
    if ((BITS8(0x3c127).b7 == 0)) {
      if (((BITS8(0x3c126).b5 == 0)) || ((BITS8(0x3c143).b6 == 0))) {
        if ((BITS8(0x3c127).b5 == 0)) {
          if ((((BITS8(0x3c127).b3 == 0)) && ((BITS8(0x3c126).b1 == 0))) || ((BITS8(0x3c101).b7 != 0))) {
            BITS8(0x3c021).b0 = 1;
          }
        }
        else if ((BITS8(0x3c12c).b6 != 0)) {
          BITS8(0x3c021).b0 = 1;
        }
      }
      else if ((BITS8(0x3c143).b5 == 0)) {
        if ((BITS8(0x3c101).b7 != 0)) {
          BITS8(0x3c021).b0 = 1;
        }
      }
      else if ((BITS8(0x3c12d).b0 != 0)) {
        BITS8(0x3c021).b0 = 1;
      }
    }
    else if ((BITS8(0x3c12d).b0 != 0)) {
      BITS8(0x3c021).b0 = 1;
    }
  }
  return;
}

/* @k10d clear_and_reset_flag_bytes @ 0x000e5eea
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Clears specific bits in several global flag bytes, zeroes a small block of globals, and
 *   sets two bytes to 0x80.
 * summary:
 *   The function performs bitwise AND/OR operations on multiple DAT_000000xx and
 *   DAT_0003c0xx globals to clear or set individual bits, then zeroes four consecutive
 *   bytes at 0x0003c043-0x0003c04f. It calls call_d5678_with_0x14 and
 *   busy_wait_on_mode_flag twice with arguments 100 and 300, whose roles are unknown.
 *   Finally it sets DAT_000000b7 and DAT_000000bb to 0x80 and clears DAT_000000b4 and
 *   DAT_000000b8. The specific meaning of these globals is not determinable from the
 *   pseudocode alone.
 * @end */
void clear_and_reset_flag_bytes(void)

{
  byte bVar1;
  
  BITS8(0xb7).b7 = 0;
  BITS8(0xbb).b7 = 0;
  BITS8(0xb5).b3 = 0;
  BITS8(0xb9).b3 = 0;
  BITS8(0x3c021).b5 = 0;
  IO8(0x3c043) = 0;
  IO8(0x3c044) = 0;
  IO8(0x3c04e) = 0;
  IO8(0x3c04f) = 0;
  BITS8(0x403).b3 = 0;
  BITS8(0x403).b2 = 0;
  BITS8(0x403).b6 = 0;
  BITS8(0x403).b5 = 0;
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 | 0x6c;
  cc_call_d5678_with_0x14();
  cc_busy_wait_on_mode_flag(100);
  cc_busy_wait_on_mode_flag(300);
  IO16(0xb4) = 0x800;
  IO8(0xb7) = 0x80;
  IO16(0xb8) = 0x800;
  IO8(0xbb) = 0x80;
  return;
}

/* @k10d clear_flag_bits_in_globals_000e5f86 @ 0x000e5f86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in several global byte variables and zeroes a small block of
 *   related globals.
 * summary:
 *   The function performs bitwise AND/OR operations on DAT_00000503, DAT_00000003,
 *   DAT_00000403, DAT_000000b5, DAT_000000b9, and DAT_0003c021 to modify specific flag
 *   bits. It then sets DAT_0003c043, DAT_0003c044, DAT_0003c04e, DAT_0003c04f,
 *   DAT_000000b4, DAT_000000b7, DAT_000000b8, and DAT_000000bb to zero. No callees are
 *   invoked, and the role of these specific global variables is not determinable from the
 *   provided context.
 * @end */
void pa_set_3_b3(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 & 0x93;
  BITS8(0x3).b3 = 0;
  BITS8(0x403).b3 = 1;
  BITS8(0x3).b2 = 0;
  BITS8(0x403).b2 = 1;
  BITS8(0x3).b6 = 0;
  BITS8(0x403).b6 = 1;
  BITS8(0x3).b5 = 0;
  BITS8(0x403).b5 = 1;
  BITS8(0xb7).b7 = 0;
  BITS8(0xbb).b7 = 0;
  BITS8(0xb5).b3 = 0;
  bVar1 = IO8(0xb9);
  IO8(0xb9) = bVar1 & 0xf7;
  BITS8(0x3c021).b5 = 0;
  IO8(0x3c043) = 0;
  IO8(0x3c044) = 0;
  IO8(0x3c04e) = 0;
  IO8(0x3c04f) = 0;
  IO16(0xb4) = 0x800;
  IO8(0xb7) = 0;
  IO16(0xb8) = 0x800;
  IO8(0xbb) = 0;
  return;
}
