/* motor_eeprom_misc.c - Consolidated from 2 single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x000ea15a..0x000ea7fa. Factual/hardware-grounded names only.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S5c2. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d clear_bits_in_ram_byte @ 0x000ea15a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears specific bits in a RAM byte and counts iterations until bit 0 is clear.
 * summary:
 *   Calls clear_interrupt_flags_and_update_counters, then performs a fixed 8-iteration loop
 *   that clears bit 1 and conditionally bit 2 of bRam00000000. It then loops up to 14
 *   times, clearing bit 2 each iteration, until bit 0 of bRam00000000 is 0. Finally calls
 *   clear_bit_and_set_flags and returns the iteration count from the second loop.
 * @end */
ushort __attribute__((noinline, noipa)) me_clear_bits_in_ram_byte(void)

{
  unsigned short bit;
  unsigned short n;

  clear_interrupt_flags_and_update_counters();
  for (bit = 8; ; ) {
    if ((bit & 6) == 0) {
      BITS8(0x0).b1 = 0;
    }
    else {
      BITS8(0x0).b1 = 1;
    }
    BITS8(0x0).b2 = 1;
    __asm("\tNOP");
    __asm("\tNOP");
    bit = (unsigned short)(bit >> 1);
    BITS8(0x0).b2 = 0;
    if (bit == 0) break;
  }
  n = 0;
  do {
    BITS8(0x0).b1 = 0;
    BITS8(0x0).b2 = 1;
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    n = (unsigned short)(n + 1);
    BITS8(0x0).b2 = 0;
    if (!BITS8(0x0).b0) break;
  } while (n < 14);
  clear_bit_and_set_flags();
  return n;
}

/* @k10d run_state_machine_sequence @ 0x000ea7fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Executes a complex state machine sequence involving flag polling, conditional delays,
 *   and status code returns.
 * summary:
 *   The function manipulates multiple global flag registers (e.g., DAT_0003c1ed,
 *   DAT_0003f3e1) and polls status bits in DAT_00000005 and DAT_00000001. It calls numerous
 *   subroutines (e.g., lens_update_low_three_bits, initialize_state_block) in
 *   specific orders based on flag states, often inserting delays. It returns a short status
 *   code (0, 2, or 5) indicating the outcome of the sequence.
 * @end */
short __attribute__((noinline, noipa)) me_run_state_machine_sequence(void)

