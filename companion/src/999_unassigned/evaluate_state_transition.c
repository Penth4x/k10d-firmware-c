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
 *   clear_dat_0003c01e, etc.) and enter a loop if specific conditions are met.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: This function may have set the stack pointer */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte evaluate_state_transition(void)

{
  byte bVar1;
  int iVar2;
  byte bVar3;
  bool bVar4;
  
  bVar3 = 0;
  bVar4 = false;
  IO16(0x3c262) = IO16(0xd8);
  iVar2 = update_status_flags_and_dispatch_000e70d2();
  if ((iVar2 == 1) || ((IO8(0x3c05d) & 0x20) != 0)) {
    IO8(0x3c022) = IO8(0x3c022) & 0xbf;
    IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
    bVar4 = true;
    bVar3 = 1;
  }
  else {
    bVar1 = IO8(0x1);
    if (((((((bVar1 & 2) == 0) || ((IO8(0x3c022) & 0x40) != 0)) || ((IO8(0x3c330) & 2) != 0)) ||
         (((IO8(0x3c330) & 4) != 0 || ((IO8(0x3c038) & 0x20) != 0)))) &&
        (bVar1 = IO8(0x1), (bVar1 & 4) == 0)) && ((IO8(0x3c021) & 2) == 0)) {
      if ((((IO8(0x3c58b) & 2) == 0) && ((IO8(0x3c036) & 1) == 0)) &&
         (((IO8(0x3c58b) & 0x40) == 0 &&
          ((((IO8(0x3c58b) & 0x80) == 0 && ((IO8(0x3c395) & 0x40) == 0)) &&
           ((IO8(0x3c038) & 0x20) == 0)))))) {
        IO8(0x3c022) = IO8(0x3c022) & 0xbf;
        IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
        bVar4 = true;
        bVar3 = 3;
      }
      else if ((((IO8(0x3ce06) & 0x80) == 0) && ((IO8(0x3c021) & 1) != 0)) &&
              (((IO8(0x3c127) & 1) == 0 && ((IO8(0x3c038) & 0x20) == 0)))) {
        bVar4 = (IO8(0x3ce06) & 0x10) != 0;
        if (bVar4) {
          IO8(0x3c022) = IO8(0x3c022) & 0xbf;
          IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
        }
        bVar3 = 4;
      }
      else if ((((IO8(0x3f3e1) & 0x80) == 0) && ((IO8(0x3c066) & 2) == 0)) &&
              ((bVar1 = IO8(0x5), (bVar1 & 4) != 0 ||
               ((iVar2 = check_two_flag_conditions_000e6c7e(), iVar2 != 0 || ((IO8(0x3c321) & 2) != 0)))))) {
        if ((IO8(0x3c022) & 0x40) == 0) {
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
          if ((IO8(0x3c022) & 0x40) == 0) {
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
          IO8(0x3c022) = IO8(0x3c022) & 0xbf;
          IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
          if ((IO8(0x3c330) & 0x10) == 0) {
            IO8(0x3c330) = IO8(0x3c330) & 0xf9;
          }
          IO8(0x3c038) = IO8(0x3c038) & 0xfb;
          bVar4 = true;
          bVar3 = 5;
        }
      }
      else {
        iVar2 = check_and_clear_state_flags_000e6ca2();
        if (iVar2 != 1) {
          set_two_globals_to_constants();
          clear_dat_0003c01e();
          clear_flag_bits_in_globals_000e5f86();
          __EI();
          IO8(0x3c038) = IO8(0x3c038) & 0x7f;
          if ((IO8(0x3c003) & 0x10) != 0) {
            IO8(0x3c00b) = IO8(0x3c00b) & 0xf7;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          }
          bVar3 = IO8(0x1);
          if ((bVar3 & 1) == 0) {
            IO8(0x3c030) = IO8(0x3c030) & 0xfe;
          }
          else {
            IO8(0x3c030) = IO8(0x3c030) | 1;
          }
          bVar3 = IO8(0x1);
          if ((bVar3 & 3) >> 1 == 0) {
            IO8(0x3c030) = IO8(0x3c030) & 0xfd;
          }
          else {
            IO8(0x3c030) = IO8(0x3c030) | 2;
          }
          IO8(0x3c06e) = IO8(0x3c06e) & 0xf8;
          update_status_flag_bits_000cb4c6();
          bVar3 = IO8(0xf6);
          IO8(0xf6) = bVar3 & 0x7f;
          bVar3 = process_frame_timing_state();
          IO8(0x3c06e) = IO8(0x3c06e) & 0xf8 | bVar3 & 7;
          bVar3 = IO8(0xf6);
          IO8(0xf6) = bVar3 | 0x80;
          iVar2 = check_unknown_flag_condition();
          if (iVar2 == 0) {
            IO8(0x3c07f) = IO8(0x3c07f) & 0xf7;
            IO8(0x3c02b) = IO8(0x3c02b) | 8;
          }
          else {
            IO8(0x3c07f) = IO8(0x3c07f) | 8;
            IO8(0x3c02b) = IO8(0x3c02b) & 0xf7;
          }
          update_status_flags_from_dat();
          if (((((IO8(0x3c06e) & 7) == 0) && ((IO8(0x3c036) & 1) == 0)) &&
              ((IO8(0x3c395) & 0x10) != 0)) && ((IO8(0x3c58b) & 1) != 0)) {
            check_flag_and_call_helper_000db7e6();
            IO8(0x3c198) = IO8(0x3c198) & 0xf8;
          }
          if ((IO8(0x3c003) & 0x10) == 0) {
            IO8(0x3c00b) = IO8(0x3c00b) | 8;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          }
          FUN_000f040e();
          IO8(0x3c07e) = IO8(0x3c07e) | 0x40;
          if ((IO8(0x3c038) & 0x20) != 0) {
            IO8(0x3c05d) = IO8(0x3c05d) | 0x20;
          }
          IO8(0x3c038) = IO8(0x3c038) | 0x80;
          clear_and_set_state_flags();
          if ((IO8(0x3c02f) & 1) == 0) {
            update_status_flags_and_dispatch_000e70d2();
            do {
              clear_dat_0003c01e();
              __EI();
              run_camera_state_loop_000e4eaa();
LAB_000e3c4e:
              do {
                FUN_000e52be();
                clear_dat_0003c01e();
                __EI();
                wait_for_state_flag_clear();
                iVar2 = FUN_000e4d52();
              } while (iVar2 != 1);
            } while( true );
          }
          IO8(0x3c07e) = IO8(0x3c07e) & 0xbf;
          IO8(0x3f55e) = IO8(0x3f55e) & 0xf7;
          goto LAB_000e3c4e;
        }
        bVar4 = true;
        bVar3 = 5;
      }
    }
    else {
      IO8(0x3c022) = IO8(0x3c022) & 0xbf;
      IO8(0x3c02b) = IO8(0x3c02b) & 0xbf;
      bVar4 = true;
      bVar3 = 2;
    }
  }
  IO8(0x3c067) = IO8(0x3c067) & 0xfb;
  if ((bVar4) && (((IO8(0x3c330) & 2) != 0 || ((IO8(0x3c330) & 4) != 0)))) {
    IO8(0x3c06e) = IO8(0x3c06e) & 0xf8 | bVar3;
    IO8(0x3c067) = IO8(0x3c067) | 4;
  }
  return bVar3;
}
