/* @k10d build_object_from_param_fields @ 0x1047e9c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a cls_105aaf78 object, populates it with fields from param_1, and returns a
 *   computed value.
 * summary:
 *   The function allocates a cls_105aaf78 object on the stack and initializes it via
 *   fat16_bpb_new. It then calls a series of virtual methods (slots 2 through 12) to set
 *   various properties using data extracted from the param_1 structure at specific offsets.
 *   Finally, it calls call_virtual_slot_6_and_helper with param_1 and a field from
 *   param_1[5], deletes the temporary object, and returns the result of
 *   call_virtual_slot_6_and_helper.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat16_bpb.h"

uint32_t build_object_from_param_fields(int *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  cls_105aaf78 cStack_10;
  
  fat16_bpb_new((Fat16Bpb *)(uintptr_t)(&cStack_10), (uint8_t *)(uintptr_t)(param_2));
  fat16_bpb_init_defaults((Fat16Bpb *)(uintptr_t)(&cStack_10));
  FUN_1047f5e4((int *)(&cStack_10), (uint32_t)(0x200));
  FUN_1047f5f4((int *)(&cStack_10), (uint8_t)(*(uint8_t *)(param_1 + 7)));
  FUN_1047f5fc((int *)(&cStack_10), (uint32_t)(*(uint16_t *)((int)param_1 + 0x1e)));
  FUN_1047f60c((int *)(&cStack_10), (uint8_t)(*(uint8_t *)(param_1 + 8)));
  FUN_1047f614((int *)(&cStack_10), (uint32_t)(*(uint16_t *)((int)param_1 + 0x22)));
  FUN_1047f624((int *)(&cStack_10), (uint)(param_1[6]));
  fat_bpb_set_fatsz16((Fat16Bpb *)(uintptr_t)((int *)(&cStack_10)), (uint32_t)(param_1[9] & 0xffff));
  fat_bpb_set_sec_per_trk((Fat16Bpb *)(uintptr_t)((int *)(&cStack_10)), (uint32_t)(*(uint16_t *)(param_1 + 4)));
  fat_bpb_set_num_heads((Fat16Bpb *)(uintptr_t)((int *)(&cStack_10)), (uint32_t)(*(uint16_t *)((int)param_1 + 0x12)));
  fat_bpb_set_hidden_sec((Fat16Bpb *)(uintptr_t)((int *)(&cStack_10)), (uint32_t)(param_1[5]));
  fat16_bpb_set_fs_type((Fat16Bpb *)(uintptr_t)(&cStack_10), *(uint16_t *)(param_1 + 10));
  uVar1 = call_virtual_slot_6_and_helper(param_1,param_1[5],1,param_2);
  fat16_bpb_delete((Fat16Bpb *)(uintptr_t)(&cStack_10), 2);
  return uVar1;
}
