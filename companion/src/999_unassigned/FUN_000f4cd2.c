/* @k10d FUN_000f4cd2 @ 0x000f4cd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000f4cd2(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 2) {
    if (IO8(0x3c3ac) == '\0') {
      return 0x24;
    }
    return 0x35;
  }
  if (((BITS8(0x3c58b).b0 == 0)) || (IO8(0x3c564) != 0x80)) {
LAB_000f4d28:
    if (param_1 == 1) {
      if ((BITS8(0x3c58b).b0 == 0)) {
        if (((BITS8(0x3c4de).b1 == 0)) || ((BITS8(0x3c4d0).b5 == 0))) {
          uVar1 = compute_clamped_index_000f4db6(IO8(0x3c47d));
        }
        else {
          uVar1 = compute_clamped_index_000f4db6(IO8(0x3c496));
        }
      }
      else {
        uVar1 = compute_clamped_index_000f4db6(IO8(0x3c564));
      }
    }
    else {
LAB_000f4d56:
      uVar1 = compute_clamped_index_000f4db6(IO8(0x3c564));
    }
    if ((((((BITS8(0x3c580).b3 != 0)) || ((IO8(0x3c581) & 4) != 0)) || ((IO8(0x3c581) & 8) != 0)) ||
        (((IO8(0x3c581) & 2) != 0 || ((IO8(0x3c581) & 1) != 0)))) && ((BITS8(0x3c028).b1 == 0))) {
      if (IO8(0x3c3ac) == '\0') {
        uVar1 = 0x24;
      }
      else {
        uVar1 = 0x35;
      }
    }
  }
  else {
    if (param_1 != 0) {
      if (param_1 != 1) goto LAB_000f4d56;
      if (IO8(0x3c47d) < 0x80) goto LAB_000f4d28;
    }
    if (IO8(0x3c3ac) == '\0') {
      uVar1 = 0x25;
    }
    else {
      uVar1 = 0x36;
    }
  }
  return uVar1;
}
