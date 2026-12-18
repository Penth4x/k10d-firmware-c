/* @k10d poll_byte_until_change @ 0x000e11aa
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Polls a byte at DAT_0003c128 via poll_input_and_fill_buffer until it changes or a retry
 *   limit is reached.
 * summary:
 *   Checks bit 1 of DAT_00000008 as a gate. If set, it repeatedly calls
 *   poll_input_and_fill_buffer(0x82,5,&DAT_0003c128,1) up to two times, comparing the new
 *   value against the initial snapshot cVar1. After the loop, it calls
 *   poll_input_and_fill_buffer(0x82,1,&DAT_0003c12d,1) and
 *   update_low_nibble_if_flags_set(7). If bit 0 of DAT_0003c022 is set, it sets bit 3 of
 *   DAT_0003c130 and calls update_status_byte_and_send_000e1af0. The specific hardware or
 *   protocol role of the 0x82 command and the DAT globals is not determinable from the
 *   pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void poll_byte_until_change(void)

{
  byte bVar1;
  signed char cVar2;
  int iVar3;
  
  cVar2 = IO8(0x3c128);
  bVar1 = IO8(0x8);
  if ((bVar1 & 2) != 0) {
    iVar3 = 2;
    do {
      poll_input_and_fill_buffer(0x82,5,(volatile void *)&DAT_0003c128,1);
      if (cVar2 == IO8(0x3c128)) {
        iVar3 = 0;
      }
      else {
        iVar3 = iVar3 + -1;
      }
    } while (iVar3 != 0);
    poll_input_and_fill_buffer(0x82,1,(volatile void *)&DAT_0003c12d,1);
    update_low_nibble_if_flags_set(7);
    if ((BITS8(0x3c022).b0 != 0)) {
      BITS8(0x3c130).b3 = 1;
      update_status_byte_and_send_000e1af0();
    }
  }
  return;
}
