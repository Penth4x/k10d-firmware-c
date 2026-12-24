/* @k10d check_and_update_status_flags @ 0x000f2a2c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks two specific bits in status registers and, if set, executes a sequence of
 *   hardware operations and updates a result byte.
 * summary:
 *   The function first checks if bit 5 of DAT_0003c126 and bit 6 of DAT_0003c143 are set.
 *   If both conditions are met, it calls a series of functions
 *   (write_masked_field_and_call_two_routines, busy_wait_on_mode_flag, etc.) with various
 *   parameters, likely configuring or triggering hardware components. It then reads values
 *   from DAT_0003c100 and DAT_0003c10f, processes them via lens_subtract_popcount, and sets
 *   DAT_0003c122 to 0x11 if the results are non-zero. Finally, it sets bit 6 of
 *   DAT_0003c143 and returns the value of DAT_0003c122. The function also preserves the
 *   value of DAT_00000420 across the operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint8_t check_and_update_status_flags(void)

{
  undefined1 uVar1;
  byte bVar2;
  int iVar3;
  undefined4 uStack_18;
  
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    uStack_18 = companion_read_ps();
    __DI();
    uVar1 = IO8(0x420);
    write_masked_field_and_call_two_routines(7,IO8(0x3c008) | 0xc);
    write_masked_field_and_call_two_routines(0x17,0xf0);
    bVar2 = IO8(0x484);
    if ((bVar2 & 3) == 2) {
      busy_wait_on_mode_flag(0x41);
    }
    pa_read_3c012(8);
    write_masked_field_and_call_two_routines(0x17,0xe0);
    busy_wait_on_mode_flag(0x14);
    update_ram_byte_bits(0x1f);
    write_ram_config_bytes();
    call_subroutine_with_0x1e();
    lens_fill_buffer_repeated_byte((volatile void *)&DAT_0003c100,0x20);
    lens_fill_buffer_repeated_byte((volatile void *)&DAT_0003c140,8);
    iVar3 = lens_subtract_popcount(IO8(0x3c100) >> 3,2);
    if ((iVar3 != 0) || (iVar3 = lens_subtract_popcount(IO8(0x3c10f) & 7,2), iVar3 != 0)) {
      IO8(0x3c122) = 0x11;
    }
    configure_two_parameter_state(1,0);
    IO8(0x3c143) = IO8(0x3c143) | 0x40;
    IO8(0x420) = uVar1;
    companion_write_ps(uStack_18);
  }
  return IO8(0x3c122);
}
