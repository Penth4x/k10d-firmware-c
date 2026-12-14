/* @k10d check_three_byte_pair_conditions @ 0x104993e2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Reads a 12-byte buffer via a virtual call and validates three specific byte pairs
 *   against constants.
 * summary:
 *   The function invokes a virtual method at offset 0x24 on an object pointed to by param_1
 *   to fill a 12-byte stack buffer. It then checks if the first two bytes are 0xff and
 *   0xd8, the next two are 0xff and 0xe1, and the following two are 0x00. It also calls an
 *   unknown function compare_byte_arrays with a pointer to 0x105b5abe. Returns 1 if all
 *   conditions are met and the callee returns 0, otherwise 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t check_three_byte_pair_conditions(int param_1)

{
  struct {
    char cStack_14;
    char cStack_13;
    char cStack_12;
    char cStack_11;
    char cStack_10;
    char cStack_f;
    uint8_t auStack_e[6];   /* stock S0-0x14..S0-0x8 is one 0xc-byte read: FF D8 FF E1 len "Exif\0\0" */
  } _cfg_14;
  bool bVar1;
  bool bVar2;
  bool bVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  int iVar6;
  uintptr_t sp;
  
  uVar5 = 0;
  uVar4 = *(uint32_t *)**(uint32_t **)(param_1 + 4);
  iVar6 = **(int **)(param_1 + 8);
  (((vtbl_entry*)(iVar6))[6].fn)((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar6))[6].adj,uVar4,0,0)
  ;
  iVar6 = **(int **)(param_1 + 8);
  iVar6 = (((vtbl_entry*)(iVar6))[4].fn)
                    ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar6))[4].adj,uVar4,&_cfg_14.cStack_14,
                     0xc);
  if (iVar6 != 0) {
    bVar1 = true;
    bVar2 = true;
    bVar3 = true;
    if ((_cfg_14.cStack_14 != 0xff) || (_cfg_14.cStack_13 != 0xd8)) {
      bVar1 = false;
    }
    if ((_cfg_14.cStack_12 != 0xff) || (_cfg_14.cStack_11 != 0xe1)) {
      bVar2 = false;
    }
    if ((_cfg_14.cStack_10 == '\0') && (_cfg_14.cStack_f == '\0')) {
      bVar3 = false;
    }
    iVar6 = compare_byte_arrays(_cfg_14.auStack_e,(void *)0x105b5abe/*ROM*/,6);
    if ((((!bVar1) || (!bVar2)) || (!bVar3)) || (uVar5 = 1, iVar6 != 0)) {
      uVar5 = 0;
    }
  }
  return uVar5;
}
