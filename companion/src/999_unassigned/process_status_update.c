/* @k10d process_status_update @ 0x000f6cca
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a global flag, calls a status handler, and writes a 2- or 3-byte status word to
 *   an unknown destination.
 * summary:
 *   The function first checks bit 6 of DAT_0003c128 and returns 0 if clear. It calls
 *   call_with_low_two_bits(0) and, if non-zero, calls build_and_send_status_byte. Depending
 *   on param_1, it constructs a 2-byte or 3-byte value in DAT_0003c13c using various global
 *   flags and calls send_two_byte_command_with_payload to transmit it. The specific meaning
 *   of the status bits and the destination of send_two_byte_command_with_payload are not
 *   determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t process_status_update(int param_1)

{
  bool bVar1;
  int iVar2;
  
  if ((BITS8(0x3c128).b6 == 0)) {
    return 0;
  }
  iVar2 = call_with_low_two_bits();
  if (iVar2 != 0) {
    build_and_send_status_byte();
    if (((BITS8(0x3ce05).b0 != 0)) && ((BITS8(0x3ce01).b0 == 0))) {
      FUN_000f7094();
    }
    if (param_1 == 0) {
      IO8(0x3c13c) = IO16(0x3cc6a) & 0x7fff;
      if ((BITS8(0x3ce02).b2 == 0)) {
        IO8(0x3c13c) = IO8(0x3c13c) | 0x8000;
      }
      send_two_byte_command_with_payload(0x89,0,(volatile void *)&DAT_0003c13c,2);
    }
    else {
      IO8(0x3c13c) = CONCAT11((signed char)IO16(0x3ce1c),(signed char)((ushort)IO16(0x3cc30) >> 8)) & 0xff3f;
      if ((BITS8(0x3ce02).b2 == 0)) {
        IO8(0x3c13c) = IO8(0x3c13c) | 0x80;
      }
      if ((BITS8(0x3ce05).b1 == 0)) {
        IO8(0x3c13e) = (undefined1)IO16(0x3cc30);
      }
      else {
        IO8(0x3c13c) = IO8(0x3c13c) & 0xff80;
        IO8(0x3c13e) = 0;
      }
      check_and_update_byte_flag();
      if ((BITS8(0x3ce06).b2 != 0)) {
        bVar1 = false;
        if (((BITS8(0x3c12e).b4 != 0)) || ((IO8(0x3c12e) & 0xc) == 0)) {
          bVar1 = true;
        }
        if (bVar1) {
          return 1;
        }
      }
      send_two_byte_command_with_payload(0x89,0x12,(volatile void *)&DAT_0003c13c,3);
    }
  }
  return 1;
}
