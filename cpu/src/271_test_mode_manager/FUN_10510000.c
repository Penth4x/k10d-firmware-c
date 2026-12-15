/* @k10d FUN_10510000 @ 0x10510000
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 738 bytes)
 * unit: 271_test_mode_manager (address-natural: after fill_descriptor_with_scaled_values 0x1050fd9e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10510000(void)

{
  int iVar1;
  int caller_r8;
  int r12_in;
  int r13_in;
  int caller_r14;
  
  iVar1 = (uint)*(ushort *)(caller_r14 + -0x20) * (uint)*(ushort *)(r12_in + 0x2170);
  *(short *)(caller_r14 + -0x20) = (short)(((uint)(iVar1 >> 7) >> 0x18) + iVar1 >> 8);
  iVar1 = (uint)*(ushort *)(caller_r14 + -0x1e) *
          (uint)*(ushort *)(*(int *)(r13_in + caller_r8) + 0x2172);
  *(short *)(caller_r14 + -0x1e) = (short)(((uint)(iVar1 >> 7) >> 0x18) + iVar1 >> 8);
  iVar1 = (uint)*(ushort *)(caller_r14 + -0x1c) *
          (uint)*(ushort *)(*(int *)(caller_r8 + 0x7f8) + 0x2174);
  *(short *)(caller_r14 + -0x1c) = (short)(((uint)(iVar1 >> 7) >> 0x18) + iVar1 >> 8);
  iVar1 = (uint)*(ushort *)(caller_r14 + -0x1a) *
          (uint)*(ushort *)(*(int *)(caller_r8 + 0x7f8) + 0x2176);
  *(short *)(caller_r14 + -0x1a) = (short)(((uint)(iVar1 >> 7) >> 0x18) + iVar1 >> 8);
  iVar1 = (uint)*(ushort *)(caller_r14 + -0x18) *
          (uint)*(ushort *)(*(int *)(caller_r8 + 0x7f8) + 0x2170);
  *(short *)(caller_r14 + -0x18) = (short)(((uint)(iVar1 >> 7) >> 0x18) + iVar1 >> 8);
  iVar1 = (uint)*(ushort *)(caller_r14 + -0x16) *
          (uint)*(ushort *)(*(int *)(caller_r8 + 0x7f8) + 0x2172);
  *(short *)(caller_r14 + -0x16) = (short)(((uint)(iVar1 >> 7) >> 0x18) + iVar1 >> 8);
  iVar1 = (uint)*(ushort *)(caller_r14 + -0x14) *
          (uint)*(ushort *)(*(int *)(caller_r8 + 0x7f8) + 0x2174);
  *(short *)(caller_r14 + -0x14) = (short)(((uint)(iVar1 >> 7) >> 0x18) + iVar1 >> 8);
  iVar1 = (uint)*(ushort *)(caller_r14 + -0x12) *
          (uint)*(ushort *)(*(int *)(caller_r8 + 0x7f8) + 0x2176);
  *(short *)(caller_r14 + -0x12) = (short)(((uint)(iVar1 >> 7) >> 0x18) + iVar1 >> 8);
  *(uint16_t *)(*(int *)(caller_r8 + 0x7f4) + 0x24) = *(uint16_t *)(caller_r14 + -0x20);
  *(uint16_t *)(*(int *)(caller_r8 + 0x7f4) + 0x26) = *(uint16_t *)(caller_r14 + -0x1e);
  *(uint16_t *)(*(int *)(caller_r8 + 0x7f4) + 0x28) = *(uint16_t *)(caller_r14 + -0x1c);
  *(uint16_t *)(*(int *)(caller_r8 + 0x7f4) + 0x2a) = *(uint16_t *)(caller_r14 + -0x1a);
  *(uint16_t *)(*(int *)(caller_r8 + 0x7f4) + 0x2c) = *(uint16_t *)(caller_r14 + -0x18);
  *(uint16_t *)(*(int *)(caller_r8 + 0x7f4) + 0x2e) = *(uint16_t *)(caller_r14 + -0x16);
  *(uint16_t *)(*(int *)(caller_r8 + 0x7f4) + 0x30) = *(uint16_t *)(caller_r14 + -0x14);
  *(uint16_t *)(*(int *)(caller_r8 + 0x7f4) + 0x32) = *(uint16_t *)(caller_r14 + -0x12);
  return;
}
