/* @k10d compute_exposure_time_value @ 0x104a4b68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_exposure_time(int param_1,int param_2)

{
  uint32_t uVar1;
  char cVar5;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar6;
  int iVar7;
  int *piVar8;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_34[3];
    uint8_t pad_0_[28];
    ushort auStack_c[2];
  } frame_;
  piVar8 = (int *)frame_.auStack_34;
  uVar6 = 0;
  iVar7 = **(int **)(param_1 + 0x10);
  cVar5 = (((vtbl_entry*)(iVar7))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar7))[2].adj,0);
  if ((cVar5 == '\t') || (cVar5 == '\f')) {
    uVar6 = *(int *)(*(int *)(param_1 + 0x58) + 0x508) * 100;
    if (0xa7c4 < uVar6) {
      uVar6 = 0xffffffff;
    }
  }
  else if ((cVar5 == '\x10') || (cVar5 == '\x11')) {
    uVar6 = 0x22b;
  }
  else {
    frame_.auStack_c[0] = 0;
    frame_.auStack_c[1] = 0;
    uVar1 = *(uint32_t *)(param_1 + 0x50);
    iVar7 = **(int **)(param_1 + 0x14);
    uVar2 = (((vtbl_entry*)(iVar7))[2].fn)
                      ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar7))[2].adj,0);
    uVar3 = exif_mn_tag_filler_is_manual_mode(param_1);
    iVar7 = **(int **)(param_1 + 0x14);
    uVar4 = (((vtbl_entry*)(iVar7))[2].fn)
                      ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar7))[2].adj,5);
    iVar7 = *(int *)(param_1 + 0x1c);
    *piVar8 = (int)&frame_.auStack_c[0];
    piVar8[1] = (int)&frame_.auStack_c[1];
    piVar8[2] = iVar7;
    validate_and_lookup_pair(uVar1,uVar2 & 0xff,uVar3,uVar4 & 0xff,(uint16_t *)*piVar8,(uint16_t *)piVar8[1]
                 ,(int *)piVar8[2]);
    if (frame_.auStack_c[1] != 0) {
      uVar6 = (int)((uint)frame_.auStack_c[0] * 100000) / (int)(uint)frame_.auStack_c[1];
    }
  }
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,uVar6);
  return;
}
