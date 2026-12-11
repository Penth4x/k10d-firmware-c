/* @k10d dispatch_event_to_subscribers @ 0x104a8850
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Iterates a list of subscriber objects and invokes their virtual handlers with a
 *   computed event payload.
 * summary:
 *   The function calculates a size or offset from fields in param_1 and invokes a virtual
 *   method on param_2 (slot at offset 0x1c) to initialize or notify. It then loops through
 *   an array of pointers (from param_1+4 to param_1+8), calling virtual methods on each
 *   element (and optionally on param_3) with an incrementing offset. Finally, it calls
 *   another virtual method on param_2 (slot at 0x24) with a value derived from param_1+0x2c
 *   and checks the result of a virtual call on param_2 (slot at 0x4c) to return a boolean
 *   status. The structure strongly resembles a C++ event dispatch or observer pattern
 *   implementation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool dispatch_event_to_subscribers(int param_1,int *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uintptr_t sp;
  /* stock frame offsets 0x10..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_10;
    uint8_t pad_0_[2];
    uint16_t uStack_a;
  } frame_;
  iVar1 = *(int *)(param_1 + 8) - *(int *)(param_1 + 4);
  frame_.uStack_a = (uint16_t)((int)(((uint)(iVar1 >> 1) >> 0x1e) + iVar1) >> 2);
  (((vtbl_entry*)(*param_2))[3].fn)
            ((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,&frame_.uStack_a,1,
             *(uint32_t *)(param_1 + 0x28));
  iVar4 = *(int *)(param_1 + 0x28) + 2;
  iVar1 = compute_scaled_interval(param_1);
  iVar1 = iVar1 + iVar4;
  piVar3 = *(int **)(param_1 + 4);
  if (piVar3 != *(int **)(param_1 + 8)) {
    do {
      iVar2 = *piVar3;
      if (param_3 != 0) {
        (((vtbl_entry*)(*(int *)(param_3 + 4)))[5].fn)
                  (((vtbl_entry*)(*(int *)(param_3 + 4)))[5].adj + param_3,iVar2,
                   *(uint32_t *)(param_1 + 0x20),*(uint32_t *)(param_1 + 0x24));
      }
      (((vtbl_entry*)(*(int *)(iVar2 + 0x10)))[3].fn)
                (((vtbl_entry*)(*(int *)(iVar2 + 0x10)))[3].adj + iVar2,param_2,iVar4);
      piVar3 = piVar3 + 1;
      iVar4 = iVar4 + 0xc;
    } while (piVar3 != *(int **)(param_1 + 8));
  }
  if (*(int *)(param_1 + 0x2c) == 0) {
    frame_.uStack_10 = 0;
  }
  else {
    frame_.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x2c) + 0x28);
  }
  (((vtbl_entry*)(*param_2))[4].fn)((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,&frame_.uStack_10,1,iVar1)
  ;
  iVar1 = (((vtbl_entry*)(*param_2))[9].fn)((int)((vtbl_entry*)(*param_2))[9].adj + (int)param_2);
  return iVar1 == 0;
}
