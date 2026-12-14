/* @k10d poll_status_and_set_flags @ 0x000d008c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Polls a status byte for a bit-6 condition and updates a local flag byte based on
 *   several checks.
 * summary:
 *   The function calls FUN_000d5642 and clear_bit3_and_halt, then waits in a loop until bit
 *   6 of DAT_00000079 is set. It clears bit 0 of DAT_0003cf03, sets DAT_0000007a to 0x23,
 *   and re-enables a bit in DAT_00000079. It then sets bit 0 of DAT_0003cf03 if
 *   DAT_00000005 lacks bit 7 or if poll_flag_and_return_bits returns non-zero. Finally, it
 *   calls clear_bit_and_dispatch_state and returns 0xe if bit 0 of DAT_0003cf03 is set and
 *   DAT_0000007e is greater than 0xf0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int poll_status_and_set_flags(void)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  
  FUN_000d5642(IO8(0x3f496));
  clear_bit3_and_halt(0xfff8);
  if (((IO8(0x3f284) & 1) != 0) && ((IO8(0x3f284) & 2) == 0)) {
    IO8(0xac) = 10;
    write_masked_field_and_call_two_routines(0xd,IO16(0x3c00e) | 0x10);
  }
  FUN_000d5642(IO8(0x3f497));
  IO8(0x3cf03) = IO8(0x3cf03) & 0xfe;
  IO16(0x7a) = 0x8223;
  IO16(0x78) = 0x1004;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 & 0x7f;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  IO16(0x3cf0a) = IO16(0x3f2ae);
  clear_bit3_and_halt(IO16(0x3f2ae));
  bVar1 = IO8(0x5);
  if ((bVar1 & 0x80) == 0) {
    IO8(0x3cf03) = IO8(0x3cf03) | 1;
  }
  iVar3 = poll_flag_and_return_bits();
  if (iVar3 != 0) {
    IO8(0x3cf03) = IO8(0x3cf03) | 1;
  }
  clear_bit_and_dispatch_state();
  if (((IO8(0x3cf03) & 1) != 0) && (uVar2 = IO16(0x7e), 0xf0 < uVar2)) {
    iVar3 = 0xe;
  }
  return iVar3;
}
