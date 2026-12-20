/* @k10d iterate_and_dispatch_list_items @ 0x104768f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cluster_map.h"

uint32_t iterate_and_dispatch_list_items(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = FUN_10476d2e((int)(*(uint32_t *)(param_1 + 0xc)));
  (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[4].fn)
            (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[4].adj + param_2);
  uVar4 = iVar1;
  do {
    piVar2 = (int *)read_field_at_offset_c(*(int *)(param_1 + 0xc),uVar4);
    iVar3 = (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj);
    if (iVar3 == 0) {
      cluster_map_set((ClusterMap *)(uintptr_t)((int *)(param_2)), (int)(uVar4), (uint8_t)(1));
    }
    uVar4 = lookup_value_by_key(*(uint32_t *)(param_1 + 0xc),uVar4);
  } while (uVar4 != (uint)iVar1);
  return 1;
}
