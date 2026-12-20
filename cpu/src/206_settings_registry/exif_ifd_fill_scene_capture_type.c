/* @k10d exif_ifd_fill_scene_capture_type @ 0x104a24a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_body_status.h"
#include "cpucom_ae_info.h"

void exif_ifd_fill_scene_capture_type(int param_1,int param_2)

{
  int iVar1;
  uint16_t uVar2;
  
  /* stock passes the member's VALUE: ld @(0xc,r9),r4 / ld @(0x14,r9),r4 in each call's delay slot */
  iVar1 = cpucom_body_status_get_mode((CpucomBodyStatus *)(uintptr_t)((int *)*(int *)(param_1 + 0xc)));
  if (((iVar1 == 0) || (iVar1 == 1)) || (uVar2 = 0, iVar1 == 2)) {
    iVar1 = cpucom_ae_get_aeb_xvd((CpucomAeInfo *)((int *)*(int *)(param_1 + 0x14)));
    if (iVar1 == 5) {
      uVar2 = 2;
    }
    else if (iVar1 == 6) {
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
      if (iVar1 == 9) {
        uVar2 = 3;
      }
    }
  }
  write_word_to_dynamic_array(param_2,0,uVar2);
  return;
}