{
  byte bVar1;
  undefined2 uVar2;
  int iVar3;
  ushort uVar4;
  short sStack_1a;
  
  sStack_1a = 0;
  me_write_3c207();
  copy_and_mask_four_bytes();
  IO8(0x3c1ed) = IO8(0x3c1ed) & 0xfc | 0x80;
  IO8(0x3c1ea) = IO8(0x3c1ea) & 99;
  if (((BITS8(0x3f3e1).b1 != 0)) &&
     ((IO8(0x3c214) = IO8(0x3c214) & 0xf7, (IO8(0x3c035) & 0x60) == 0 ||
      ((IO8(0x3c035) & 0x7f) >> 5 == 3)))) {
    IO8(0x3c214) = IO8(0x3c214) | 8;
    bVar1 = IO8(0x1);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(0x1);
    }
  }
  if ((BITS8(0x3f3e1).b7 == 0)) {
    if ((BITS8(0x3c066).b1 == 0)) {
      bVar1 = IO8(0x5);
      if ((bVar1 & 4) != 0) {
        return 5;
      }
      BITS8(0xa).b7 = 1;
      if (((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) {
        write_three_bytes_to_low_memory();
        me_write_db();
        if ((BITS8(0x3c003).b4 != 0)) {
          IO8(0xd7) = 0x13;
          IO16(0x3c262) = IO16(0xd4);
          IO16(0x3c262) = IO16(0x3c262) << 2;
        }
        afs_initialize_state_block(IO16(0x3c262));
      }
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) == 0) {
        bVar1 = IO8(0x5);
        if (((bVar1 & 4) != 0) || (iVar3 = pa_check_flag_bits_3c395(), iVar3 == 1)) {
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
        if ((((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) &&
           (bVar1 = IO8(0x57), (bVar1 & 4) != 0)) {
          bVar1 = IO8(0x57);
          IO8(0x57) = bVar1 & 0xfb;
          me_write_db();
          afs_initialize_state_block(1000);
        }
        bVar1 = IO8(0x5);
      }
    }
  }
  else if ((BITS8(0x3f3e1).b6 == 0)) {
    uVar4 = 0;
    do {
      cc_wait_for_mode_flag_and_toggle(1);
      if ((IO8(0x3c396) & 0x10) == 0) {
        me_write_db();
        afs_initialize_state_block(1000);
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < 10);
  }
  if (sStack_1a == 0) {
    BITS8(0x3c1ed).b4 = 0;
    if (((BITS8(0x3f3e1).b7 == 0)) && (bVar1 = IO8(0x5), (bVar1 & 4) != 0)) {
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0x7f;
      return 5;
    }
    if ((IO8(0x3c447) == '\x03') || (IO8(0x3c447) == '\x05')) {
      BITS8(0x3c1ed).b4 = 1;
      me_write_3c1eb();
    }
    else {
      me_write_3c46d();
    }
    bVar1 = IO8(0x1);
    if (((bVar1 & 4) == 0) && (((BITS8(0x3c000).b3 != 0) || ((BITS8(0x3c391).b2 != 0))))) {
      lens_update_low_three_bits(1);
      me_set_3c1e7_b4();
      if (((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) {
        cc_store_param_and_call_sequence(2);
      }
      else {
        cc_store_param_and_call_sequence(0);
      }
      if (((BITS8(0x3f3e1).b0 == 0)) && ((IO8(0x3c396) & 0x10) == 0)) {
        run_timed_polling_loop();
      }
      else {
        me_write_3c1e2();
        cc_wait_for_mode_flag_and_toggle(100);
        me_write_4e_2();
      }
      if ((BITS8(0x3c1e7).b4 == 0)) {
        iVar3 = poll_status_flag_with_timeout();
        if (iVar3 == 0) {
          IO8(0x3c1eb) = IO8(0x3c1eb) & 0x7f;
          if ((BITS8(0x3c1ed).b4 != 0)) {
            me_write_3c46d();
            afs_dispatch_event_by_code();
          }
          bVar1 = IO8(0x1);
          if (((bVar1 & 4) == 0) && (iVar3 = check_and_set_flag_if_conditions_met(), iVar3 == 0)) {
            if (((BITS8(0x3f3e1).b7 == 0)) && ((BITS8(0x3c066).b1 == 0))) {
              BITS8(0xa).b7 = 0;
              IO16(0x56) = 0;
              IO16(0x50) = 14999;
              IO16(0x56) = 0x803;
              bVar1 = IO8(0x5);
              while ((bVar1 & 2) != 0) {
                bVar1 = IO8(0x57);
                if (((bVar1 & 4) != 0) && (bVar1 = IO8(0x1), (bVar1 & 4) != 0)) {
                  IO8(0x3c1ea) = IO8(0x3c1ea) | 0x10;
                }
                if ((((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) &&
                   (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
                  bVar1 = IO8(0x4f);
                  IO8(0x4f) = bVar1 & 0xfb;
                  afs_update_status_flags_and_counters(1000);
                }
                bVar1 = IO8(0x5);
              }
              if (((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) {
                bVar1 = IO8(0x4f);
                while ((bVar1 & 4) == 0) {
                  bVar1 = IO8(0x4f);
                }
                bVar1 = IO8(0x4f);
                IO8(0x4f) = bVar1 & 0xfb;
                afs_update_status_flags_and_counters(1000);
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
            lens_update_low_three_bits(2);
            IO8(0x3c00c) = IO8(0x3c00c) | 4;
            write_masked_field_and_call_two_routines(0xb,IO8(0x3c00c));
            if (((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) {
              bVar1 = IO8(0x4f);
              while ((bVar1 & 4) == 0) {
                bVar1 = IO8(0x4f);
              }
              BITS8(0x4f).b2 = 0;
              me_write_4e_2();
              set_two_byte_state_flags();
              afs_update_status_flags_and_counters(1000);
              IO16(0x3c1e8) = 0;
              if (IO8(0x3f3eb) != 0) {
                do {
                  bVar1 = IO8(0x4f);
                  if ((bVar1 & 4) != 0) {
                    IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
                    bVar1 = IO8(0x4f);
                    IO8(0x4f) = bVar1 & 0xfb;
                    set_two_byte_state_flags();
                    afs_update_status_flags_and_counters(1000);
                  }
                } while (IO16(0x3c1e8) < IO8(0x3f3eb));
              }
            }
            IO8(0xd7) = 0x13;
            if ((((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\x11')) || ((BITS8(0x3c4d1).b3 != 0)))
               || ((BITS8(0x3c4d0).b6 != 0))) {
              uVar2 = IO16(0xd4);
              IO16(0x3c1f0) = unsigned_divide(uVar2,0xfa);
              IO16(0x3c1f0) = IO16(0x3c1f0) + 0xc;
            }
            else {
              uVar2 = IO16(0xd4);
              IO16(0x3c1f0) = unsigned_divide(uVar2,0xfa);
              IO16(0x3c1f0) = IO16(0x3c1f0) + 0x18;
            }
            if (((BITS8(0x3c036).b0 == 0)) && ((BITS8(0x3c58b).b6 != 0))) {
              IO16(0x3c1f0) = IO16(0x3c1f0) + 0x14;
            }
            wait_and_clear_flag_bit2();
            if (((IO8(0x3c493) == '\t') || (IO8(0x3c493) == '\b')) &&
               (((BITS8(0x3c4de).b4 != 0) && ((BITS8(0x3c036).b0 == 0))))) {
              IO16(0x3c1f0) = IO16(0x3c1f0) + 0x14;
              IO16(0x3c1e8) = 0;
              do {
                if (((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) {
                  bVar1 = IO8(0x4f);
                  while ((bVar1 & 4) == 0) {
                    bVar1 = IO8(0x4f);
                  }
                  bVar1 = IO8(0x4f);
                  IO8(0x4f) = bVar1 & 0xfb;
                  afs_update_status_flags_and_counters(1000);
                }
                IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
              } while (IO16(0x3c1e8) < 0x14);
            }
            if ((IO8(0x3c1ea) & 0x10) == 0) {
              process_camera_state_update();
            }
            else {
              BITS8(0x2).b0 = 0;
              bVar1 = IO8(0x2);
              IO8(0x2) = bVar1 & 0xfd;
            }
            IO8(0x3c1ea) = IO8(0x3c1ea) & 0xef;
            process_pending_state_flags();
            if ((BITS8(0x3f3e1).b7 != 0)) {
              cc_wait_for_mode_flag_and_toggle(0x14);
            }
          }
          else {
            afs_read_ps_and_dispatch_on_flag();
            call_e31d6_with_0x1b_and_low_nibble();
            BITS8(0x3c4bf).b3 = 0;
          }
        }
        else {
          IO8(0x3c1eb) = IO8(0x3c1eb) | 0x80;
          me_set_2_b1();
          sStack_1a = 2;
        }
        if (((sStack_1a == 0) && ((BITS8(0x3f3e1).b7 == 0))) && ((BITS8(0x3c066).b1 == 0))) {
          BITS8(0xa).b7 = 1;
          if (((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) {
            bVar1 = IO8(0x4f);
            while ((bVar1 & 4) == 0) {
              bVar1 = IO8(0x4f);
            }
            bVar1 = IO8(0x4f);
            IO8(0x4f) = bVar1 & 0xfb;
            me_write_4e_2();
            afs_update_status_flags_and_counters(1000);
          }
          IO16(0x56) = 0;
          IO16(0x50) = 9999;
          IO16(0x56) = 0x803;
          if (((BITS8(0x3c4d0).b5 != 0)) && ((BITS8(0x3c038).b5 == 0))) {
            IO8(0x3c041) = IO8(0x3c041) + '\x01';
          }
          if ((((IO8(0x3c447) == '\x01') || (IO8(0x3c44a) == '\x01')) ||
              ((BITS8(0x3c4d0).b5 != 0))) && ((BITS8(0x3c391).b1 == 0))) {
            BITS8(0x3f55e).b3 = 1;
          }
          else {
            BITS8(0x3f55e).b3 = 0;
          }
          IO16(0x3c1e8) = 0;
          if (((IO8(0x3c396) & 0x10) != 0) || ((BITS8(0x3f3e1).b6 != 0))) {
            IO16(0x3c1e8) = 10;
          }
          bVar1 = IO8(0x5);
          while (((bVar1 & 2) == 0 || (IO16(0x3c1e8) < 10))) {
            if (((IO8(0x3c396) & 0x10) == 0) &&
               (((BITS8(0x3f3e1).b6 == 0) && (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)))) {
              bVar1 = IO8(0x4f);
              IO8(0x4f) = bVar1 & 0xfb;
              IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
              if (IO16(0x3c1e8) < 10) {
                afs_update_status_flags_and_counters(1000);
              }
              else {
                afs_update_global_state_flags(1000);
              }
            }
            bVar1 = IO8(0x5);
          }
          IO16(0x3c1e8) = 0;
          do {
            if (((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) {
              bVar1 = IO8(0x4f);
              while ((bVar1 & 4) == 0) {
                bVar1 = IO8(0x4f);
              }
              bVar1 = IO8(0x4f);
              IO8(0x4f) = bVar1 & 0xfb;
              if (IO16(0x3c1e8) == 3) {
                me_write_db();
              }
              afs_update_global_state_flags(1000);
            }
            IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
          } while (IO16(0x3c1e8) < 4);
          cc_execute_conditional_init_sequence();
          bVar1 = IO8(0x57);
          while ((bVar1 & 4) == 0) {
            bVar1 = IO8(0x57);
          }
          IO16(0x56) = 0;
          me_read_3c00b_2();
          afs_read_ps_and_dispatch_on_flag();
          call_e31d6_with_0x1b_and_low_nibble();
          BITS8(0x3c4bf).b3 = 0;
        }
        IO8(0x3c1eb) = IO8(0x3c1eb) & 0xf5;
        lens_update_low_three_bits(3);
        if (((BITS8(0x3f3e1).b0 == 0)) && ((IO8(0x3c396) & 0x10) == 0)) {
          wait_for_status_flag();
          clear_three_flag_bits();
          IO16(0x4e) = 0;
          IO16(0x56) = 0;
        }
        else {
          cc_wait_for_mode_flag_and_toggle(0x32);
        }
      }
      else {
        sStack_1a = 2;
      }
      lens_update_low_three_bits(7);
    }
    else {
      sStack_1a = 2;
    }
  }
  if (((BITS8(0x3f3e1).b7 == 0)) && ((BITS8(0x3c066).b1 == 0))) {
    if (sStack_1a != 0) {
      cc_check_two_flag_conditions_low();
      cc_wait_for_mode_flag_and_toggle(5);
    }
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
  }
  copy_four_bytes_between_dat();
  copy_and_send_two_values();
  BITS8(0x3c1ed).b7 = 0;
  return sStack_1a;
}
