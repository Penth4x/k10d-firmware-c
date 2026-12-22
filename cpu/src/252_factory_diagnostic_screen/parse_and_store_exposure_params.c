/* @k10d parse_and_store_exposure_params @ 0x104e33ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_pair_mgr.h"
#include "calendar_date.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

/* WARNING: Instruction at (ram,0x104e345c) overlaps instruction at (ram,0x104e345a)
    */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t parse_and_store_exposure_params(cls_105c1150 *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint16_t uVar3;
  byte bVar4;
  uint32_t uVar5;
  int iVar6;
  uint8_t *puVar7;
  /* stock frame offsets 0x16c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_16c[16];
    uint8_t pad_0_[28];
    uint8_t auStack_140[255];
    char acStack_41[20];
    uint8_t auStack_2d[13];
    uint16_t auStack_20[3];
    uint8_t pad_1_[1];
    uint8_t auStack_19[17];
  } frame_;
  puVar7 = frame_.auStack_16c;
  fill_byte_array(frame_.auStack_140,0,0x100);
  (((vtbl_entry*)(param_1->field_0x18))[11].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x18))[11].adj,frame_.auStack_140);
  uVar1 = (int)frame_.acStack_41 + 1;
  sd_file_info_new((SdFileInfo *)(uintptr_t)((cls_105ab468 *)uVar1));
  iVar2 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)((char*)(param_1) ->field_0x8), frame_.auStack_140, (void *)uVar1);
  if (iVar2 == 0) {
    uVar5 = 0;
  }
  else {
    puVar7[3] = 0;
    puVar7[7] = 0;
    puVar7[0xb] = 0;
    puVar7[0xf] = 0;
    calendar_date_new(frame_.auStack_20,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar7[3],puVar7[7],puVar7[0xb],puVar7[0xf]);
    iVar2 = 8;
    do {
      iVar6 = iVar2 + -1;
      frame_.auStack_19[iVar2 + 8] = *(uint8_t *)((int)frame_.auStack_20 + iVar2 + -0xd);
      iVar2 = iVar6;
    } while (iVar6 != 0);
    iVar2 = 8;
    do {
      iVar6 = iVar2 + -1;
      frame_.auStack_19[iVar2] = frame_.auStack_19[iVar2 + 8];
      iVar2 = iVar6;
    } while (iVar6 != 0);
    calendar_date_copy(frame_.auStack_20,(uint16_t *)((int)frame_.auStack_19 + 1U));
    calendar_date_delete((char *)((int)frame_.auStack_19 + 1U),2);
    uVar3 = read_first_word_1045c66c(frame_.auStack_20);
    *(uint16_t *)(param_2 + 0x2aa) = uVar3;
    bVar4 = read_byte_at_offset_two(frame_.auStack_20);
    *(ushort *)(param_2 + 0x2ac) = (ushort)bVar4;
    bVar4 = read_byte_at_offset_three(frame_.auStack_20);
    *(ushort *)(param_2 + 0x2ae) = (ushort)bVar4;
    bVar4 = read_byte_at_offset_5(frame_.auStack_20);
    *(ushort *)(param_2 + 0x2b0) = (ushort)bVar4;
    bVar4 = read_byte_at_offset_six(frame_.auStack_20);
    *(ushort *)(param_2 + 0x2b2) = (ushort)bVar4;
    bVar4 = read_byte_at_offset_seven(frame_.auStack_20);
    *(ushort *)(param_2 + 0x2b4) = (ushort)bVar4;
    iVar2 = *(int *)(param_1->field_0x10 + 0x18);
    iVar2 = (((vtbl_entry*)(iVar2))[10].fn)(param_1->field_0x10 + (int)((vtbl_entry*)(iVar2))[10].adj);
    if (iVar2 == 100) {
      *(uint32_t *)(param_2 + 0x2e0) = 0;
    }
    else {
      *(int *)(param_2 + 0x2e0) = iVar2;
    }
    iVar2 = count_string_bytes((char *)((int)frame_.acStack_41 + 1U));
    iVar2 = iVar2 + 1;
    iVar6 = *(int *)(param_2 + 0x224);
    while (iVar2 != 0) {
      iVar2 = iVar2 + -1;
      *(char *)(iVar2 + iVar6) = *(char *)((int)frame_.acStack_41 + 1U + iVar2);
    }
    uVar5 = (((vtbl_entry*)(param_1->field_0x18))[12].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x18))[12].adj,
                       frame_.auStack_140,uVar1,param_2);
    calendar_date_delete(frame_.auStack_20,2);
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)((cls_105ab468 *)uVar1), 2);
  return uVar5;
}
