/* @k10d poll_input_and_fill_buffer @ 0x000f2e1c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls an input source and copies the resulting bytes into a caller-provided buffer.
 * summary:
 *   The function checks two status bits in DAT_0003c126 and DAT_0003c143 to determine if an
 *   input event is ready. If ready, it initializes state, waits for data via
 *   wait_for_flag_and_set_state_000e1d48, and then loops to read bytes using
 *   wait_for_flag_and_return_state, storing them into the buffer pointed to by param_3
 *   until param_4 bytes are read. It returns the last status byte read from DAT_0003c122.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

char poll_input_and_fill_buffer(byte param_1,uint8_t param_2,uint8_t *param_3,short param_4)

{
  byte bVar1;
  undefined1 uVar2;
  bool bVar3;
  undefined1 uVar4;
  int iVar5;
  int iVar6;
  
  bVar3 = false;
  iVar5 = 0;
  iVar6 = 3;
  if (((IO8(0x3c126) & 0x20) != 0) && ((IO8(0x3c143) & 0x40) != 0)) {
    bVar3 = true;
  }
  if (bVar3) {
    uVar2 = IO8(0x420);
    FUN_000f3072();
    do {
      IO8(0x3c122) = '\0';
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 | 2;
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 & 0xf7;
      if ((param_1 & 0xf0) == 0x80) {
        iVar5 = wait_for_flag_and_set_state_000e1d48(5);
      }
      if (iVar5 == 0) {
        wait_and_write_byte_000e0fec(param_1);
        wait_and_write_byte_000e0fec(param_2);
        bVar1 = IO8(0x0);
        IO8(0x0) = bVar1 | 8;
        if ((param_1 & 0xf0) == 0x80) {
          iVar5 = wait_for_flag_and_set_state_000e1d14(200);
        }
        else {
          busy_wait_on_mode_flag(0x5a);
        }
        if (iVar5 == 0) {
          do {
            uVar4 = wait_for_flag_and_return_state();
            *param_3 = uVar4;
            param_3 = param_3 + 1;
            param_4 = param_4 + -1;
          } while (param_4 != 0);
        }
      }
      if (IO8(0x3c122) == '\b') {
        configure_two_parameter_state(0,1);
        configure_two_parameter_state(1,1);
        iVar6 = iVar6 + -1;
        busy_wait_on_mode_flag(0x14);
      }
      else {
        iVar6 = 0;
      }
    } while (iVar6 != 0);
    clear_bit_and_set_flag();
    IO8(0x420) = uVar2;
  }
  return IO8(0x3c122);
}
