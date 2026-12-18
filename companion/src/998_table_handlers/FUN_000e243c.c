/* @k10d FUN_000e243c @ 0x000e243c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e243c(void)
{
  short sVar1;
  short sVar2;
  short sVar3;
  volatile undefined1 *puVar4;
  
  poll_status_bit_sequence();
  sVar1 = IO16(0x3c21e);
  poll_status_bit_sequence();
  sVar2 = IO16(0x3c21e);
  puVar4 = (volatile void *)&DAT_0003c13c;
  for (sVar3 = IO16(0x3c21e); sVar3 != 0; sVar3 = sVar3 + -1) {
    poll_status_bit_sequence();
    *puVar4 = (signed char)IO16(0x3c21e);
    puVar4 = puVar4 + 1;
  }
  dispatch_event_if_enabled_000e155a(sVar1,(uint32_t)&DAT_0003c13c,sVar2);
  transmit_bytes_if_enabled(sVar1,(volatile void *)&DAT_0003c13c,sVar2);
  return;
}
