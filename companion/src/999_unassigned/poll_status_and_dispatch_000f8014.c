/* @k10d poll_status_and_dispatch_000f8014 @ 0x000f8014
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Polls a status flag in DAT_00000005 and conditionally invokes a sequence of handler
 *   functions based on bit states.
 * summary:
 *   The function waits for bit 1 of DAT_00000005 to clear, then checks bit 0 and bit 7 of
 *   DAT_00000002 to determine execution path. It manipulates DAT_0000000a (setting/clearing
 *   bit 7) and calls various subroutines (clear_and_set_flag_bits_000d59c4,
 *   store_byte_and_constant, etc.) in a loop while bit 1 of DAT_00000005 is set. Returns a
 *   status code (0, 6, or 7) indicating the outcome of the polling sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

int poll_status_and_dispatch_000f8014(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  iVar3 = 0;
  __DI();
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x80;
  bVar1 = IO8(0x5);
  while ((bVar1 & 2) != 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 1) == 0) {
    bVar1 = IO8(0x2);
    bVar4 = (bVar1 & 0x80) != 0;
    if (bVar4) {
      clear_and_set_flag_bits_000d59c4();
      bVar1 = IO8(0xd1);
      IO8(0xd1) = bVar1 & 0xfe;
    }
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
    bVar1 = IO8(0x5);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(0x5);
    }
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 | 0x80;
    if (bVar4) {
      store_byte_and_constant(0x3d08);
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) != 0) {
        iVar2 = test_bit_2_of_dat_000000cf();
        if (iVar2 != 0) {
          clear_bit_2_of_global_flag();
          update_low_address_byte_state();
          configure_timer_channels();
          FUN_000d5b38(0x41);
        }
        iVar2 = test_bit_2_of_dat_0003c030();
        if (iVar2 != 0) {
          iVar3 = 7;
          break;
        }
        bVar1 = IO8(0x5);
      }
      clear_dat_000000ce();
      bVar1 = IO8(0x5);
      if ((bVar1 & 1) != 0) {
        iVar3 = 7;
      }
    }
    else {
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) != 0) {
        bVar1 = IO8(0x5);
      }
    }
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
    if (iVar3 == 0) {
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) == 0) {
        bVar1 = IO8(0x5);
      }
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 | 0x80;
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) != 0) {
        bVar1 = IO8(0x5);
      }
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0x7f;
    }
  }
  else {
    iVar3 = 6;
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
  }
  if (iVar3 != 7) {
    toggle_bit_and_wait_for_flag_000f81d2();
  }
  clear_two_flag_bits_and_call_helpers();
  __EI();
  return iVar3;
}
