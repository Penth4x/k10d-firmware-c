/* @k10d build_and_send_status_byte @ 0x000f6ec4
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Conditionally assembles a status byte from flag bits and sends it via
 *   send_two_byte_command_with_payload.
 * summary:
 *   Checks bit 6 of DAT_0003c128; if set, constructs a byte in DAT_0003c131 by combining
 *   bits from DAT_0003ce06, DAT_0003ce05, and DAT_0003cb80. If DAT_0003ce00 bit 6 is set,
 *   ORs in either 0x40 or 0x80 based on bit 3 of DAT_0003ce08. Finally calls
 *   send_two_byte_command_with_payload with parameters 0x89, 0x20, pointer to DAT_0003c131,
 *   and length 1, likely transmitting the assembled byte.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void build_and_send_status_byte(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c128).b6 != 0)) {
    IO8(0x3c131) = IO8(0x3ce06) & 0x3c | (IO8(0x3ce05) & 1) << 1 | IO8(0x3cb80) & 1;
    if ((BITS8(0x3ce00).b6 != 0)) {
      if ((BITS8(0x3ce08).b3 == 0)) {
        bVar1 = 0x40;
      }
      else {
        bVar1 = 0x80;
      }
      IO8(0x3c131) = IO8(0x3c131) | bVar1;
    }
    send_two_byte_command_with_payload(0x89,0x20,(volatile void *)&DAT_0003c131,1);
  }
  return;
}
