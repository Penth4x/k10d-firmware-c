/* @k10d FUN_000e23d0 @ 0x000e23d0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e23d0(void)
{
  ushort uVar1;
  volatile byte *pbVar2;
  ushort uVar3;
  
  poll_status_bit_sequence();
  uVar1 = IO16(0x3c21e);
  poll_status_bit_sequence();
  uVar3 = IO16(0x3c21e);
  if ((uVar1 == 0x31) || (uVar1 == 0x33)) {
    pbVar2 = (volatile void *)&DAT_0003c100;
  }
  else if (uVar1 == 0x32) {
    pbVar2 = (volatile void *)&DAT_0003c108;
  }
  else {
    pbVar2 = (volatile void *)&DAT_0003c13c;
  }
  lens_read_bytes_if_enabled(uVar1,pbVar2,IO16(0x3c21e));
  check_and_wait_for_byte(uVar1,(int)pbVar2,uVar3);
  for (; uVar3 != 0; uVar3 = uVar3 - 1) {
    IO16(0x3c21e) = (ushort)*pbVar2;
    pbVar2 = pbVar2 + 1;
    FUN_000e9d46();
  }
  return;
}
