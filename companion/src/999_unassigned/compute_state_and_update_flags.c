/* @k10d compute_state_and_update_flags @ 0x000f42e4
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes a state value from global flags and updates associated status bits and
 *   counters.
 * summary:
 *   The function reads several global flag variables (DAT_0003c412, DAT_0003c4d7,
 *   DAT_0003c036) to determine a state value stored in DAT_0003c440. It updates status bits
 *   in DAT_0003c4de and DAT_0003c4df based on the computed state and other conditions.
 *   Depending on the final state value, it calls one of three sub-functions
 *   (select_and_store_mode_value, update_state_flag_based_on_mode_000f4694,
 *   update_state_flag_based_on_mode_000f46f2) and sets additional flags in DAT_0003c4db.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void compute_state_and_update_flags(void)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  
  bVar1 = false;
  bVar2 = false;
  if ((IO8(0x3c412) & 2) == 0) {
    if (((IO8(0x3c4d7) & 0x10) == 0) && ((IO8(0x3c4d7) & 0x20) != 0)) {
      if ((IO8(0x3c036) & 0x1f) >> 1 == 9) {
        uVar3 = (uint)IO8(0x3c441);
        if ((IO8(0x3c4d7) & 4) == 0) {
          IO8(0x3c4de) = IO8(0x3c4de) & 0xfe;
        }
        else {
          IO8(0x3c4de) = IO8(0x3c4de) | 1;
        }
        if ((IO8(0x3c4d7) & 8) == 0) {
          IO8(0x3c4df) = IO8(0x3c4df) & 0xf7;
        }
        else {
          IO8(0x3c4df) = IO8(0x3c4df) | 8;
        }
      }
      else {
        uVar3 = (uint)(byte)((uint8_t *)&DAT_000fc890)[(IO8(0x3c036) & 0x1f) >> 1];
        if ((IO8(0x3c129) & 1) != 0) {
          uVar3 = uVar3 + 9;
        }
      }
    }
    else {
      uVar3 = (uint)IO8(0x3c441);
      if (((IO8(0x3c129) & 1) == 0) || (8 < uVar3)) {
        if (((IO8(0x3c129) & 1) == 0) && (8 < uVar3)) {
          uVar3 = uVar3 - 9;
        }
      }
      else {
        uVar3 = uVar3 + 9;
      }
      if ((uVar3 == 4) || (uVar3 == 5)) {
        uVar3 = 0;
      }
      if ((IO8(0x3c4d7) & 4) == 0) {
        IO8(0x3c4de) = IO8(0x3c4de) & 0xfe;
      }
      else {
        IO8(0x3c4de) = IO8(0x3c4de) | 1;
      }
      if ((IO8(0x3c4d7) & 8) == 0) {
        IO8(0x3c4df) = IO8(0x3c4df) & 0xf7;
      }
      else {
        IO8(0x3c4df) = IO8(0x3c4df) | 8;
      }
    }
  }
  else {
    if ((IO8(0x3c129) & 1) == 0) {
      uVar3 = (uint)(byte)((uint8_t *)&DAT_000fc86c)[IO8(0x3c442)];
      if ((IO8(0x3c442) == 9) || (IO8(0x3c442) == 0xc)) {
        bVar1 = true;
      }
      else if ((IO8(0x3c442) == 0x10) || (IO8(0x3c442) == 0x11)) {
        bVar2 = true;
      }
    }
    else {
      uVar3 = (uint)(byte)((uint8_t *)&DAT_000fc87e)[IO8(0x3c442)];
      if ((IO8(0x3c442) == 9) || (IO8(0x3c442) == 0xc)) {
        bVar1 = true;
      }
      else if ((IO8(0x3c442) == 0x10) || (IO8(0x3c442) == 0x11)) {
        bVar2 = true;
      }
    }
    IO8(0x3c412) = IO8(0x3c412) & 0xfd;
  }
  IO8(0x3c440) = (byte)uVar3;
  if ((((uVar3 == 0) && (IO8(0x3c3bd) != '\0')) && (IO8(0x3c3bd) != '\x04')) ||
     ((uVar3 == 1 || (uVar3 != 0)))) {
    if ((IO8(0x3c393) & 0x10) == 0) {
      if (IO8(0x3c498) != '\0') {
        IO8(0x3c4df) = IO8(0x3c4df) | 2;
      }
      if (IO8(0x3c499) != '\0') {
        IO8(0x3c4df) = IO8(0x3c4df) | 4;
      }
    }
    if ((IO8(0x3c440) == 0) && ((IO8(0x3c4d2) & 2) != 0)) {
      IO8(0x3c49a) = 0;
    }
  }
  else {
    if (((((IO8(0x3c036) & 0x80) != 0) && ((IO8(0x3c000) & 0x80) != 0)) &&
        ((IO8(0x3c035) & 0x10) != 0)) && ((IO8(0x3c3bd) == '\0' || (IO8(0x3c3bd) == '\x04')))) {
      if (IO8(0x3c498) != '\0') {
        IO8(0x3c4df) = IO8(0x3c4df) | 2;
      }
      if (IO8(0x3c499) != '\0') {
        IO8(0x3c4df) = IO8(0x3c4df) | 4;
      }
    }
    if (((IO8(0x3c441) == 0) || (IO8(0x3c441) == 4)) || (IO8(0x3c441) == 5)) {
      IO8(0x3c440) = IO8(0x3c441);
    }
    if (IO8(0x3c440) == 0) {
      select_and_store_mode_value();
    }
    else if (IO8(0x3c440) == 5) {
      update_state_flag_based_on_mode_000f4694();
    }
    else if (IO8(0x3c440) == 4) {
      update_state_flag_based_on_mode_000f46f2();
    }
  }
  IO8(0x3c444) = IO8(0x3c3bc);
  switch(IO8(0x3c440)) {
  case 0:
    IO8(0x3c4de) = IO8(0x3c4de) | 4;
    break;
  case 1:
    IO8(0x3c444) = '\0';
    IO8(0x3c4df) = IO8(0x3c4df) | 0x10;
    IO8(0x3c4de) = IO8(0x3c4de) | 100;
    break;
  case 6:
    IO8(0x3c4de) = IO8(0x3c4de) | 4;
    if ((IO8(0x3c4d2) & 2) != 0) {
      IO8(0x3c49a) = 0;
      IO8(0x3c4d7) = IO8(0x3c4d7) & 0x3f;
    }
    break;
  case 7:
    IO8(0x3c4de) = IO8(0x3c4de) | 2;
    break;
  case 8:
  case 0x11:
    if (((IO8(0x3c036) & 0x1f) >> 1 == 0xe) || (bVar1)) {
      IO8(0x3c4de) = IO8(0x3c4de) | 1;
    }
    else if ((((IO8(0x3c036) & 0x1f) >> 1 == 0xc) || ((IO8(0x3c036) & 0x1f) >> 1 == 0xd)) || (bVar2)
            ) {
      IO8(0x3c4df) = IO8(0x3c4df) | 8;
    }
    IO8(0x3c4de) = IO8(0x3c4de) | 0x22;
  }
  if ((IO8(0x3c440) != IO8(0x3c441)) || (IO8(0x3c444) != IO8(0x3c445))) {
    IO8(0x3c49a) = 0;
    IO8(0x3c4d7) = IO8(0x3c4d7) & 0x3f;
  }
  IO8(0x3c4db) = IO8(0x3c4db) & 0xdf;
  if ((((IO8(0x3c440) == 3) && ((IO8(0x3c3c0) == '\x03' || (IO8(0x3c3c0) == '\x04')))) ||
      ((IO8(0x3c440) == 2 && ((IO8(0x3c3bf) == '\x03' || (IO8(0x3c3bf) == '\x04')))))) ||
     ((8 < IO8(0x3c440) &&
      (((IO8(0x3c440) < 0x11 && (IO8(0x3c3bf) == '\x03')) ||
       ((8 < IO8(0x3c440) && ((IO8(0x3c440) < 0x11 && (IO8(0x3c3bf) == '\x04')))))))))) {
    IO8(0x3c4db) = IO8(0x3c4db) | 0x20;
  }
  return;
}
