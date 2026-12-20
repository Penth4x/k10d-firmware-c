/* @k10d dispatch_virtual_method_sequence_10478f3a @ 0x10478f3a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a sequence of virtual methods on an object pointer stored in a struct, passing
 *   a string parameter and a computed offset.
 * summary:
 *   The function accesses a pointer at offset 0x14 of param_1 and calls two helper
 *   functions (sdfs_locked_remove, sdfs_locked_mkdir) with fields
 *   from param_1. It then performs a virtual call via the vtable at offset 0x2c. If
 *   successful, it calculates a this-adjustment from offset 0x40, calls count_string_bytes
 *   on param_2, and performs another virtual call via offset 0x44. Finally, it calls a
 *   third virtual method via offset 0x34 and returns the result of the second virtual call,
 *   or calls check_and_cleanup_on_success and returns 0 on failure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_locked.h"

int dispatch_virtual_method_sequence_10478f3a(int param_1,char *param_2)

{
  short sVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint32_t uStack_c;
  
  uStack_c = 0;
  sdfs_locked_remove((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 0x14)), *(void **)(param_1 + 0xc));
  sdfs_locked_mkdir((SdFsLocked *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint32_t *)(param_1 + 8));
  iVar4 = **(int **)(param_1 + 0x14);
  iVar4 = (((vtbl_entry*)(iVar4))[5].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar4))[5].adj,
                     *(uint32_t *)(param_1 + 0xc),0,&uStack_c);
  if (iVar4 != 0) {
    piVar3 = *(int **)(param_1 + 0x14);
    iVar2 = *piVar3;
    sVar1 = *(short *)(iVar2 + 0x40);
    iVar4 = count_string_bytes(param_2);
    iVar4 = (((vtbl_entry*)(iVar2))[8].fn)((int)piVar3 + (int)sVar1,uStack_c,param_2,iVar4);
    iVar2 = **(int **)(param_1 + 0x14);
    (((vtbl_entry*)(iVar2))[6].fn)
              ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar2))[6].adj,uStack_c);
    if (iVar4 != 0) {
      return iVar4;
    }
  }
  check_and_cleanup_on_success(param_1);
  return 0;
}
