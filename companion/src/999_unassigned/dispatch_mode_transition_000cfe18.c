/* @k10d dispatch_mode_transition_000cfe18 @ 0x000cfe18
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Performs a state transition based on a mode index, calling different helper functions
 *   and updating a status flag.
 * summary:
 *   The function branches on param_1 (likely a mode or state ID). It sets bit 0 of
 *   DAT_0003ce7e for modes 4-6. It checks a bitmask at DAT_000fb020 to decide between two
 *   paths: one calling zero_fill_two_byte_array and clear_two_flag_bits_on_small_param, and
 *   another calling FUN_000cffd2, accumulate_four_sample_values, and
 *   generate_tone_ramp_values. It clears bit 0 of DAT_0003ce7e at the end of both paths.
 *   The specific hardware or subsystem context is not clear from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_mode_transition_000cfe18(int param_1,int param_2,int param_3,uint32_t param_4,uint32_t param_5)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  uVar5 = (uint)*(byte *)(param_1 + 0x3f288);
  uVar3 = param_2 - (uint)*(byte *)(param_1 + 0x3f292);
  uVar7 = uVar3 - (*(byte *)(param_1 + 0x3f29c) + uVar5);
  if (param_1 < 3) {
    uVar6 = 0x1b2;
    uVar4 = uVar7;
  }
  else {
    uVar6 = param_3 + 0x108;
    uVar4 = param_3 + 0x80;
    if (param_1 != 9) {
      param_3 = param_3 + 7;
    }
  }
  if ((3 < param_1) && (param_1 < 7)) {
    IO8(0x3ce7e) = IO8(0x3ce7e) | 1;
  }
  if ((*(uint *)(((uint8_t *)&DAT_000fb020) + param_1 * 4) & IO32(0x3cfa4)) == 0) {
    zero_fill_two_byte_array((int)(uVar5),(uint16_t *)(param_4));
    zero_fill_two_byte_array((int)(uVar5),(uint16_t *)(param_5));
    if (2 < param_1) {
      clear_two_flag_bits_on_small_param(0,uVar4);
      sVar2 = IO16(0x4a);
      while ((short)param_3 < sVar2) {
        sVar2 = IO16(0x4a);
      }
    }
    IO8(0x3ce7e) = IO8(0x3ce7e) & 0xfe;
  }
  else {
    FUN_000cffd2(param_1, __frv_reg_unset(5));
    uVar1 = IO16(0x4a);
    while (uVar6 <= uVar1) {
      uVar1 = IO16(0x4a);
    }
    accumulate_four_sample_values((ushort *)(param_4));
    uVar1 = IO16(0x4a);
    while (uVar3 <= uVar1) {
      uVar1 = IO16(0x4a);
    }
    generate_tone_ramp_values((uint)(uVar5),(ushort *)(param_4));
    clear_two_flag_bits_on_small_param(0,uVar4);
    IO8(0x3ce7e) = IO8(0x3ce7e) & 0xfe;
    if (2 < param_1) {
      uVar1 = IO16(0x4a);
      while (uVar4 <= uVar1) {
        uVar1 = IO16(0x4a);
      }
      accumulate_four_sample_values((ushort *)(param_5));
    }
    uVar1 = IO16(0x4a);
    while (uVar7 <= uVar1) {
      uVar1 = IO16(0x4a);
    }
    IO32(0x3cfcc) = IO32(0x3cfcc) + uVar5;
    generate_tone_ramp_values((uint)(uVar5),(ushort *)(param_5));
    clear_two_flag_bits_on_small_param(8,param_3);
    sVar2 = IO16(0x4a);
    while ((short)param_3 < sVar2) {
      sVar2 = IO16(0x4a);
    }
  }
  return;
}
