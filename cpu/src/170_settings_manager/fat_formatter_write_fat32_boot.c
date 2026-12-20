/* @k10d fat_formatter_write_fat32_boot @ 0x1047eaa6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary object from a source struct, populates it with fields, and
 *   validates two entries.
 * summary:
 *   Allocates a stack-based object of class cls_105aaf90 and initializes it with param_2.
 *   It then calls a series of virtual methods to copy specific byte and short fields from
 *   the source struct (param_1) into the new object. Finally, it calls
 *   fat_formatter_write_sectors twice to check specific entries (indices 5 and 11) in
 *   the source struct, returning 1 if both checks pass, and cleans up the temporary object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat32_bpb.h"
#include "fat16_bpb.h"

uint32_t fat_formatter_write_fat32_boot(int *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  cls_105aaf90 cStack_10;
  
  fat32_bpb_new((Fat32Bpb *)(uintptr_t)(&cStack_10), (uint8_t *)(uintptr_t)(param_2));
  fat32_bpb_init_defaults((Fat32Bpb *)(uintptr_t)(&cStack_10));
  fat_bpb_set_bytes_per_sec((int *)(&cStack_10), (uint32_t)(0x200));
  fat_bpb_set_sec_per_clus((int *)(&cStack_10), (uint8_t)(*(uint8_t *)(param_1 + 7)));
  fat_bpb_set_rsvd_sec_cnt((int *)(&cStack_10), (uint32_t)(*(uint16_t *)((int)param_1 + 0x1e)));
  fat_bpb_set_num_fats((int *)(&cStack_10), (uint8_t)(*(uint8_t *)(param_1 + 8)));
  fat_bpb_set_root_ent_cnt((int *)(&cStack_10), (uint32_t)(*(uint16_t *)((int)param_1 + 0x22)));
  fat_bpb_set_sec_per_trk((Fat16Bpb *)(uintptr_t)((int *)(&cStack_10)), (uint32_t)(*(uint16_t *)(param_1 + 4)));
  fat_bpb_set_num_heads((Fat16Bpb *)(uintptr_t)((int *)(&cStack_10)), (uint32_t)(*(uint16_t *)((int)param_1 + 0x12)));
  fat_bpb_set_hidden_sec((Fat16Bpb *)(uintptr_t)((int *)(&cStack_10)), (uint32_t)(param_1[5]));
  fat_bpb_set_tot_sec((int *)(&cStack_10), (uint)(param_1[6]));
  fat32_bpb_set_fatsz32((Fat32Bpb *)(uintptr_t)((int *)(&cStack_10)), (uint32_t)(param_1[9]));
  iVar1 = fat_formatter_write_sectors(param_1,param_1[5],1,param_2);
  uVar2 = 0;
  if ((iVar1 != 0) && (iVar1 = fat_formatter_write_sectors(param_1,param_1[5] + 6,1,param_2), iVar1 != 0)) {
    uVar2 = 1;
  }
  fat32_bpb_delete((Fat32Bpb *)(uintptr_t)(&cStack_10), 2);
  return uVar2;
}
