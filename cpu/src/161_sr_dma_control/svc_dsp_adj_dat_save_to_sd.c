/* @k10d svc_dsp_adj_dat_save_to_sd @ 0x10470158
 * ServiceCtrl: reads DSP adj blocks 3 & 0x85 (0x12000 B) via SRAM table 0xa7, writes to SD.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t svc_dsp_adj_dat_save_to_sd(uint32_t param_1,void *param_2)

{
  void *pvVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  uint32_t uVar6;
  uint32_t uStack_c;
  
  pvVar1 = (void *)get_or_init_sram_buffer_104277bc();
  uVar2 = read_table_entry_field(pvVar1,0xa7);
  uVar6 = 0;
  iVar3 = heap_alloc_2(0x12000);
  iVar4 = copy_buffer_with_length_check(uVar2,3,iVar3,0x1000);
  if ((iVar4 == 0) && (iVar4 = copy_buffer_with_length_check(uVar2,0x85,iVar3 + 0x2000,0x8000), iVar4 == 0)) {
    iVar4 = get_or_create_camera_object();
    piVar5 = *(int **)(iVar4 + 0xc);
    uStack_c = 0;
    iVar4 = (((vtbl_entry*)(*piVar5))[5].fn)
                      ((int)((vtbl_entry*)(*piVar5))[5].adj + (int)piVar5,param_2,0,&uStack_c);
    uVar6 = 0;
    if (iVar4 != 0) {
      uVar6 = (((vtbl_entry*)(*piVar5))[8].fn)
                        ((int)((vtbl_entry*)(*piVar5))[8].adj + (int)piVar5,uStack_c,iVar3,0x12000);
      (((vtbl_entry*)(*piVar5))[6].fn)((int)((vtbl_entry*)(*piVar5))[6].adj + (int)piVar5,uStack_c);
    }
  }
  heap_free_2((void *)(uintptr_t)(iVar3));
  return uVar6;
}
