/* @k10d FUN_000d0eea @ 0x000d0eea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d0eea(void)

{
  int iVar1;
  uint uVar2;
  
  IO8(0x3ce67) = '\0';
  if ((BITS8(0x3ce62).b2 != 0)) {
    BITS8(0x3ce62).b2 = 0;
    if ((BITS8(0x3c198).b1 == 0)) {
      iVar1 = ((uint)IO8(0x3f50b) - (uint)IO8(0x3c19a)) + -1;
      if (iVar1 < 0) {
        iVar1 = 0;
      }
      uVar2 = unsigned_divide(iVar1,5);
      if (((IO8(0x3f4b2) & 0xf) != 0) && (uVar2 < IO8(0x3f4b2) >> 4)) {
        iVar1 = unsigned_divide(__frv_reg_unset(4), __frv_reg_unset(5));
        uVar2 = (iVar1 + 1) * (uint)IO8(0x3f4b3);
        if (uVar2 < (uint)(IO8(0x3f2dd) + 8)) {
          IO8(0x3ce67) = (signed char)uVar2;
        }
      }
      if (IO8(0x3ce67) == '\0') {
        BITS8(0x3ce01).b7 = 0;
      }
    }
    if (((BITS8(0x3c036).b0 == 0)) && ((IO8(0x3c198) & 1) == 0)) {
      set_bit1_of_dat_0003ce62(0);
    }
  }
  IO8(0x3ce62) = IO8(0x3ce62) & 0xfe;
  return;
}
