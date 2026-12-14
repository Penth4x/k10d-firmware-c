/* @k10d toggle_bit3_and_call_helpers @ 0x000f273a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Clears bit 3 of bRam00000000, calls four helper functions with fixed and passed
 *   arguments, then sets bit 3 again.
 * summary:
 *   Saves DAT_00000420, calls FUN_000f3046(0xc0), clears bit 3 of bRam00000000, calls
 *   write_two_bytes_to_mmio(3, param_1), sets bit 3 of bRam00000000, calls
 *   wait_and_write_byte_000f2912(0) and configure_two_parameter_state(1,1), restores
 *   DAT_00000420, and returns the result of wait_and_write_byte_000f2912. The bit-3
 *   clear/set pattern suggests a critical section or interrupt disable/enable around the
 *   helper calls, but the specific meaning of bRam00000000 is not established.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t toggle_bit3_and_call_helpers(uint16_t param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined4 uStack_20;
  uStack_20 = companion_read_ps();
  __DI();
  uVar2 = IO8(0x420);
  FUN_000f3046(0xc0);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  write_two_bytes_to_mmio(3,param_1);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 8;
  uVar3 = wait_and_write_byte_000f2912(0);
  configure_two_parameter_state(1,1);
  IO8(0x420) = uVar2;
  companion_write_ps(uStack_20);
  return uVar3;
}
