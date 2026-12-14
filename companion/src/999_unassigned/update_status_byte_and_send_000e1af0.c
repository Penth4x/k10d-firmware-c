/* @k10d update_status_byte_and_send_000e1af0 @ 0x000e1af0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally sets or clears bits 4, 5, and 6 of DAT_0003c130 based on other status
 *   flags, then sends the byte via send_two_byte_command_with_payload.
 * summary:
 *   The function checks a combination of flags in DAT_0003c126, DAT_0003c143, and
 *   DAT_00000008. If the condition is met, it modifies bits 0x10, 0x20, and 0x40 of
 *   DAT_0003c130 based on the state of DAT_0003c193, DAT_0003c021, DAT_0003c030, and
 *   DAT_0003ce00. Finally, it calls send_two_byte_command_with_payload with parameters
 *   0x89, 0x26, a pointer to DAT_0003c130, and 1, suggesting it transmits the updated
 *   status byte.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_byte_and_send_000e1af0(void)

{
  byte bVar1;
  
  if ((((IO8(0x3c126) & 0x20) != 0) && ((IO8(0x3c143) & 0x40) != 0)) ||
     (bVar1 = IO8(0x8), (bVar1 & 2) != 0)) {
    if (((IO8(0x3c193) & 0x80) == 0) && ((IO8(0x3c021) & 2) == 0)) {
      IO8(0x3c130) = IO8(0x3c130) & 0xef;
    }
    else {
      IO8(0x3c130) = IO8(0x3c130) | 0x10;
    }
    if ((IO8(0x3c030) & 1) == 0) {
      IO8(0x3c130) = IO8(0x3c130) | 0x20;
    }
    else {
      IO8(0x3c130) = IO8(0x3c130) & 0xdf;
    }
    if ((IO8(0x3ce00) & 0x40) == 0) {
      IO8(0x3c130) = IO8(0x3c130) & 0xbf;
    }
    else {
      IO8(0x3c130) = IO8(0x3c130) | 0x40;
    }
  }
  send_two_byte_command_with_payload(0x89,0x26,(void *)&DAT_0003c130,1);
  return;
}
