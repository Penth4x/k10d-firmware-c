/* @k10d copy_four_words_to_buffer @ 0x10493c52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_four_words_to_buffer(uint32_t param_1,int *param_2,uint32_t param_3,uint32_t param_4,int param_5)

{
  int iVar1;
  int iVar2;
  uintptr_t sp;
  uint8_t auStack_38 [12];
  struct {   /* stock frame layout: SP-0x2c .. SP-0x8 (0x24 bytes) */
    uint32_t uStack_2c;  /* +0x00 */
    uint8_t auStack_28[32];  /* +0x04 */
  } _cfg_2c;
  
  iVar1 = *(int *)(*param_2 + 0x20);
  (((vtbl_entry*)(iVar1))[3].fn)(auStack_38,*param_2 + (int)((vtbl_entry*)(iVar1))[3].adj,param_3,param_4);
  copy_struct_via_stack(_cfg_2c.auStack_28,auStack_38);
  destroy_text_widget(auStack_38,2);
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)(iVar2 + param_5) = *(uint32_t *)((int)&_cfg_2c.uStack_2c + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  return;
}
