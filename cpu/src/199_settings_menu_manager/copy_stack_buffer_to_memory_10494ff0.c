/* @k10d copy_stack_buffer_to_memory_10494ff0 @ 0x10494ff0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_stack_buffer_to_memory_10494ff0(uint32_t param_1,int param_2,uint32_t param_3,uint32_t param_4,int param_5)

{
  int iVar1;
  uintptr_t sp;
  struct {   /* stock frame layout: SP-0x14 .. SP-0x8 (0xc bytes) */
    uint32_t uStack_14;  /* +0x00 */
    uint8_t auStack_10[8];  /* +0x04 */
  } _cfg_14;
  int iVar2;
  
  (*(code *)0x1045c290/*ROM*/)(_cfg_14.auStack_10,param_2 + 0x80);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_5) = *(uint32_t *)((int)&_cfg_14.uStack_14 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
