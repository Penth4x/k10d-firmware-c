/* power_asic_ops_5.c - Companion Power/ASIC Operations Part 5 (0xe6ca2..0xe7c0a)
 * Consolidated from 28 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'power'/'battery'/'charge'/'voltage'/'asic' only in module prefix (pa_), functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d check_and_clear_state_flags_000e6ca2 @ 0x000e6ca2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks two global flag bits and conditionally calls three helper functions before
 *   returning a status.
 * summary:
 *   The function tests bit 1 of DAT_0003c32c and bit 2 of DAT_0003c391. If both are clear,
 *   it calls write_masked_field_and_call_two_routines(6,0xf), call_d5678_with_0x14, and
 *   write_nibble_to_ram_region(0), then calls
 *   write_masked_field_and_call_two_routines(6,0). It returns 1 if the initial flags were
 *   set or if bit 3 of DAT_0003c000 is clear after the helper calls, otherwise 0. The
 *   specific roles of the DAT globals and callees are unknown.
 * @end */
uint32_t pa_check_and_clear_state_flags(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((BITS8(0x3c32c).b1 == 0)) {
    if ((BITS8(0x3c391).b2 == 0)) {
      write_masked_field_and_call_two_routines(6,0xf);
      cc_call_d5678_with_0x14();
      write_nibble_to_ram_region(0);
      write_masked_field_and_call_two_routines(6,0);
      if ((BITS8(0x3c000).b3 == 0)) {
        uVar1 = 1;
      }
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_three_flag_conditions @ 0x000e6cf0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns 1 if any of three specific bits in three DAT globals are set, otherwise 0.
 * summary:
 *   The function checks bit 1 of DAT_0003c32c, bit 2 of DAT_0003c391, and bit 3 of
 *   DAT_0003c000. It returns 1 if bit 1 of DAT_0003c32c is set, or if both bit 2 of
 *   DAT_0003c391 and bit 3 of DAT_0003c000 are clear. It returns 0 only if bit 1 of
 *   DAT_0003c32c is clear AND (bit 2 of DAT_0003c391 is set OR bit 3 of DAT_0003c000 is
 *   set). No callees are invoked.
 * @end */
uint32_t check_three_flag_conditions(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((BITS8(0x3c32c).b1 == 0)) {
    if (((BITS8(0x3c391).b2 == 0)) && ((BITS8(0x3c000).b3 == 0))) {
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d evaluate_state_transition @ 0x000e6d12
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates multiple status flags to determine a state transition code and updates
 *   related control bits.
 * summary:
 *   The function reads various DAT_0003xxxx globals and calls
 *   update_status_flags_and_dispatch_000e70d2 to check conditions. Based on the results, it
 *   sets a return code (1-5) and modifies bits in DAT_0003c022, DAT_0003c02b, and other
 *   state variables. It may invoke a sequence of functions (set_two_globals_to_constants,
 *   pa_write_3c01e, etc.) and enter a loop if specific conditions are met.
 * @end */
byte __attribute__((noipa)) evaluate_state_transition(void)

{
  byte bVar1;
  int iVar2;
  byte bVar3;
  bool bVar4;
  
  bVar3 = 0;
  bVar4 = false;
  IO16(0x3c262) = IO16(0xd8);
  iVar2 = pa_set_3c07f_b4();
  if ((iVar2 == 1) || ((BITS8(0x3c05d).b5 != 0))) {
    BITS8(0x3c022).b6 = 0;
    IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
    bVar4 = true;
    bVar3 = 1;
  }
  else {
    bVar1 = IO8(0x1);
    if (((((((bVar1 & 2) == 0) || ((BITS8(0x3c022).b6 != 0))) || ((IO8(0x3c330) & 2) != 0)) ||
         (((IO8(0x3c330) & 4) != 0 || ((BITS8(0x3c038).b5 != 0))))) &&
        (bVar1 = IO8(0x1), (bVar1 & 4) == 0)) && ((BITS8(0x3c021).b1 == 0))) {
      if ((((BITS8(0x3c58b).b1 == 0)) && ((BITS8(0x3c036).b0 == 0))) &&
         (((BITS8(0x3c58b).b6 == 0) &&
          ((((BITS8(0x3c58b).b7 == 0) && ((BITS8(0x3c395).b6 == 0))) &&
           ((BITS8(0x3c038).b5 == 0))))))) {
        BITS8(0x3c022).b6 = 0;
        IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
        bVar4 = true;
        bVar3 = 3;
      }
      else if ((((BITS8(0x3ce06).b7 == 0)) && ((BITS8(0x3c021).b0 != 0))) &&
              (((BITS8(0x3c127).b0 == 0) && ((BITS8(0x3c038).b5 == 0))))) {
        bVar4 = (BITS8(0x3ce06).b4 != 0);
        if (bVar4) {
          BITS8(0x3c022).b6 = 0;
          IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
        }
        bVar3 = 4;
      }
      else if ((((BITS8(0x3f3e1).b7 == 0)) && ((BITS8(0x3c066).b1 == 0))) &&
              ((bVar1 = IO8(0x5), (bVar1 & 4) != 0 ||
               ((iVar2 = pa_check_flag_bits_3c395(), iVar2 != 0 || ((BITS8(0x3c321).b1 != 0))))))) {
        if ((BITS8(0x3c022).b6 == 0)) {
          if (((IO8(0x3c330) & 2) != 0) || ((IO8(0x3c330) & 4) != 0)) {
            if ((IO8(0x3c02b) & 0x40) == 0) {
              IO8(0x3c02b) = IO8(0x3c02b) | 0x40;
              IO16(0x3c05e) = 0;
            }
            else {
              IO16(0x3c05e) = IO16(0x3c05e) + 1;
            }
          }
        }
        else if ((IO8(0x3c02b) & 0x40) == 0) {
          if ((BITS8(0x3c022).b6 == 0)) {
            IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
          }
          else {
            IO8(0x3c02b) = IO8(0x3c02b) | 0x40;
          }
          IO16(0x3c05e) = 0;
        }
        else {
          IO16(0x3c05e) = IO16(0x3c05e) + 1;
        }
        if (999 < IO16(0x3c05e)) {
          IO16(0x3c05e) = 0;
          BITS8(0x3c022).b6 = 0;
          IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
          if ((IO8(0x3c330) & 0x10) == 0) {
            IO8(0x3c330) = IO8(0x3c330) & 0xf9;
          }
          BITS8(0x3c038).b2 = 0;
          bVar4 = true;
          bVar3 = 5;
        }
      }
      else {
        iVar2 = pa_check_and_clear_state_flags();
        if (iVar2 != 1) {
          sm_set_two_globals_to_constants();
          pa_write_3c01e();
          pa_set_3_b3();
          __EI();
          BITS8(0x3c038).b7 = 0;
          if ((BITS8(0x3c003).b4 != 0)) {
            BITS8(0x3c00b).b3 = 0;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          }
          bVar3 = IO8(0x1);
          if ((bVar3 & 1) == 0) {
            BITS8(0x3c030).b0 = 0;
          }
          else {
            BITS8(0x3c030).b0 = 1;
          }
          bVar3 = IO8(0x1);
          if ((bVar3 & 3) >> 1 == 0) {
            BITS8(0x3c030).b1 = 0;
          }
          else {
            BITS8(0x3c030).b1 = 1;
          }
          IO8(0x3c06e) = IO8(0x3c06e) & 0xf8;
          sm_update_status_flag_bits();
          BITS8(0xf6).b7 = 0;
          bVar3 = process_frame_timing_state();
          IO8(0x3c06e) = IO8(0x3c06e) & 0xf8 | bVar3 & 7;
          bVar3 = IO8(0xf6);
          IO8(0xf6) = bVar3 | 0x80;
          iVar2 = check_unknown_flag_condition();
          if (iVar2 == 0) {
            BITS8(0x3c07f).b3 = 0;
            IO8(0x3c02b) = IO8(0x3c02b) | 8;
          }
          else {
            BITS8(0x3c07f).b3 = 1;
            IO8(0x3c02b) = IO8(0x3c02b) & 0xf7;
          }
          update_status_flags_from_dat();
          if (((((IO8(0x3c06e) & 7) == 0) && ((BITS8(0x3c036).b0 == 0))) &&
              ((BITS8(0x3c395).b4 != 0))) && ((BITS8(0x3c58b).b0 != 0))) {
            afs_check_flag_and_call_helper();
            IO8(0x3c198) = IO8(0x3c198) & 0xf8;
          }
          if ((BITS8(0x3c003).b4 == 0)) {
            BITS8(0x3c00b).b3 = 1;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          }
          cc_dispatch_camera_state_machine();
          BITS8(0x3c07e).b6 = 1;
          if ((BITS8(0x3c038).b5 != 0)) {
            BITS8(0x3c05d).b5 = 1;
          }
          BITS8(0x3c038).b7 = 1;
          clear_and_set_state_flags();
          if ((BITS8(0x3c02f).b0 == 0)) {
            pa_set_3c07f_b4();
            do {
              pa_write_3c01e();
              __EI();
              pa_set_3c020_b6();
LAB_000e3c4e:
              do {
                pa_set_3c020_b7();
                pa_write_3c01e();
                __EI();
                wait_for_state_flag_clear();
                iVar2 = pa_set_3c020_b5();
              } while (iVar2 != 1);
            } while( true );
          }
          BITS8(0x3c07e).b6 = 0;
          BITS8(0x3f55e).b3 = 0;
          goto LAB_000e3c4e;
        }
        bVar4 = true;
        bVar3 = 5;
      }
    }
    else {
      BITS8(0x3c022).b6 = 0;
      IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
      bVar4 = true;
      bVar3 = 2;
    }
  }
  BITS8(0x3c067).b2 = 0;
  if ((bVar4) && (((IO8(0x3c330) & 2) != 0 || ((IO8(0x3c330) & 4) != 0)))) {
    IO8(0x3c06e) = IO8(0x3c06e) & 0xf8 | bVar3;
    BITS8(0x3c067).b2 = 1;
  }
  return bVar3;
}

/* @k10d check_unknown_flag_condition @ 0x000e7056
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 1 if a specific combination of bits in DAT_0003c440, DAT_0003c447,
 *   DAT_0003c4d0, and DAT_0003c4d1 is set, otherwise 0.
 * summary:
 *   The function evaluates a boolean expression involving four global variables. It checks
 *   if DAT_0003c447 is 1, and if either DAT_0003c440 is 8 or 0x11, or bit 3 of DAT_0003c4d1
 *   is set, or bit 6 of DAT_0003c4d0 is set. It also checks that bit 1 of DAT_00000001 is
 *   clear. If all conditions are met, it returns 1; otherwise, it returns 0. No memory
 *   writes or function calls are performed.
 * @end */
uint32_t check_unknown_flag_condition(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if (((IO8(0x3c447) == '\x01') &&
      ((((IO8(0x3c440) == '\b' || (IO8(0x3c440) == '\x11')) || ((BITS8(0x3c4d1).b3 != 0))) ||
       ((BITS8(0x3c4d0).b6 != 0))))) && (bVar1 = IO8(0x1), (bVar1 & 2) == 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d update_status_flags_from_dat @ 0x000e7090
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates two byte flags based on bit 3 of DAT_0003c4d3 and a call to
 *   ae_decrement_byte_counter.
 * summary:
 *   The function clears or sets bit 0 of DAT_0003c07f depending on whether bit 3 of
 *   DAT_0003c4d3 is set. It always clears bit 5 of DAT_0003c02b. If bit 3 of DAT_0003c4d3
 *   is set, ae_decrement_byte_counter is called; if it returns 0 or DAT_0003c45d is null,
 *   ae_empty_stub_function is called and bit 5 of DAT_0003c02b is set. The roles of the DAT
 *   globals and callees are not known from the provided context.
 * @end */
void update_status_flags_from_dat(void)

{
  int iVar1;
  
  if ((BITS8(0x3c4d3).b3 == 0)) {
    BITS8(0x3c07f).b0 = 0;
  }
  else {
    BITS8(0x3c07f).b0 = 1;
  }
  BITS8(0x3c02b).b5 = 0;
  if (((BITS8(0x3c4d3).b3 != 0)) && ((iVar1 = ae_decrement_byte_counter(), iVar1 == 0 || (IO8(0x3c45d) == '\0'))))
  {
    ae_empty_stub_function();
    IO8(0x3c02b) = IO8(0x3c02b) | 0x20;
  }
  return;
}

/* @k10d update_status_flags_and_dispatch_000e70d2 @ 0x000e70d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates bit flags in DAT_0003c07f and DAT_0003c022 based on state variables and
 *   conditionally calls FUN_000cdfe8.
 * summary:
 *   The function manipulates specific bits in global variables DAT_0003c07f, DAT_0003c07e,
 *   DAT_0003f55e, and DAT_0003c022. It checks conditions involving DAT_0003c447,
 *   DAT_0003c44a, DAT_0003c4d0, and a comparison between DAT_0003c041 and DAT_0003c455. If
 *   specific conditions are met, it calls FUN_000cdfe8 and clears bit 4 of DAT_0003c022.
 *   The function returns 0 or 1 depending on the state.
 * @end */
uint32_t pa_set_3c07f_b4(void)

{
  byte bVar1;
  
  BITS8(0x3c07f).b4 = 0;
  bVar1 = IO8(0x1);
  if ((bVar1 & 2) == 0) {
    if (((IO8(0x3c447) == '\x01') || ((IO8(0x3c44a) == '\x01' && (IO8(0x3c041) < IO8(0x3c455))))) ||
       (((BITS8(0x3c4d0).b5 != 0) && (IO8(0x3c041) < IO8(0x3c455))))) {
      BITS8(0x3c07f).b4 = 1;
    }
    else {
      BITS8(0x3c07e).b6 = 0;
      BITS8(0x3f55e).b3 = 0;
    }
  }
  else {
    BITS8(0x3c07e).b6 = 0;
  }
  if ((BITS8(0x3c022).b4 == 0)) {
    BITS8(0x3c022).b1 = 0;
    return 0;
  }
  bVar1 = IO8(0x1);
  if ((bVar1 & 2) != 0) {
    if (IO8(0x3c455) <= IO8(0x3c041)) {
      IO8(0x3c041) = 0;
    }
    sm_evaluate_flags_and_dispatch_status();
    IO8(0x3c022) = IO8(0x3c022) & 0xef;
    return 0;
  }
  if (IO8(0x3c447) != '\x01') {
    if ((IO8(0x3c44a) == '\x01') && (IO8(0x3c041) < IO8(0x3c455))) goto LAB_000e7186;
    if (((BITS8(0x3c4d0).b5 == 0)) || (IO8(0x3c455) <= IO8(0x3c041))) {
      return 1;
    }
  }
  if (IO8(0x3c455) <= IO8(0x3c041)) {
    IO8(0x3c041) = 0;
  }
LAB_000e7186:
  sm_evaluate_flags_and_dispatch_status();
  IO8(0x3c022) = IO8(0x3c022) & 0xef;
  return 0;
}

/* @k10d process_frame_timing_state @ 0x000e719a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates timing counters and state flags based on a 32000-unit cycle and calls various
 *   subsystem handlers.
 * summary:
 *   The function manipulates several global state flags (DAT_0003c07f, DAT_0003c067,
 *   DAT_0003c1ec) and a counter (_DAT_0003c262) relative to a global value (_DAT_000000d8)
 *   with a 32000 wrap-around. It conditionally executes a loop of 97 iterations calling
 *   update_state_flags_and_status_byte and busy_wait_on_mode_flag, and branches to
 *   different handler functions (clear_bit1_of_dat_0003ce01, FUN_000d5ff0,
 *   me_run_state_machine_sequence) based on bit flags in DAT_0003c02f, DAT_0003c003, and
 *   DAT_0003ce01. It returns a status code (0, 1, or 2) determined by the results of
 *   update_state_flags_and_dispatch and run_gated_state_loop.
 * @end */
int process_frame_timing_state(void)

{
  ushort uVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  
  iVar4 = 0;
  pa_write_6_3();
  clear_state_flags_and_notify();
  IO8(0x3c07f) = IO8(0x3c07f) & 0xbf;
  if (((BITS8(0x3c036).b0 == 0)) && (iVar2 = afs_set_flag_and_call_helper(), iVar2 != 0)) {
    uVar3 = 0;
    do {
      uVar1 = IO16(0xd8);
      iVar2 = (uint)uVar1 - (uint)IO16(0x3c262);
      if (iVar2 < 0) {
        iVar2 = iVar2 + 32000;
      }
      afs_update_state_flags_and_status_byte(iVar2 << 2);
      IO16(0x3c262) = IO16(0xd8);
      cc_busy_wait_on_mode_flag(0x3ac);
      IO8(0x3c07f) = IO8(0x3c07f) | 0x40;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x61);
  }
  if ((BITS8(0x3ce01).b0 != 0)) {
    sm_clear_bit1_of_dat_0003ce01();
  }
  af_safox_set_3cf09_b3();
  if ((BITS8(0x3c02f).b0 == 0)) {
    BITS8(0x3c067).b6 = 1;
    if ((BITS8(0x3c003).b4 == 0)) {
      BITS8(0x3c1ec).b3 = 0;
    }
    else {
      BITS8(0x3c1ec).b3 = 1;
      uVar3 = IO16(0xd8);
      iVar2 = (uint)uVar3 - (uint)IO16(0x3c262);
      if (iVar2 < 0) {
        iVar2 = iVar2 + 32000;
      }
      if ((IO8(0x3c07f) & 0x40) == 0) {
        IO16(0x3c262) = (short)iVar2 * 4 + 0xa0;
      }
      else {
        IO16(0x3c262) = (ushort)(iVar2 << 2);
      }
    }
    iVar2 = update_state_flags_and_dispatch();
    if (iVar2 == 1) {
      iVar4 = 2;
    }
    if ((BITS8(0x3ce01).b1 != 0)) {
      sm_clear_bit1_of_dat_0003ce01();
    }
    BITS8(0x3c067).b6 = 0;
  }
  else {
    iVar4 = 2;
  }
  if (((BITS8(0x3c02f).b0 != 0)) || ((BITS8(0x3c391).b1 != 0))) {
    cc_toggle_bit_and_dispatch_c();
  }
  if (iVar4 == 0) {
    iVar4 = run_gated_state_loop();
    if (iVar4 == 0) {
      lens_check_set_flag_bits_pair();
      check_two_flags_and_return_shifted_value();
      if ((BITS8(0x3c1ec).b3 == 0)) {
        uVar3 = IO16(0xd8);
        iVar4 = (uint)uVar3 - (uint)IO16(0x3c262);
        if (iVar4 < 0) {
          iVar4 = iVar4 + 32000;
        }
        IO16(0x3c262) = (short)iVar4 * 4 + 100;
      }
      BITS8(0x3c02b).b4 = 1;
      iVar4 = me_run_state_machine_sequence();
      IO8(0x3c02b) = IO8(0x3c02b) & 0xef;
      lens_clear_flag_and_call_handler();
    }
    else {
      iVar4 = 2;
    }
  }
  BITS8(0x3c1ec).b3 = 0;
  sm_accumulate_offsets_and_update_state();
  return iVar4;
}

/* @k10d clear_and_set_state_flags @ 0x000e7300
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Resets specific bits in multiple DAT globals and sets other bits to update internal
 *   state.
 * summary:
 *   The function performs a series of bitwise operations on several DAT_0003cxxx globals.
 *   It clears bits 0 and 1 of DAT_0003c024 and DAT_0003c028, conditionally modifies
 *   DAT_0003c022 and DAT_0003c02b based on bit 6 of DAT_0003c022, clears bits 1 and 2 of
 *   DAT_0003c330 if bit 4 is clear, sets bits 2 and 3 of DAT_0003c066, clears bit 3 of
 *   DAT_0003c038, sets bit 7 of DAT_0003c4d1, and sets bits 4 and 5 of DAT_0003c022. No
 *   callees are invoked.
 * @end */
void clear_and_set_state_flags(void)

{
  IO8(0x3c028) = 0;
  IO16(0x3c024) = 0;
  if ((BITS8(0x3c022).b6 == 0)) {
    BITS8(0x3c022).b7 = 0;
  }
  else {
    BITS8(0x3c02b).b6 = 0;
    IO8(0x3c022) = IO8(0x3c022) & 0xbf | 0x80;
  }
  if ((BITS8(0x3c330).b4 == 0)) {
    if ((BITS8(0x3c330).b1 != 0)) {
      BITS8(0x3c330).b1 = 0;
    }
    if ((BITS8(0x3c330).b2 != 0)) {
      BITS8(0x3c330).b2 = 0;
    }
  }
  IO8(0x3c066) = IO8(0x3c066) | 0xc;
  IO8(0x3c038) = IO8(0x3c038) & 0xdb;
  BITS8(0x3c4d1).b7 = 1;
  IO8(0x3c022) = IO8(0x3c022) | 0x30;
  return;
}

/* @k10d increment_state_counters @ 0x000e7356
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Increments four global counters and conditionally clears two status bits based on
 *   counter ae_values.
 * summary:
 *   The function unconditionally increments four global variables (DAT_0003c199,
 *   DAT_0003c028, _DAT_0003c026, _DAT_0003c024). It also checks if DAT_0003c022 has bit 0
 *   set; if so, it clears bit 5 of DAT_0003c022 and bit 0 of DAT_0003c1eb when DAT_0003c028
 *   equals 0x17, and clears bit 7 of DAT_0003c022 and bit 0 of DAT_0003c1eb when
 *   DAT_0003c028 equals 0x0f. No callees are present.
 * @end */
void increment_state_counters(void)

{
  if ((BITS8(0x3c022).b0 != 0)) {
    if (((BITS8(0x3c022).b5 != 0)) && (IO8(0x3c028) == '\x17')) {
      BITS8(0x3c022).b5 = 0;
      IO8(0x3c1eb) = IO8(0x3c1eb) & 0xfe;
    }
    if (((BITS8(0x3c022).b7 != 0)) && (IO8(0x3c028) == '\x0f')) {
      BITS8(0x3c022).b7 = 0;
      IO8(0x3c1eb) = IO8(0x3c1eb) & 0xfe;
    }
  }
  IO8(0x3c199) = IO8(0x3c199) + '\x01';
  IO8(0x3c028) = IO8(0x3c028) + '\x01';
  IO16(0x3c026) = IO16(0x3c026) + 1;
  IO16(0x3c024) = IO16(0x3c024) + 1;
  return;
}

/* @k10d update_state_word_from_flags @ 0x000e73cc
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a 16-bit value for _DAT_0003c058 based on flag bits in several control words.
 * summary:
 *   Calls map_mode_byte_to_value, then evaluates bits in DAT_0003c022, DAT_0003c023,
 *   DAT_0003c4d0, and DAT_0003c394 to determine a value for _DAT_0003c058. The value is
 *   derived from DAT_0003c05a, either directly, shifted left by 1, or set to 0x10 depending
 *   on the flag states. Finally, it sets bit 0 of DAT_0003c022.
 * @end */
void update_state_word_from_flags(void)

{
  map_mode_byte_to_value();
  if ((IO8(0x3c022) & 0x20) == 0) {
    if ((IO8(0x3c023) & 2) == 0) {
      IO16(0x3c058) = (ushort)IO8(0x3c05a);
      IO8(0x3c022) = IO8(0x3c022) | 2;
    }
    else {
      IO16(0x3c058) = (ushort)IO8(0x3c05a);
      IO8(0x3c023) = IO8(0x3c023) & 0xfd;
    }
  }
  else if (((BITS8(0x3c4d0).b5 == 0)) || (IO8(0x3c041) == '\0')) {
    if ((IO8(0x3c394) & 0xf) >> 2 == 2) {
      IO16(0x3c058) = (ushort)IO8(0x3c05a);
    }
    else {
      IO16(0x3c058) = 0x10;
    }
  }
  else {
    IO16(0x3c058) = (ushort)IO8(0x3c05a) << 1;
  }
  IO8(0x3c022) = IO8(0x3c022) | 1;
  return;
}

/* @k10d clear_multiple_status_flags @ 0x000e7434
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in several global byte variables and sets bits in two others.
 * summary:
 *   The function performs a series of bitwise AND and OR operations on global variables at
 *   addresses 0x0003c020 through 0x0003f55e. It clears specific bits (e.g., bit 6 in
 *   0x0003c020, bit 0 in 0x0003c1eb) and sets bits (e.g., bits 2 and 3 in 0x0003c066). No
 *   callees are invoked, and the specific meaning of these flags is not determinable from
 *   the pseudocode alone.
 * @end */
void clear_multiple_status_flags(void)

{
  BITS8(0x3c020).b6 = 0;
  IO16(0x3c022) = 0;
  BITS8(0x3c067).b7 = 0;
  BITS8(0x3c02b).b6 = 0;
  BITS8(0x3c1eb).b0 = 0;
  IO8(0x3c066) = IO8(0x3c066) | 0xc;
  IO8(0x3c410) = IO8(0x3c410) | 0xc;
  IO8(0x3c038) = IO8(0x3c038) & 0xdc;
  IO8(0x3c05d) = IO8(0x3c05d) & 0xde;
  BITS8(0x3c07e).b6 = 0;
  BITS8(0x3f55e).b3 = 0;
  return;
}

/* @k10d map_mode_byte_to_value @ 0x000e7484
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Maps a 3-state selector byte to a specific value and stores it with a derived half-
 *   value.
 * summary:
 *   Reads the byte at DAT_0003c3b7 and sets DAT_0003c05a to 0x50, 0x18, or 0xf0 based on
 *   whether the input is 0, 1, or 2, defaulting to 0x50 for other ae_values. It then stores
 *   the upper 7 bits of DAT_0003c05a into DAT_0003c05b. No callees are invoked.
 * @end */
void map_mode_byte_to_value(void)

{
  if (IO8(0x3c3b7) == '\x01') {
    IO8(0x3c05a) = 0x18;
  }
  else if (IO8(0x3c3b7) == '\x02') {
    IO8(0x3c05a) = 0xf0;
  }
  else {
    IO8(0x3c05a) = 0x50;
  }
  IO8(0x3c05b) = (signed char)((int)(uint)IO8(0x3c05a) >> 1);
  return;
}

/* @k10d decrement_and_check_counter @ 0x000e74c2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Decments a 16-bit counter based on flag conditions and returns a status byte.
 * summary:
 *   The function first calls map_mode_byte_to_value. It then checks a series of flags in
 *   DAT_0003c02f, DAT_0003c4d1, and others to determine if a counter (_DAT_0003c058) should
 *   be incremented, clamped, reset, or decremented. If the counter is zero and specific
 *   conditions are met, it may clear a bit in DAT_0003c4d2 and call update_flag_and_notify.
 *   The return value is 1 if the initial flag check passed, otherwise 0.
 * @end */
uint32_t decrement_and_check_counter(void)

{
  undefined4 uVar1;
  
  map_mode_byte_to_value();
  uVar1 = 0;
  if ((BITS8(0x3c02f).b0 == 0)) {
    uVar1 = 1;
    if (((BITS8(0x3c4d1).b3 != 0)) && ((BITS8(0x3c4d1).b6 == 0))) {
      IO16(0x3c058) = (ushort)IO8(0x3c05a) << 1;
    }
    if (((BITS8(0x3c05d).b0 != 0)) && (IO16(0x3c058) < IO8(0x3c05b))) {
      IO16(0x3c058) = (ushort)IO8(0x3c05b);
    }
    if ((BITS8(0x3c331).b5 != 0)) {
      BITS8(0x3c331).b5 = 0;
      IO16(0x3c058) = 0;
    }
    if ((IO8(0x3c392) == '\x01') || (IO8(0x3c392) == '\x04')) {
      IO16(0x3c058) = 0;
    }
    if (IO16(0x3c058) == 0) {
      if ((((((BITS8(0x3c022).b3 == 0)) && ((BITS8(0x3c395).b0 == 0))) && ((BITS8(0x3c393).b4 == 0))
           ) && (((BITS8(0x3c193).b7 == 0) && ((BITS8(0x3c123).b7 == 0))))) &&
         (((BITS8(0x3c123).b5 == 0) && ((BITS8(0x3f55e).b4 == 0))))) {
        uVar1 = 0;
      }
      if ((IO8(0x3c392) == '\x02') && ((BITS8(0x3c066).b0 != 0))) {
        BITS8(0x3c4d2).b7 = 0;
        update_flag_and_notify();
      }
    }
    else {
      IO16(0x3c058) = IO16(0x3c058) - 1;
    }
  }
  return uVar1;
}

/* @k10d initialize_status_flags_000e759a @ 0x000e759a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Resets a block of global status variables and sets specific bits based on conditions in
 *   other globals.
 * summary:
 *   The function writes fixed ae_values to a series of global variables (DAT_000000f5 through
 *   DAT_000000fe and DAT_0003c048-4a). It then conditionally modifies DAT_000000f6 by
 *   setting bits 3 and 5 if corresponding globals (DAT_0003c072-74) are non-zero. Finally,
 *   it sets bit 5 of DAT_0003c066, bit 0 of DAT_000000f7, and sets DAT_000000f5 to 1. No
 *   external functions are called.
 * @end */
void pa_set_f5_b0(void)

{
  byte bVar1;
  
  BITS8(0xf5).b0 = 0;
  IO16(0xf6) = 1;
  BITS8(0xf7).b0 = 0;
  IO8(0xf9) = 0;
  IO8(0xfa) = 0x40;
  IO8(0xfb) = 0;
  IO8(0xfc) = 0;
  IO8(0xfd) = 0;
  IO8(0xfe) = 0;
  IO8(0x3c04a) = 0;
  IO8(0x3c049) = 0;
  IO8(0x3c048) = 0;
  if (IO8(0x3c074) != '\0') {
    bVar1 = IO8(0xf6);
    IO8(0xf6) = bVar1 | 2;
  }
  if (IO8(0x3c073) != '\0') {
    bVar1 = IO8(0xf6);
    IO8(0xf6) = bVar1 | 8;
  }
  if (IO8(0x3c072) != '\0') {
    bVar1 = IO8(0xf6);
    IO8(0xf6) = bVar1 | 0x20;
  }
  BITS8(0x3c066).b5 = 1;
  bVar1 = IO8(0xf7);
  IO8(0xf7) = bVar1 | 1;
  IO8(0xf5) = 1;
  return;
}

/* @k10d process_mode_transition @ 0x000e7714
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Handles state changes based on a mode parameter, updating flags and calling
 *   initialization routines.
 * summary:
 *   The function checks a status flag in DAT_0003c00e. If bit 6 is clear, it performs a
 *   full initialization sequence involving multiple flag updates and calls to
 *   write_byte_to_ram_and_call_two_routines and write_masked_field_and_call_two_routines.
 *   If bit 6 is set, it compares the lower nibble of DAT_0003c00e with param_1 and updates
 *   state if they differ. It returns 0, 1, or 2 indicating the action taken.
 * @end */
uint32_t process_mode_transition(uint param_1)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((IO16(0x3c00e) & 0x40) == 0) {
    BITS8(0x6).b6 = 1;
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x30;
    write_byte_to_ram_and_call_two_routines(9,0);
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x80;
    bVar1 = IO8(0x40c);
    IO8(0x40c) = bVar1 & 0xe1;
    IO8(0x42c) = 0x1e;
    bVar1 = IO8(0x484);
    if ((bVar1 & 3) == 2) {
      IO8(0xac) = 0xb;
    }
    else {
      IO8(0xac) = 8;
    }
    BITS8(0x405).b7 = 0;
    BITS8(0x402).b4 = 0;
    write_masked_field_and_call_two_routines(0xc,IO8(0x3c00d) | 4);
    bVar1 = IO8(0xa);
    if ((bVar1 & 8) == 0) {
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 | 8;
    }
    write_byte_to_ram_and_call_two_routines(0xd,0x289);
    write_masked_field_and_call_two_routines(0x1d,0x2c0);
    BITS8(0xb).b3 = 1;
    IO8(0xac) = 0xb;
    if ((BITS8(0x3c021).b7 != 0)) {
      bVar1 = IO8(0xd);
      IO8(0xd) = bVar1 | 1;
    }
    cc_busy_wait_on_mode_flag(0x14);
    pa_write_484_1();
    write_masked_field_and_call_two_routines(0xd,param_1);
    cc_call_subroutine_with_arg_5();
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0x8f;
    set_flags_and_call_helpers();
    initialize_subsystem_once();
    uVar2 = 2;
  }
  else if ((IO16(0x3c00e) & 0xf) != param_1) {
    write_masked_field_and_call_two_routines(0xd,(uint)(IO16(0x3c00e) & 0x10) | param_1 & 0xffff);
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d call_subroutine_with_arg_9 @ 0x000e7832
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes process_mode_transition with the constant argument 9 and returns.
 * summary:
 *   This is a one-line wrapper that passes the integer 9 to process_mode_transition. No
 *   other operations, memory accesses, or side effects are visible in the pseudocode. The
 *   role of process_mode_transition is unknown, so the specific behavior of this call
 *   cannot be determined.
 * @end */
uint32_t call_subroutine_with_arg_9(void)

{
  undefined4 uVar1;
  
  uVar1 = process_mode_transition(9);
  return uVar1;
}

/* @k10d call_e7714_with_arg_e @ 0x000e783c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls process_mode_transition with the constant argument 0xe and returns.
 * summary:
 *   A one-line wrapper that invokes process_mode_transition with the immediate value 0xe.
 *   No other side effects, globals, or branches are visible in the pseudocode. The role of
 *   process_mode_transition is unknown, so the semantic meaning of the 0xe argument cannot
 *   be determined.
 * @end */
void call_e7714_with_arg_e(void)

{
  process_mode_transition(0xe);
  return;
}

/* @k10d dispatch_on_flag_bits_000e7846 @ 0x000e7846
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Returns a value from FUN_000e786a if bit 6 of DAT_0003c00f is set, otherwise
 *   conditionally calls infinite_loop_000e7a46 and returns 0.
 * summary:
 *   Checks bit 6 (0x40) of DAT_0003c00f. If clear, it checks if DAT_00000484 & 3 equals 2;
 *   if so, it calls infinite_loop_000e7a46. In the clear-bit path, it returns 0. If bit 6
 *   is set, it calls and returns the result of FUN_000e786a. The specific roles of the data
 *   globals and callees are unknown.
 * @end */
uint32_t pa_read_484(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  if ((BITS8(0x3c00f).b6 == 0)) {
    bVar1 = IO8(0x484);
    if ((bVar1 & 3) == 2) {
      pa_write_484_2();
    }
    uVar2 = 0;
  }
  else {
    uVar2 = pa_set_b_b3();
  }
  return uVar2;
}

/* @k10d FUN_000e786a @ 0x000e786a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noipa)) pa_set_b_b3(void)

{
  byte bVar1;
  
  handle_flag_0x40_event();
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xf7;
  IO8(0x422) = 0;
  IO16(0x72) = 0x90b2;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f;
  write_byte_to_ram_and_call_two_routines(0xc,0);
  pa_write_484_2();
  write_masked_field_and_call_two_routines(0x1d,0x280);
  write_masked_field_and_call_two_routines(0x1d,0);
  write_masked_field_and_call_two_routines(0xd,0);
  BITS8(0xb).b3 = 0;
  BITS8(0x4).b7 = 0;
  IO8(0xac) = 0;
  cc_call_subroutine_with_ten();
  cc_call_subroutine_with_ten();
  cc_call_subroutine_with_ten();
  cc_call_subroutine_with_ten();
  cc_call_subroutine_with_ten();
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xdf;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xbf;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xef;
  BITS8(0x402).b4 = 1;
  BITS8(0x5).b7 = 0;
  BITS8(0x405).b7 = 1;
  BITS8(0xa).b7 = 0;
  IO8(0x42c) = 0;
  bVar1 = IO8(0x40c);
  IO8(0x40c) = bVar1 & 0xe1;
  write_byte_to_ram_and_call_two_routines(9,0x7f);
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0x7f;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0xbf;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0xcf;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xfe;
  return 3;
}

/* @k10d check_flag_and_call_helper_000e7944 @ 0x000e7944
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 0 if bit 6 of DAT_0003c00f is clear, otherwise returns the result of
 *   call_subroutine_with_arg_9.
 * summary:
 *   The function tests bit 6 (0x40) of the global DAT_0003c00f. If the bit is not set, it
 *   returns 0. If the bit is set, it calls call_subroutine_with_arg_9 and returns its
 *   result. The role of DAT_0003c00f and call_subroutine_with_arg_9 is not determinable
 *   from the provided context.
 * @end */
uint32_t pa_check_bit6_and_call_helper(void)

{
  undefined4 uVar1;
  
  if ((BITS8(0x3c00f).b6 == 0)) {
    uVar1 = 0;
  }
  else {
    uVar1 = call_subroutine_with_arg_9();
  }
  return uVar1;
}

/* @k10d check_state_and_dispatch @ 0x000e7958
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a state flag and conditionally sets a bit before calling two helper functions.
 * summary:
 *   The function first checks if the lower two bits of DAT_00000484 are not equal to 2. If
 *   this condition is met, it checks bit 7 of DAT_0003c021 and sets bit 0 of DAT_0000000d
 *   if that bit is set. It then unconditionally calls busy_wait_on_mode_flag with argument
 *   0x14 and infinite_loop_000e79ec. The specific roles of the data globals and callees are
 *   not determinable from the provided context.
 * @end */
void check_state_and_dispatch(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) != 2) {
    if ((BITS8(0x3c021).b7 != 0)) {
      bVar1 = IO8(0xd);
      IO8(0xd) = bVar1 | 1;
    }
    cc_busy_wait_on_mode_flag(0x14);
    pa_write_484_1();
  }
  return;
}

/* @k10d infinite_loop_000e79ec @ 0x000e79ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Executes an infinite loop with no operations.
 * summary:
 *   The function consists solely of a do-while loop that never terminates. It performs no
 *   memory accesses, calls no other functions, and has no observable side effects. It is
 *   called from five different locations, likely serving as a halt or idle state.
 * @end */
void pa_write_484_1(void)
{
  IO8(0x484) = 0x78;
  IO8(0x484) = 0x7c;
  IO8(0x484) = 0x7e;
  IO8(0x482) = 0x13;
  IO8(0x483) = 0xa5;
  IO8(0x483) = 0x5a;
  while (!(IO8(0x482) & 0x80)) {
  }
  IO8(0x482) = 0x13;
  IO8(0x483) = 0xa5;
  IO8(0x483) = 0x5a;
  while (!(IO8(0x482) & 0x80)) {
  }
  IO8(0x482) = 0x13;
  IO8(0x483) = 0xa5;
  IO8(0x483) = 0x5a;
  while (!(IO8(0x482) & 0x80)) {
  }
}

/* @k10d infinite_loop_000e7a46 @ 0x000e7a46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Executes an infinite loop that never returns.
 * summary:
 *   The function consists solely of a do-while(true) loop with no body operations. It has
 *   no callees and performs no memory or MMIO accesses. It is called from three other
 *   functions, likely serving as a terminal halt or wait state.
 * @end */
void __attribute__((noipa)) pa_write_484_2(void)
{
  IO8(0x484) = 0x78;
  IO8(0x482) = 3;
  IO8(0x483) = 0xa5;
  IO8(0x483) = 0x5a;
  while (!(IO8(0x482) & 0x80)) {
  }
}

/* @k10d clear_flags_and_update_state @ 0x000e7a70
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Clears three state bytes, modifies two control registers, and calls two helper
 *   functions with derived parameters.
 * summary:
 *   The function zeroes DAT_0003c060, DAT_0003c064, and DAT_0003c065. It reads bits 3-5
 *   from DAT_0003c00b, sets bit 3 in that register, and calls
 *   write_byte_to_ram_and_call_two_routines with 10 and the modified value. It then clears
 *   bit 5 in DAT_0000000a, clears bit 7 in DAT_0003c006, calls
 *   write_masked_field_and_call_two_routines with 0x15 and the modified DAT_0003c006, and
 *   sets bit 3 in DAT_0000000a. Finally, it conditionally calls cc_wait_for_mode_flag_and_toggle(5) if bit 0 of
 *   DAT_0003c066 is set.
 * @end */
void __attribute__((noipa)) clear_flags_and_update_state(void)

{
  byte bVar1;
  
  IO8(0x3c060) = 0;
  IO8(0x3c064) = 0;
  IO8(0x3c065) = 0;
  bVar1 = IO8(0x3c00b) & 0x38;
  BITS8(0x3c00b).b3 = 1;
  write_byte_to_ram_and_call_two_routines(10,bVar1 | 8);
  BITS8(0xa).b2 = 0;
  BITS8(0x3c006).b7 = 0;
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006));
  BITS8(0xa).b3 = 1;
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0xfd;
  if ((BITS8(0x3c066).b0 != 0)) {
    cc_wait_for_mode_flag_and_toggle(5);
  }
  return;
}

/* @k10d update_status_flag_bits_000e7ade @ 0x000e7ade
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally clears and sets specific bits in several status byte globals based on
 *   other flag states.
 * summary:
 *   The function checks a combination of bits in DAT_0003c030 and DAT_0003c081. If the
 *   condition is met, it calls several subroutines and modifies bits in DAT_0003c32c,
 *   DAT_0003c060, DAT_0000040d, and DAT_0000000d. It then branches based on bit 4 of
 *   DAT_0003c003 to call different subroutines and modify DAT_0003c05d. Finally, it
 *   unconditionally updates bit 7 of DAT_0003c066 and bit 3 of DAT_0003c067 based on bits
 *   in DAT_0003c003 and DAT_0003c000.
 * @end */
void pa_set_3c32c_b1_2(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c030).b2 == 0)) || (IO8(0x3c081) == '\x01')) {
    clear_flags_and_update_state();
    BITS8(0x3c32c).b1 = 0;
    IO8(0x3c060) = 1;
    BITS8(0x40d).b0 = 1;
    bVar1 = IO8(0xd);
    IO8(0xd) = bVar1 | 1;
    configure_timer_channels();
    if ((BITS8(0x3c003).b4 == 0)) {
      IO8(0x3c060) = 4;
      set_flag_and_notify();
    }
    else {
      pa_set_3c067_b1();
      if ((IO8(0x3c02f) & 1) == 0) {
        set_multiple_status_flags();
        IO8(0x3c05d) = IO8(0x3c05d) | 4;
        pa_set_3c067_b1();
        IO8(0x3c05d) = IO8(0x3c05d) & 0xfb;
        if ((IO8(0x3c02f) & 1) != 0) {
          clear_status_bits_and_dispatch();
        }
      }
    }
  }
  if ((BITS8(0x3c003).b4 == 0)) {
    BITS8(0x3c066).b7 = 0;
  }
  else {
    BITS8(0x3c066).b7 = 1;
  }
  if ((BITS8(0x3c000).b6 == 0)) {
    BITS8(0x3c067).b3 = 0;
  }
  else {
    BITS8(0x3c067).b3 = 1;
  }
  return;
}

/* @k10d set_flag_and_notify @ 0x000e7b70
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bit 3 of a global flag byte and calls two helper functions.
 * summary:
 *   The function ORs the value 8 into the global variable DAT_0003c00b. It then calls
 *   write_byte_to_ram_and_call_two_routines with arguments 10 and the updated value of
 *   DAT_0003c00b. Finally, it calls set_multiple_status_flags. The specific roles of the
 *   callees and the global variable are not determinable from the provided information.
 * @end */
void __attribute__((noipa)) set_flag_and_notify(void)

{
  BITS8(0x3c00b).b3 = 1;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  set_multiple_status_flags();
  return;
}

/* @k10d set_multiple_status_flags @ 0x000e7b8c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets specific bits in several global status variables and calls helper functions with
 *   those ae_values.
 * summary:
 *   The function performs a series of bitwise OR operations on global variables
 *   (DAT_0000000a, DAT_0003c006, DAT_0003c00b, etc.) to set specific flags. It interleaves
 *   these updates with calls to write_masked_field_and_call_two_routines, FUN_000d5642,
 *   write_byte_to_ram_and_call_two_routines, and configure_timer_channels, passing the
 *   modified ae_values or constants as arguments. It also conditionally sets bits in
 *   DAT_00000403 and DAT_00000003 based on the state of DAT_0003c035.
 * @end */
void __attribute__((noipa)) set_multiple_status_flags(void)

{
  byte bVar1;
  
  BITS8(0xa).b3 = 1;
  BITS8(0x3c006).b7 = 1;
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006));
  cc_wait_for_mode_flag_and_toggle(3);
  BITS8(0x3c00b).b6 = 1;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  cc_wait_for_mode_flag_and_toggle(2);
  BITS8(0xa).b2 = 1;
  configure_timer_channels();
  if ((BITS8(0x3c035).b7 == 0)) {
    BITS8(0x403).b0 = 1;
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 1;
  }
  cc_wait_for_mode_flag_and_toggle(10);
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 2;
  BITS8(0x3c066).b0 = 1;
  BITS8(0x3c067).b0 = 1;
  return;
}

