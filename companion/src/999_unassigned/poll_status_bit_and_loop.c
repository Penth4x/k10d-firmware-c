/* @k10d poll_status_bit_and_loop @ 0x000e91be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks a bit in a global flag, and if clear, runs a nested polling loop calling various
 *   subroutines until the bit is set.
 * summary:
 *   The function tests bit 24 of uRam00000000. If clear, it initializes several globals and
 *   enters a loop that repeatedly calls set_flag_and_write_two_bytes and waits for bit 17
 *   of uRam00000000. It updates counters and calls busy_wait_on_mode_flag(100) in the inner
 *   loop. Returns 1 if the initial bit was clear, 0 otherwise.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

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
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 | 1;
    bVar1 = IO8(0x40a);
    IO8(0x40a) = bVar1 | 1;
    clear_state_flags_and_set_bit();
    process_state_flags_and_dispatch_000cb0c6();
    fill_four_bytes_with_pattern(0);
    dispatch_mode_transition_000dfc72(1,0);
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
          run_state_machine_sequence();
          IO8(0x3f3e1) = IO8(0x3f3e1) & 0x7f;
          FUN_000d5642(0x1e);
          bVar1 = IO8(0x1);
        }
        FUN_000d5642(1);
        set_three_flag_bits_and_notify();
        cVar3 = cVar3 + '\x01';
        if (cVar3 == '\v') {
          cVar3 = '\0';
        }
        IO8(0x3c21f) = cVar3 + '\x04';
        FUN_000e8e52();
        bVar1 = IO8(0x400);
        IO8(0x400) = bVar1 & 0xfe;
        bVar1 = IO8(0x40a);
        IO8(0x40a) = bVar1 | 1;
        busy_wait_on_mode_flag(100);
        bVar1 = IO8(0x0);
        if ((bVar1 & 1) != 0) break;
        bVar1 = IO8(0x400);
        IO8(0x400) = bVar1 | 1;
        bVar1 = IO8(0x40a);
        IO8(0x40a) = bVar1 & 0xfe;
        FUN_000e92b6();
      }
      bVar1 = IO8(0x0);
    }
    copy_four_bytes_between_dat();
    clear_and_set_status_flags_000e9c42();
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
