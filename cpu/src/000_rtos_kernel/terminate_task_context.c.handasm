/* @k10d terminate_task_context @ 0x1000cdf8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Control flow encountered unimplemented instructions */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void terminate_task_context(uint param_1,uint32_t param_2,int param_3,uint32_t param_4)

{
  ushort uVar1;
  uint32_t r0_in;
  uint32_t r1_in;
  uint32_t r2_in;
  uint8_t *r3_in;
  uint extraout_r4;
  uint extraout_r4_00;
  uint extraout_r4_01;
  uint extraout_r4_02;
  uint extraout_r4_03;
  uint32_t extraout_r5;
  uint32_t extraout_r5_00;
  uint32_t extraout_r5_01;
  uint32_t extraout_r5_02;
  uint32_t extraout_r5_03;
  uint32_t extraout_r5_04;
  uint32_t extraout_r5_05;
  uint32_t extraout_r5_06;
  uint16_t uVar2;
  uint16_t uVar3;
  int iVar4;
  int *piVar5;
  uint16_t *caller_r14;
  uint32_t uVar6;
  uintptr_t sp;
  uint32_t uVar7;
  uint32_t in_mdl;
  uint32_t in_mdh;
  uint32_t *puVar8;
  
  if (*(char *)(caller_r14 + 0xf) == '\x02') {
    ready_list_unlink(_DAT_6a003758);
    uVar1 = _DAT_6a003758;
    param_1 = (uint)_DAT_6a003758;
    iVar4 = param_1 * 0x44;
    caller_r14 = (uint16_t *)(iVar4 + 0x6a001be8);
    param_2 = extraout_r5_01;
    if ((*(byte *)sp & 0xc0) != 0) goto dispatch_kernel_event_1000ce86;
    if ((*(byte *)sp & 0x10) != 0) {
      uVar2 = *(uint16_t *)(iVar4 + 0x6a001c18);
      uVar3 = *(uint16_t *)(iVar4 + 0x6a001c14);
      *caller_r14 = 0xfffe;
      terminate_task_if_flag_set(uVar1);
      param_1 = extraout_r4_02;
      param_2 = extraout_r5_04;
      goto LAB_1000cee4;
    }
  }
  else {
    if ((*(char *)((int)caller_r14 + 0x1f) == '\0') || (*(char *)((int)caller_r14 + 0x1f) == '\x01'))
    {
      if (*(int *)(caller_r14 + 0x1a) != -1) {
        r3_in = &DAT_6a003758;
        remove_task_from_timeout_queue_1001166c(_DAT_6a003758);
        param_1 = extraout_r4;
        param_2 = extraout_r5;
      }
    }
    else {
      remove_task_from_timeout_queue_1001166c(_DAT_6a003758);
      r3_in = &DAT_6a003758;
      param_3 = 0;
      remove_node_from_queue((uint)(ushort)caller_r14[0x10],(uint)_DAT_6a003758,0);
      *(uint8_t *)(caller_r14 + 0xf) = 0x10;
      param_1 = extraout_r4_00;
      param_2 = extraout_r5_00;
    }
dispatch_kernel_event_1000ce86:
    uVar2 = caller_r14[0x18];
    uVar3 = caller_r14[0x16];
    if ((*(byte *)((int)sp + 2) & 0x80) == 0) {
      *(uint8_t *)(caller_r14 + 0xf) = 0x10;
    }
    else if ((*(byte *)((int)sp + 1) & 0xc0) == 0) {
      param_1 = call_three_kernel_routines();
      param_2 = extraout_r5_02;
    }
    if ((*(byte *)sp & 0x10) == 0) {
dispatch_kernel_event_1000cf16:
      if ((*(byte *)((int)sp + 1) & 0xc0) != 0) {
        r3_in = &DAT_6a003758;
        param_3 = (uint)_DAT_6a003758 * 0x44;
        caller_r14 = (uint16_t *)(param_3 + 0x6a001be8);
        goto LAB_1000cf4e;
      }
    }
    else {
      if ((caller_r14[0x19] & 0x8000) != 0) {
        insert_into_timeout_queue_1000e780(param_1);
        param_1 = extraout_r4_01;
        param_2 = extraout_r5_03;
      }
      *caller_r14 = 0xfffe;
      *(uint32_t *)(caller_r14 + 6) = 0;
LAB_1000cee4:
      if ((*(byte *)((int)sp + 1) & 0x10) == 0) goto dispatch_kernel_event_1000cf16;
      param_3 = _DAT_6a003770;
      initialize_task_control_block_1000f994(_DAT_6a003758,(uint16_t *)&DAT_6a00375c,_DAT_6a003770);
      if ((*(byte *)((int)sp + 1) & 0x40) == 0) {
        *(uint8_t *)(caller_r14 + 0xf) = 0x10;
        param_1 = extraout_r4_03;
        param_2 = extraout_r5_05;
        goto dispatch_kernel_event_1000cf16;
      }
LAB_1000cf4e:
      caller_r14[0x16] = uVar3;
      param_1 = cre_tsk_insert_setup();
      param_2 = extraout_r5_06;
    }
    if ((*(byte *)((int)sp + 1) & 0x20) == 0) goto save_context_and_dispatch;
    caller_r14[0x18] = uVar2;
  }
  iVar4 = (uint)_DAT_6a003758 * 0x44;
  if (*(byte *)(iVar4 + 0x6a001c06) == 2) {
    *(uint32_t *)((int)sp + -4) = in_mdh;
    *(uint32_t *)((int)sp + -8) = in_mdl;
    *(uint32_t *)((int)sp + -0xc) = param_4;
    *(int *)((int)sp + -0x10) = param_3;
    *(uint32_t *)((int)sp + -0x14) = param_2;
    *(uint *)((int)sp + -0x18) = param_1;
    *(uint8_t **)((int)sp + -0x1c) = r3_in;
    *(uint32_t *)((int)sp + -0x20) = r2_in;
    *(uint32_t *)((int)sp + -0x24) = r1_in;
    puVar8 = (uint32_t *)((int)sp + -0x28);
    *puVar8 = r0_in;
    *(uint8_t *)(iVar4 + 0x6a001c06) = 8;
    ready_list_unlink(_DAT_6a003758);
    sp = (uintptr_t)((void *)(puVar8 + 10));
  }
  else {
    *(byte *)(iVar4 + 0x6a001c06) = *(byte *)(iVar4 + 0x6a001c06) | 8;
  }
save_context_and_dispatch:
  uVar7 = *(uint32_t *)((int)sp + 4);
  if (DAT_6a003aa8 == '\0') {
                    /* WARNING: Unimplemented instruction - Truncating control flow here */
    halt_unimplemented();
  }
  puVar8 = (uint32_t *)((int)sp + 8);
  if ((*(char *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c0a) == '\0') && (puVar8 = (uint32_t *)((int)sp + 8), *(int *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c24) != 0)) {
    *(uint *)((int)sp + 4) = *(uint *)((int)sp + 0xc) & 0xffffffef;
    *(code **)sp = rtos_context_switch;
    puVar8 = (uint32_t *)sp;
  }
  *DAT_10011c5c/*ROM*/ = 0;
  uVar6 = *(uint32_t *)((int)puVar8 + 0x14);
  *(uint32_t *)((int)puVar8 + 0x14) = *(uint32_t *)((int)puVar8 + 0x10);
  *(uint32_t *)((int)puVar8 + 0x10) = *(uint32_t *)((int)puVar8 + 0xc);
  *(uint32_t *)((int)puVar8 + 0xc) = *(uint32_t *)((int)puVar8 + 8);
  *(uint32_t *)((int)puVar8 + 8) = *(uint32_t *)((int)puVar8 + 4);
  piVar5 = (int *)((uint)_DAT_6a003758 * 4 + 0x6a003778);
  iVar4 = *piVar5;
  if (((iVar4 == -0x33) || (iVar4 == -0x31)) || (iVar4 == -0x32)) {
    *piVar5 = 0;
  }
  *(uint32_t *)((int)puVar8 + 0x14) = uVar7;
  *(uint32_t *)((int)puVar8 + 0x10) = uVar6;
  lens_fw_update_stub_1053708a();
  return;
}
