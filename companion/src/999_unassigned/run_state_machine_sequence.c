/* @k10d run_state_machine_sequence @ 0x000ea7fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Executes a complex state machine sequence involving flag polling, conditional delays,
 *   and status code returns.
 * summary:
 *   The function manipulates multiple global flag registers (e.g., DAT_0003c1ed,
 *   DAT_0003f3e1) and polls status bits in DAT_00000005 and DAT_00000001. It calls numerous
 *   subroutines (e.g., update_low_three_bits_if_flag_set, initialize_state_block) in
 *   specific orders based on flag states, often inserting delays. It returns a short status
 *   code (0, 2, or 5) indicating the outcome of the sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

short run_state_machine_sequence(void)

{
  byte bVar1;
  undefined2 uVar2;
  int iVar3;
  ushort uVar4;
  short sStack_1a;
  
  sStack_1a = 0;
  FUN_000ed7b6();
  copy_and_mask_four_bytes();
  IO8(0x3c1ed) = IO8(0x3c1ed) & 0xfc | 0x80;
  IO8(0x3c1ea) = IO8(0x3c1ea) & 99;
  if (((IO8(0x3f3e1) & 2) != 0) &&
     ((IO8(0x3c214) = IO8(0x3c214) & 0xf7, (IO8(0x3c035) & 0x60) == 0 ||
      ((IO8(0x3c035) & 0x7f) >> 5 == 3)))) {
    IO8(0x3c214) = IO8(0x3c214) | 8;
    bVar1 = IO8(0x1);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(0x1);
    }
  }
  if ((IO8(0x3f3e1) & 0x80) == 0) {
    if ((IO8(0x3c066) & 2) == 0) {
      bVar1 = IO8(0x5);
      if ((bVar1 & 4) != 0) {
        return 5;
      }
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 | 0x80;
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        write_three_bytes_to_low_memory();
        set_two_byte_state_pair_000ecd94();
        if ((IO8(0x3c003) & 0x10) != 0) {
          IO8(0xd7) = 0x13;
          IO16(0x3c262) = IO16(0xd4);
          IO16(0x3c262) = IO16(0x3c262) << 2;
        }
        initialize_state_block(IO16(0x3c262));
      }
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) == 0) {
        bVar1 = IO8(0x5);
        if (((bVar1 & 4) != 0) || (iVar3 = check_two_flag_conditions_000e6c7e(), iVar3 == 1)) {
          bVar1 = IO8(0xa);
          IO8(0xa) = bVar1 & 0x7f;
          IO16(0x56) = 0;
          return 5;
        }
        bVar1 = IO8(0x1);
        if ((bVar1 & 4) != 0) {
          sStack_1a = 2;
          IO16(0x56) = 0;
          break;
        }
        if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
           (bVar1 = IO8(0x57), (bVar1 & 4) != 0)) {
          bVar1 = IO8(0x57);
          IO8(0x57) = bVar1 & 0xfb;
          set_two_byte_state_pair_000ecd94();
          initialize_state_block(1000);
        }
        bVar1 = IO8(0x5);
      }
    }
  }
  else if ((IO8(0x3f3e1) & 0x40) == 0) {
    uVar4 = 0;
    do {
      FUN_000d5642(1);
      if ((IO8(0x3c396) & 0x10) == 0) {
        set_two_byte_state_pair_000ecd94();
        initialize_state_block(1000);
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < 10);
  }
  if (sStack_1a == 0) {
    IO8(0x3c1ed) = IO8(0x3c1ed) & 0xef;
    if (((IO8(0x3f3e1) & 0x80) == 0) && (bVar1 = IO8(0x5), (bVar1 & 4) != 0)) {
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0x7f;
      return 5;
    }
    if ((IO8(0x3c447) == '\x03') || (IO8(0x3c447) == '\x05')) {
      IO8(0x3c1ed) = IO8(0x3c1ed) | 0x10;
      update_flag_bit_from_state_000ec6e2();
    }
    else {
      dispatch_on_state_flags_000ec0d6();
    }
    bVar1 = IO8(0x1);
    if (((bVar1 & 4) == 0) && (((IO8(0x3c000) & 8) != 0 || ((IO8(0x3c391) & 4) != 0)))) {
      update_low_three_bits_if_flag_set(1);
      FUN_000eaf7a();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        store_param_and_call_sequence(2);
      }
      else {
        store_param_and_call_sequence(0);
      }
      if (((IO8(0x3f3e1) & 1) == 0) && ((IO8(0x3c396) & 0x10) == 0)) {
        run_timed_polling_loop();
      }
      else {
        FUN_000ecd00();
        FUN_000d5642(100);
        set_three_byte_flags_000ecde4();
      }
      if ((IO8(0x3c1e7) & 0x10) == 0) {
        iVar3 = poll_status_flag_with_timeout();
        if (iVar3 == 0) {
          IO8(0x3c1eb) = IO8(0x3c1eb) & 0x7f;
          if ((IO8(0x3c1ed) & 0x10) != 0) {
            dispatch_on_state_flags_000ec0d6();
            dispatch_event_by_code_000da3b8();
          }
          bVar1 = IO8(0x1);
          if (((bVar1 & 4) == 0) && (iVar3 = check_and_set_flag_if_conditions_met(), iVar3 == 0)) {
            if (((IO8(0x3f3e1) & 0x80) == 0) && ((IO8(0x3c066) & 2) == 0)) {
              bVar1 = IO8(0xa);
              IO8(0xa) = bVar1 & 0x7f;
              IO16(0x56) = 0;
              IO16(0x50) = 14999;
              IO16(0x56) = 0x803;
              bVar1 = IO8(0x5);
              while ((bVar1 & 2) != 0) {
                bVar1 = IO8(0x57);
                if (((bVar1 & 4) != 0) && (bVar1 = IO8(0x1), (bVar1 & 4) != 0)) {
                  IO8(0x3c1ea) = IO8(0x3c1ea) | 0x10;
                }
                if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
                   (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
                  bVar1 = IO8(0x4f);
                  IO8(0x4f) = bVar1 & 0xfb;
                  update_status_flags_and_counters_000de274(1000);
                }
                bVar1 = IO8(0x5);
              }
              if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
                bVar1 = IO8(0x4f);
                while ((bVar1 & 4) == 0) {
                  bVar1 = IO8(0x4f);
                }
                bVar1 = IO8(0x4f);
                IO8(0x4f) = bVar1 & 0xfb;
                update_status_flags_and_counters_000de274(1000);
              }
              IO16(0x56) = 0;
            }
          }
          else {
            bVar1 = IO8(0x2);
            IO8(0x2) = bVar1 & 0xfc;
            sStack_1a = 2;
          }
          if (sStack_1a == 0) {
            clear_three_status_bits();
            update_low_three_bits_if_flag_set(2);
            IO8(0x3c00c) = IO8(0x3c00c) | 4;
            write_masked_field_and_call_two_routines(0xb,IO8(0x3c00c));
            if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
              bVar1 = IO8(0x4f);
              while ((bVar1 & 4) == 0) {
                bVar1 = IO8(0x4f);
              }
              bVar1 = IO8(0x4f);
              IO8(0x4f) = bVar1 & 0xfb;
              set_three_byte_flags_000ecde4();
              set_two_byte_state_flags();
              update_status_flags_and_counters_000de274(1000);
              IO16(0x3c1e8) = 0;
              if (IO8(0x3f3eb) != 0) {
                do {
                  bVar1 = IO8(0x4f);
                  if ((bVar1 & 4) != 0) {
                    IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
                    bVar1 = IO8(0x4f);
                    IO8(0x4f) = bVar1 & 0xfb;
                    set_two_byte_state_flags();
                    update_status_flags_and_counters_000de274(1000);
                  }
                } while (IO16(0x3c1e8) < IO8(0x3f3eb));
              }
            }
            IO8(0xd7) = 0x13;
            if ((((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\x11')) || ((IO8(0x3c4d1) & 8) != 0))
               || ((IO8(0x3c4d0) & 0x40) != 0)) {
              uVar2 = IO16(0xd4);
              IO16(0x3c1f0) = unsigned_divide(uVar2,0xfa);
              IO16(0x3c1f0) = IO16(0x3c1f0) + 0xc;
            }
            else {
              uVar2 = IO16(0xd4);
              IO16(0x3c1f0) = unsigned_divide(uVar2,0xfa);
              IO16(0x3c1f0) = IO16(0x3c1f0) + 0x18;
            }
            if (((IO8(0x3c036) & 1) == 0) && ((IO8(0x3c58b) & 0x40) != 0)) {
              IO16(0x3c1f0) = IO16(0x3c1f0) + 0x14;
            }
            wait_and_clear_flag_bit2();
            if (((IO8(0x3c493) == '\t') || (IO8(0x3c493) == '\b')) &&
               (((IO8(0x3c4de) & 0x10) != 0 && ((IO8(0x3c036) & 1) == 0)))) {
              IO16(0x3c1f0) = IO16(0x3c1f0) + 0x14;
              IO16(0x3c1e8) = 0;
              do {
                if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
                  bVar1 = IO8(0x4f);
                  while ((bVar1 & 4) == 0) {
                    bVar1 = IO8(0x4f);
                  }
                  bVar1 = IO8(0x4f);
                  IO8(0x4f) = bVar1 & 0xfb;
                  update_status_flags_and_counters_000de274(1000);
                }
                IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
              } while (IO16(0x3c1e8) < 0x14);
            }
            if ((IO8(0x3c1ea) & 0x10) == 0) {
              process_camera_state_update();
            }
            else {
              bVar1 = IO8(0x2);
              IO8(0x2) = bVar1 & 0xfe;
              bVar1 = IO8(0x2);
              IO8(0x2) = bVar1 & 0xfd;
            }
            IO8(0x3c1ea) = IO8(0x3c1ea) & 0xef;
            process_pending_state_flags();
            if ((IO8(0x3f3e1) & 0x80) != 0) {
              FUN_000d5642(0x14);
            }
          }
          else {
            FUN_000da752();
            call_e31d6_with_0x1b_and_low_nibble();
            IO8(0x3c4bf) = IO8(0x3c4bf) & 0xf7;
          }
        }
        else {
          IO8(0x3c1eb) = IO8(0x3c1eb) | 0x80;
          FUN_000ec670();
          sStack_1a = 2;
        }
        if (((sStack_1a == 0) && ((IO8(0x3f3e1) & 0x80) == 0)) && ((IO8(0x3c066) & 2) == 0)) {
          bVar1 = IO8(0xa);
          IO8(0xa) = bVar1 | 0x80;
          if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
            bVar1 = IO8(0x4f);
            while ((bVar1 & 4) == 0) {
              bVar1 = IO8(0x4f);
            }
            bVar1 = IO8(0x4f);
            IO8(0x4f) = bVar1 & 0xfb;
            set_three_byte_flags_000ecde4();
            update_status_flags_and_counters_000de274(1000);
          }
          IO16(0x56) = 0;
          IO16(0x50) = 9999;
          IO16(0x56) = 0x803;
          if (((IO8(0x3c4d0) & 0x20) != 0) && ((IO8(0x3c038) & 0x20) == 0)) {
            IO8(0x3c041) = IO8(0x3c041) + '\x01';
          }
          if ((((IO8(0x3c447) == '\x01') || (IO8(0x3c44a) == '\x01')) ||
              ((IO8(0x3c4d0) & 0x20) != 0)) && ((IO8(0x3c391) & 2) == 0)) {
            IO8(0x3f55e) = IO8(0x3f55e) | 8;
          }
          else {
            IO8(0x3f55e) = IO8(0x3f55e) & 0xf7;
          }
          IO16(0x3c1e8) = 0;
          if (((IO8(0x3c396) & 0x10) != 0) || ((IO8(0x3f3e1) & 0x40) != 0)) {
            IO16(0x3c1e8) = 10;
          }
          bVar1 = IO8(0x5);
          while (((bVar1 & 2) == 0 || (IO16(0x3c1e8) < 10))) {
            if (((IO8(0x3c396) & 0x10) == 0) &&
               (((IO8(0x3f3e1) & 0x40) == 0 && (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)))) {
              bVar1 = IO8(0x4f);
              IO8(0x4f) = bVar1 & 0xfb;
              IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
              if (IO16(0x3c1e8) < 10) {
                update_status_flags_and_counters_000de274(1000);
              }
              else {
                update_global_state_flags(1000);
              }
            }
            bVar1 = IO8(0x5);
          }
          IO16(0x3c1e8) = 0;
          do {
            if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
              bVar1 = IO8(0x4f);
              while ((bVar1 & 4) == 0) {
                bVar1 = IO8(0x4f);
              }
              bVar1 = IO8(0x4f);
              IO8(0x4f) = bVar1 & 0xfb;
              if (IO16(0x3c1e8) == 3) {
                set_two_byte_state_pair_000ecd94();
              }
              update_global_state_flags(1000);
            }
            IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
          } while (IO16(0x3c1e8) < 4);
          execute_conditional_init_sequence();
          bVar1 = IO8(0x57);
          while ((bVar1 & 4) == 0) {
            bVar1 = IO8(0x57);
          }
          IO16(0x56) = 0;
          clear_bit_in_dat_0003c00b();
          FUN_000da752();
          call_e31d6_with_0x1b_and_low_nibble();
          IO8(0x3c4bf) = IO8(0x3c4bf) & 0xf7;
        }
        IO8(0x3c1eb) = IO8(0x3c1eb) & 0xf5;
        update_low_three_bits_if_flag_set(3);
        if (((IO8(0x3f3e1) & 1) == 0) && ((IO8(0x3c396) & 0x10) == 0)) {
          wait_for_status_flag();
          clear_three_flag_bits();
          IO16(0x4e) = 0;
          IO16(0x56) = 0;
        }
        else {
          FUN_000d5642(0x32);
        }
      }
      else {
        sStack_1a = 2;
      }
      update_low_three_bits_if_flag_set(7);
    }
    else {
      sStack_1a = 2;
    }
  }
  if (((IO8(0x3f3e1) & 0x80) == 0) && ((IO8(0x3c066) & 2) == 0)) {
    if (sStack_1a != 0) {
      check_two_flag_conditions_000f04b2();
      FUN_000d5642(5);
    }
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
  }
  copy_four_bytes_between_dat();
  copy_and_send_two_values();
  IO8(0x3c1ed) = IO8(0x3c1ed) & 0x7f;
  return sStack_1a;
}
