/* @k10d dispatch_kernel_event_1000cea8 @ 0x1000cea8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Control flow encountered unimplemented instructions */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_kernel_event_1000cea8(int param_1,uint32_t param_2,int param_3,uint32_t param_4,uint param_5)

{
  uint32_t r0_in;
  uint32_t r1_in;
  uint32_t r2_in;
  uint8_t *r3_in;
  int extraout_r4;
  int extraout_r4_00;
  uint32_t extraout_r5;
  uint32_t extraout_r5_00;
  uint32_t extraout_r5_01;
  uint16_t caller_r8;
  uint16_t caller_r9;
  int iVar1;
  int *piVar2;
  uint16_t *caller_r14;
  uint32_t uVar3;
  uintptr_t sp;
  uint32_t uVar4;
  uint32_t in_mdl;
  uint32_t in_mdh;
  uint32_t *puVar5;
  
  *(uint8_t *)(caller_r14 + 0xf) = 0x10;
  if ((param_5 & 0x10000000/*ROM*/) == 0) {
dispatch_kernel_event_1000cf16:
    if ((*(byte *)((int)sp + 1) & 0xc0) == 0) goto prepare_task_context_switch_1000cf58;
    r3_in = &DAT_6a003758;
    param_3 = (uint)_DAT_6a003758 * 0x44;
    caller_r14 = (uint16_t *)(param_3 + 0x6a001be8);
  }
  else {
    if ((caller_r14[0x19] & 0x8000) != 0) {
      insert_into_timeout_queue_1000e780(param_1);
      param_1 = extraout_r4;
      param_2 = extraout_r5;
    }
    *caller_r14 = 0xfffe;
    *(uint32_t *)(caller_r14 + 6) = 0;
    if ((*(byte *)((int)sp + 1) & 0x10) == 0) goto dispatch_kernel_event_1000cf16;
    param_3 = _DAT_6a003770;
    initialize_task_control_block_1000f994(_DAT_6a003758,(uint16_t *)&DAT_6a00375c,_DAT_6a003770);
    if ((*(byte *)((int)sp + 1) & 0x40) == 0) {
      *(uint8_t *)(caller_r14 + 0xf) = 0x10;
      param_1 = extraout_r4_00;
      param_2 = extraout_r5_00;
      goto dispatch_kernel_event_1000cf16;
    }
  }
  caller_r14[0x16] = caller_r9;
  param_1 = cre_tsk_insert_setup();
  param_2 = extraout_r5_01;
prepare_task_context_switch_1000cf58:
  if ((*(byte *)((int)sp + 1) & 0x20) != 0) {
    caller_r14[0x18] = caller_r8;
    iVar1 = (uint)_DAT_6a003758 * 0x44;
    if (*(byte *)(iVar1 + 0x6a001c06) == 2) {
      *(uint32_t *)((int)sp + -4) = in_mdh;
      *(uint32_t *)((int)sp + -8) = in_mdl;
      *(uint32_t *)((int)sp + -0xc) = param_4;
      *(int *)((int)sp + -0x10) = param_3;
      *(uint32_t *)((int)sp + -0x14) = param_2;
      *(int *)((int)sp + -0x18) = param_1;
      *(uint8_t **)((int)sp + -0x1c) = r3_in;
      *(uint32_t *)((int)sp + -0x20) = r2_in;
      *(uint32_t *)((int)sp + -0x24) = r1_in;
      puVar5 = (uint32_t *)((int)sp + -0x28);
      *puVar5 = r0_in;
      *(uint8_t *)(iVar1 + 0x6a001c06) = 8;
      ready_list_unlink(_DAT_6a003758);
      sp = (uintptr_t)((void *)(puVar5 + 10));
    }
    else {
      *(byte *)(iVar1 + 0x6a001c06) = *(byte *)(iVar1 + 0x6a001c06) | 8;
    }
  }
  uVar4 = *(uint32_t *)((int)sp + 4);
  if (DAT_6a003aa8 == '\0') {
                    /* WARNING: Unimplemented instruction - Truncating control flow here */
    halt_unimplemented();
  }
  puVar5 = (uint32_t *)((int)sp + 8);
  if ((*(char *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c0a) == '\0') && (puVar5 = (uint32_t *)((int)sp + 8), *(int *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c24) != 0)) {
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
  *(uint32_t *)((int)puVar5 + 0x14) = uVar4;
  *(uint32_t *)((int)puVar5 + 0x10) = uVar3;
  lens_fw_update_stub_1053708a();
  return;
}
