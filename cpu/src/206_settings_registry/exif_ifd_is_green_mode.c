/* @k10d exif_ifd_is_green_mode @ 0x104a28e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool exif_ifd_is_green_mode(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0xc);
  iVar1 = (((vtbl_entry*)(iVar1))[3].fn)
                    ((int)*(int **)(param_1 + 0xc) + (int)((vtbl_entry*)(iVar1))[3].adj,3);
  return iVar1 != 0;
}
