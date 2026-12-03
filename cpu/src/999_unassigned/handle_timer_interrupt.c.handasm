/* @k10d handle_timer_interrupt @ 0x1000d214
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void handle_timer_interrupt(int param_1)

{
  int iVar1;
  int iVar2;
  int caller_r14;
  
  if (param_1 != 1) {
    mask_26bit((uint)_DAT_6a003758);
    if (*(short *)(caller_r14 + 0x2c) != 0) {
      *(short *)(caller_r14 + 0x2c) = *(short *)(caller_r14 + 0x2c) + -1;
      bRam6a003aa6 = bRam6a003aa6 | 0x80;
    }
    _DAT_6a003aa4 = 0x8000;
    reschedule_raise_dicr();
    return;
  }
  iVar2 = 0;
  if (0 < DAT_10011d18/*ROM*/) {
    iVar1 = 0;
    do {
      (((vtbl_entry*)((char*)PTR_DAT_10011cb8 + iVar1))[1].fn)(1,0,0,*(uint32_t *)((char*)PTR_DAT_10011cb8 + 4));
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 0xc;
    } while (iVar2 < DAT_10011d18/*ROM*/);
  }
  __halt();
}
