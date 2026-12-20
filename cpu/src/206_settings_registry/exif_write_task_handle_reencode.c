/* @k10d exif_write_task_handle_reencode @ 0x104a2f5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_write_task_handle_reencode(int param_1)

{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t *puVar4;
  
  puVar4 = (uint32_t *)**(uint32_t **)(*(int *)(param_1 + 0x54) + 0xc);
  uVar3 = *puVar4;
  piVar1 = (int *)exif_write_task_get_packer(param_1,uVar3);
  *piVar1 = param_1 + 4;
  iVar2 = exif_write_task_get_packer(param_1,uVar3);
  iVar2 = (((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[6].fn)
                    (iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[6].adj,puVar4);
  if (iVar2 == 0) {
    if (*(char *)(param_1 + 0x50) == '\0') {
      *(uint8_t *)(puVar4[1] + 0x18) = 1;
      *(uint32_t *)(param_1 + 0x40) = 1;
    }
    else {
      *(uint32_t *)(param_1 + 0x40) = 2;
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x40) = 0;
  }
  return;
}