/* @k10d FUN_000e7c0a @ 0x000e7c0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint8_t __attribute__((noipa)) pa_set_3c067_b1(void)

{
  int iVar1;
  
  IO8(0x3c06b) = 0;
  IO8(0x3c02f) = 0;
  BITS8(0x3c067).b1 = 0;
  compute_status_code_from_flags();
  if ((BITS8(0x3c003).b4 == 0)) {
    IO8(0x3c060) = 4;
    if ((((BITS8(0x3c00b).b3 == 0)) || ((BITS8(0x3c00b).b1 != 0))) || ((BITS8(0x3c00b).b2 != 0))) {
      IO8(0x3c00b) = IO8(0x3c00b) & 0xf9 | 8;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    }
  }
  else {
    if ((BITS8(0x3c00f).b6 == 0)) {
      call_subroutine_with_arg_9();
    }
    IO8(0x3c064) = reset_state_by_mode(IO8(0x3c061),0);
    IO8(0x3c065) = IO8(0x3c24e);
    if ((BITS8(0x3c066).b0 == 0)) {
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
    iVar1 = check_state_condition();
    if (iVar1 == 1) {
      IO8(0x3c060) = 3;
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
      if ((BITS8(0x3c000).b6 != 0)) {
        IO8(0x3c065) = 1;
      }
      IO8(0x3c06b) = IO8(0x3c065);
    }
    else {
      IO8(0x3c060) = 2;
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
      IO8(0x3c06b) = IO8(0x3c064);
    }
    if ((BITS8(0x3c00b).b3 != 0)) {
      BITS8(0x3c00b).b3 = 0;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    }
  }
  update_status_flags_from_code();
  return IO8(0x3c06b);
}
