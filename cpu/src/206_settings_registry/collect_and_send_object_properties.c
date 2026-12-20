/* @k10d collect_and_send_object_properties @ 0x104a4cac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Gathers several properties from two objects via virtual calls and passes them to a
 *   helper function.
 * summary:
 *   The function reads a pointer from param_1+0x14 and param_1+0x18, treating them as
 *   objects with virtual method tables. It invokes virtual slot 2 (offset 0x14) on both
 *   objects with various integer arguments (1, 0x12, 0x29, 8, 0x13) and slot 3 (offset
 *   0x1c) on the first object with argument 0x10. It also calls
 *   query_object_slot_three_104a6a48(param_1). The results are packed into a local buffer
 *   and passed, along with a value from param_1+0x50, to
 *   dispatch_rtos_call_with_conditional_args. The return value of
 *   dispatch_rtos_call_with_conditional_args is then passed to
 *   write_word_to_dynamic_array(param_2, 0, result).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void collect_and_send_object_properties(int param_1,int param_2)

{
  uint32_t uVar1;
  uint uVar2;
  uint32_t uVar3;
  uint8_t uVar5;
  uint8_t uVar6;
  uint8_t uVar7;
  uint16_t uVar4;
  uint8_t uVar8;
  int iVar9;
  int iVar10;
  uint8_t *puVar11;
  uint16_t *puVar11_h;
  uint32_t auStack_48[5];
  
  puVar11 = (uint8_t *)auStack_48;
  
  puVar11_h = (uint16_t *)auStack_48;
  uVar1 = *(uint32_t *)(param_1 + 0x50);
  iVar9 = **(int **)(param_1 + 0x14);
  uVar2 = (((vtbl_entry*)(iVar9))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar9))[2].adj,1);
  uVar3 = query_object_slot_three_104a6a48(param_1);
  iVar9 = **(int **)(param_1 + 0x14);
  iVar9 = (((vtbl_entry*)(iVar9))[3].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar9))[3].adj,0x10);
  iVar10 = **(int **)(param_1 + 0x14);
  uVar5 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar10))[2].adj,0x12);
  iVar10 = **(int **)(param_1 + 0x18);
  uVar6 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar10))[2].adj,0x29);
  iVar10 = **(int **)(param_1 + 0x18);
  uVar7 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar10))[2].adj,1);
  iVar10 = **(int **)(param_1 + 0x18);
  uVar4 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar10))[2].adj,8);
  iVar10 = **(int **)(param_1 + 0x14);
  uVar8 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar10))[2].adj,0x13);
  puVar11[3] = uVar5;
  puVar11[7] = uVar6;
  puVar11[0xb] = uVar7;
  puVar11_h[7] = uVar4;
  puVar11[0x13] = uVar8;
  uVar1 = dispatch_rtos_call_with_conditional_args(uVar1,uVar2 & 0xff,uVar3,iVar9,puVar11[3],puVar11[7],puVar11[0xb],
                       puVar11_h[7],puVar11[0x13]);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)uVar1);
  return;
}
