/* @k10d compute_and_apply_state_params @ 0x000f4744
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a state index from flags, looks up two parameter sets, and passes them to an
 *   apply routine.
 * summary:
 *   The function clears bit 2 of DAT_0003c4d0 and sets bit 4 of DAT_0003c4b6. It determines
 *   an index (uVar1) based on the state of DAT_0003c126 and DAT_0003c4d4. It calls either
 *   select_status_code_by_param or dispatch_state_update_by_param to get an offset (iVar2).
 *   Using this offset, it indexes into three different lookup tables to extract two 4-bit
 *   indices (uVar3, uVar4). Finally, it calls or_bytes_into_four_globals_000f6a7a twice
 *   with 4-byte values retrieved from arrays at these indices.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void compute_and_apply_state_params(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  IO8(0x3c4d0) = IO8(0x3c4d0) & 0xfb;
  if (IO16(0x3c126) == 0) {
    iVar1 = 4;
  }
  else if ((IO8(0x3c4d4) & 0x40) == 0) {
    if ((IO16(0x3c126) & 1) == 0) {
      if ((IO8(0x3c4d4) & 0x20) == 0) {
        if (((IO16(0x3c126) & 8) == 0) && ((IO16(0x3c126) & 4) == 0)) {
          iVar1 = 4;
        }
        else {
          iVar1 = 0;
          if ((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\a')) {
            iVar1 = 1;
          }
          else if ((((IO8(0x3c440) == '\x02') || (IO8(0x3c440) == '\x04')) &&
                   (iVar1 = 1, (IO8(0x3c580) & 0x80) != 0)) && ((IO8(0x3c030) & 1) == 0)) {
            iVar1 = 0;
          }
        }
      }
      else {
        iVar1 = 3;
      }
    }
    else {
      iVar1 = 4;
    }
  }
  else {
    iVar1 = 2;
  }
  IO8(0x3c4b6) = IO8(0x3c4b6) | 0x10;
  if ((IO8(0x3c022) & 1) == 0) {
    IO8(0x3c4d4) = IO8(0x3c4d4) & 0x6f;
    iVar1 = select_status_code_by_param(__frv_reg_unset(4));
  }
  else {
    IO8(0x3c4d4) = IO8(0x3c4d4) & 0x6f;
    iVar1 = dispatch_state_update_by_param(iVar1);
  }
  if ((IO8(0x3c4d4) & 0x10) == 0) {
    if ((IO8(0x3c3ac) == '\0') || ((IO8(0x3c4d0) & 4) != 0)) {
      uVar2 = (byte)((uint8_t *)&DAT_000fa7f4)[iVar1] & 0xf;
      uVar3 = (uint)((byte)((uint8_t *)&DAT_000fa7f4)[iVar1] >> 4);
      if (iVar1 < 0xe) {
        IO8(0x3c4ba) = IO8(0x3c4ba) | 0x40;
      }
    }
    else {
      uVar2 = (byte)((uint8_t *)&DAT_000fa811)[iVar1] & 0xf;
      uVar3 = (uint)((byte)((uint8_t *)&DAT_000fa811)[iVar1] >> 4);
      if (iVar1 < 0x14) {
        IO8(0x3c4ba) = IO8(0x3c4ba) | 0x40;
      }
    }
  }
  else {
    uVar2 = (byte)((uint8_t *)&DAT_000fa7c0)[iVar1] & 0xf;
    uVar3 = (uint)((byte)((uint8_t *)&DAT_000fa7c0)[iVar1] >> 4);
    if (iVar1 != 0x33) {
      IO8(0x3c4ba) = IO8(0x3c4ba) | 0x40;
    }
  }
  or_bytes_into_four_globals_000f6a7a(((uint8_t *)&DAT_000faa1a)[uVar2],((uint8_t *)&DAT_000faa27)[uVar2],((uint8_t *)&DAT_000faa34)[uVar2],
               ((uint8_t *)&DAT_000faa41)[uVar2]);
  or_bytes_into_four_globals_000f6a7a(((uint8_t *)&DAT_000faa4e)[uVar3],((uint8_t *)&DAT_000faa5b)[uVar3],((uint8_t *)&DAT_000faa68)[uVar3],
               ((uint8_t *)&DAT_000faa75)[uVar3]);
  return;
}
