/* @k10d exif_ifd_fill_exposure_mode @ 0x104a2324
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_ifd_fill_exposure_mode(int param_1,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  int iVar3;
  int aiStack_10 [2];
  
  iVar3 = **(int **)(param_1 + 0xc);
  iVar3 = (((vtbl_entry*)(iVar3))[3].fn)
                    ((int)*(int **)(param_1 + 0xc) + (int)((vtbl_entry*)(iVar3))[3].adj,0xf);
  if (iVar3 == 0) {
    exif_ifd_calc_sv_apex(param_1,aiStack_10);
    if ((aiStack_10[0] == 0) &&
       (iVar3 = **(int **)(param_1 + 0xc),
       iVar3 = (((vtbl_entry*)(iVar3))[3].fn)
                         ((int)*(int **)(param_1 + 0xc) + (int)((vtbl_entry*)(iVar3))[3].adj,0x10),
       iVar3 == 0)) {
      uVar1 = exif_ifd_get_capture_mode(param_1);
      switch(uVar1) {
      case 8:
      case 9:
      case 0xb:
      case 0xc:
      case 0x10:
      case 0x11:
        uVar2 = 1;
        break;
      default:
        uVar2 = 0;
      }
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 2;
  }
  write_word_to_dynamic_array(param_2,0,uVar2);
  return;
}
