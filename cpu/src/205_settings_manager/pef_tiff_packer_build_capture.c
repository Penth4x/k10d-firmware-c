/* @k10d pef_tiff_packer_build_capture @ 0x104a15f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool pef_tiff_packer_build_capture(int param_1)

{
  int iVar1;
  
  call_subroutine_with_object_fields((uint32_t)param_1);
  iVar1 = *(int *)(*(int *)(param_1 + 0x20) + 8);
  iVar1 = (((vtbl_entry*)(iVar1))[5].fn)
                    (*(int *)(param_1 + 0x20) + (int)((vtbl_entry*)(iVar1))[5].adj,param_1 + 0x24,
                     *(uint32_t *)(param_1 + 4));
  if (iVar1 != 0) {
    pef_tiff_packer_copy_segments(param_1);
  }
  return iVar1 != 0;
}
