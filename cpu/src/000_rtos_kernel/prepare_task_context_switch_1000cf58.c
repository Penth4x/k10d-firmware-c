/* @k10d prepare_task_context_switch_1000cf58 @ 0x1000cf58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Control flow encountered unimplemented instructions */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prepare_task_context_switch_1000cf58(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint param_5)

{
  uint16_t caller_r8;
  int iVar1;
  int *piVar2;
  int caller_r14;
  uint32_t uVar3;
  uintptr_t sp;
  uint8_t *puVar4;
  uint32_t *puVar5;
  uint32_t uVar6;
  uint8_t auStack_28 [16];
  uint32_t uStack_18;
  uint32_t uStack_14;
  uint32_t uStack_10;
  uint32_t uStack_c;
  
  if ((param_5 & 0x200000) != 0) {
    *(uint16_t *)(caller_r14 + 0x30) = caller_r8;
    iVar1 = (uint)_DAT_6a003758 * 0x44;
    if (*(byte *)(iVar1 + 0x6a001c06) == 2) {
      puVar4 = auStack_28;
      *(uint8_t *)(iVar1 + 0x6a001c06) = 8;
      uStack_18 = param_1;
      uStack_14 = param_2;
      uStack_10 = param_3;
      uStack_c = param_4;
      ready_list_unlink(_DAT_6a003758);
      sp = (void *)(puVar4 + 0x28);
    }
    else {
      *(byte *)(iVar1 + 0x6a001c06) = *(byte *)(iVar1 + 0x6a001c06) | 8;
    }
  }
  uVar6 = *(uint32_t *)((int)sp + 4);
  if (DAT_6a003aa8 == '\0') {
                    /* WARNING: Unimplemented instruction - Truncating control flow here */
    halt_unimplemented();
  }
  puVar5 = (uint32_t *)((int)sp + 8);
  if ((*(char *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c0a) == '\0') &&
     (puVar5 = (uint32_t *)((int)sp + 8),
     *(int *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c24) != 0)) {
    *(uint *)((int)sp + 4) = *(uint *)((int)sp + 0xc) & 0xffffffef;
    *(code **)sp = rtos_context_switch;
    puVar5 = (uint32_t *)sp;
  }
  *DAT_10011c5c/*ROM*/ = 0;
  uVar3 = *(uint32_t *)((int)puVar5 + 0x14);
  *(uint32_t *)((int)puVar5 + 0x14) = *(uint32_t *)((int)puVar5 + 0x10);
  *(uint32_t *)((int)puVar5 + 0x10) = *(uint32_t *)((int)puVar5 + 0xc);
  *(uint32_t *)((int)puVar5 + 0xc) = *(uint32_t *)((int)puVar5 + 8);
  *(uint32_t *)((int)puVar5 + 8) = *(uint32_t *)((int)puVar5 + 4);
  piVar2 = (int *)((uint)_DAT_6a003758 * 4 + 0x6a003778);
  iVar1 = *piVar2;
  if (((iVar1 == -0x33) || (iVar1 == -0x31)) || (iVar1 == -0x32)) {
    *piVar2 = 0;
  }
  *(uint32_t *)((int)puVar5 + 0x14) = uVar6;
  *(uint32_t *)((int)puVar5 + 0x10) = uVar3;
  lens_fw_update_stub_1053708a();
  return;
}
