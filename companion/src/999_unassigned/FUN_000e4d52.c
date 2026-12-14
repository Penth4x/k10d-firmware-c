/* @k10d FUN_000e4d52 @ 0x000e4d52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000e4d52(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  IO8(0x3c020) = IO8(0x3c020) | 0x20;
  uVar3 = 0;
  IO8(0x3c07f) = IO8(0x3c07f) & 0xf7;
  IO8(0x3c02b) = IO8(0x3c02b) & 0xf7;
  set_flags_if_bit3_set();
  bVar1 = IO8(0x41);
  IO8(0x41) = bVar1 & 0xbf;
  bVar1 = IO8(0x40);
  IO8(0x40) = bVar1 & 0xbf;
  iVar2 = set_flag_and_call_helper_000db7ba();
  if (iVar2 == 1) {
    call_d5642_with_100();
  }
  FUN_000da752();
  call_subroutine_with_arg_9();
  initialize_status_flags_000c8950();
  check_and_run_state_transitions_000f0174();
  if (((IO8(0x3c00b) & 0x40) == 0) && ((IO8(0x3c02f) & 1) == 0)) {
    update_status_flag_bits_000e7ade();
    if (((IO8(0x3f3e1) & 0x80) == 0) && ((IO8(0x3c066) & 1) != 0)) {
      configure_and_wait_status_flags();
      call_subroutine_with_arg_0x4e();
      call_d5afc_with_0x52();
      call_d5afc_with_0x55();
      FUN_000d5ff0();
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 2;
    }
  }
  read_bytes_if_enabled(0x60,(void *)&DAT_0003c12c,1);
  call_subroutine_with_arg_two();
  FUN_000da752();
  if (((IO8(0x3c003) & 0x10) == 0) && ((IO8(0x3c030) & 4) == 0)) {
    IO8(0x3c00b) = IO8(0x3c00b) | 8;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  }
  if ((((IO8(0x3c066) & 2) == 0) && ((IO8(0x3c066) & 1) != 0)) && ((IO8(0x3c395) & 0x20) == 0)) {
    FUN_000d5fbe();
  }
  if ((IO8(0x3c067) & 0x80) == 0) {
    update_state_flags_and_dispatch();
  }
  if (((IO8(0x3c02f) & 1) == 0) && (iVar2 = check_bit7_of_dat_0003c003(), iVar2 != 0)) {
    FUN_000e0528();
    set_flag_if_two_bits_set();
    FUN_000d9e2c();
    toggle_flag_and_call_two_routines();
    dispatch_sequential_subroutines();
    iVar2 = poll_status_and_set_flags();
    if (iVar2 == 0) {
      call_subroutine_with_ten();
      call_subroutine_with_ten();
      IO8(0x3c32c) = IO8(0x3c32c) & 0xfd;
      uVar3 = 1;
    }
    else {
      dispatch_on_flag_bits_000e7846();
    }
  }
  IO8(0x3c020) = IO8(0x3c020) & 0xdf;
  return uVar3;
}
