/* @k10d unlink_task_from_ready_list_1000ce52 @ 0x1000ce52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Control flow encountered unimplemented instructions */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void unlink_task_from_ready_list_1000ce52(uint32_t param_1,uint32_t param_2,int param_3,uint32_t param_4)

{
  ushort uVar1;
  uint32_t r0_in;
  uint32_t r1_in;
  uint32_t r2_in;
  uint8_t *r3_in;
  uint uVar2;
  uint extraout_r4;
  uint extraout_r4_00;
  uint extraout_r4_01;
  uint32_t extraout_r5;
  uint32_t extraout_r5_00;
  uint32_t extraout_r5_01;
  uint32_t extraout_r5_02;
  uint32_t extraout_r5_03;
  uint32_t extraout_r5_04;
  uint16_t uVar3;
  uint16_t uVar4;
  int iVar5;
  int *piVar6;
  uint16_t *puVar7;
  uint32_t uVar8;
  uintptr_t sp;
  uint32_t uVar9;
  uint32_t in_mdl;
  uint32_t in_mdh;
  uint32_t *puVar10;
  
  ready_list_unlink(_DAT_6a003758);
  uVar1 = _DAT_6a003758;
  uVar2 = (uint)_DAT_6a003758;
  iVar5 = uVar2 * 0x44;
  puVar7 = (uint16_t *)(iVar5 + 0x6a001be8);
  uVar9 = extraout_r5;
  if ((*(byte *)sp & 0xc0) != 0) {
    uVar3 = *(uint16_t *)(iVar5 + 0x6a001c18);
    uVar4 = *(uint16_t *)(iVar5 + 0x6a001c14);
    if ((*(byte *)((int)sp + 2) & 0x80) == 0) {
      *(uint8_t *)(iVar5 + 0x6a001c06) = 0x10;
    }
    else if ((*(byte *)((int)sp + 1) & 0xc0) == 0) {
      uVar2 = call_three_kernel_routines();
      uVar9 = extraout_r5_00;
    }
    if ((*(byte *)sp & 0x10) != 0) {
      if ((*(ushort *)(iVar5 + 0x6a001c1a) & 0x8000) != 0) {
        insert_into_timeout_queue_1000e780(uVar2);
        uVar2 = extraout_r4;
        uVar9 = extraout_r5_01;
      }
      *puVar7 = 0xfffe;
      *(uint32_t *)(iVar5 + 0x6a001bf4) = 0;
      goto LAB_1000cee4;
    }
    goto dispatch_kernel_event_1000cf16;
  }
  if ((*(byte *)sp & 0x10) != 0) {
    uVar3 = *(uint16_t *)(iVar5 + 0x6a001c18);
    uVar4 = *(uint16_t *)(iVar5 + 0x6a001c14);
    *puVar7 = 0xfffe;
    terminate_task_if_flag_set(uVar1);
    uVar2 = extraout_r4_00;
    uVar9 = extraout_r5_02;
LAB_1000cee4:
    if ((*(byte *)((int)sp + 1) & 0x10) == 0) {
dispatch_kernel_event_1000cf16:
      if ((*(byte *)((int)sp + 1) & 0xc0) != 0) {
        r3_in = &DAT_6a003758;
        param_3 = (uint)_DAT_6a003758 * 0x44;
        puVar7 = (uint16_t *)(param_3 + 0x6a001be8);
        goto LAB_1000cf4e;
      }
    }
    else {
      param_3 = _DAT_6a003770;
      initialize_task_control_block_1000f994(_DAT_6a003758,(uint16_t *)&DAT_6a00375c,_DAT_6a003770);
      if ((*(byte *)((int)sp + 1) & 0x40) == 0) {
        *(uint8_t *)(iVar5 + 0x6a001c06) = 0x10;
        uVar2 = extraout_r4_01;
        uVar9 = extraout_r5_03;
        goto dispatch_kernel_event_1000cf16;
      }
LAB_1000cf4e:
      puVar7[0x16] = uVar4;
      uVar2 = cre_tsk_insert_setup();
      uVar9 = extraout_r5_04;
    }
    if ((*(byte *)((int)sp + 1) & 0x20) == 0) goto save_context_and_dispatch;
    puVar7[0x18] = uVar3;
  }
  iVar5 = (uint)_DAT_6a003758 * 0x44;
  if (*(byte *)(iVar5 + 0x6a001c06) == 2) {
    *(uint32_t *)((int)sp + -4) = in_mdh;
    *(uint32_t *)((int)sp + -8) = in_mdl;
    *(uint32_t *)((int)sp + -0xc) = param_4;
    *(int *)((int)sp + -0x10) = param_3;
    *(uint32_t *)((int)sp + -0x14) = uVar9;
    *(uint *)((int)sp + -0x18) = uVar2;
    *(uint8_t **)((int)sp + -0x1c) = r3_in;
    *(uint32_t *)((int)sp + -0x20) = r2_in;
    *(uint32_t *)((int)sp + -0x24) = r1_in;
    puVar10 = (uint32_t *)((int)sp + -0x28);
    *puVar10 = r0_in;
    *(uint8_t *)(iVar5 + 0x6a001c06) = 8;
    ready_list_unlink(_DAT_6a003758);
    sp = (uintptr_t)((void *)(puVar10 + 10));
  }
  else {
    *(byte *)(iVar5 + 0x6a001c06) = *(byte *)(iVar5 + 0x6a001c06) | 8;
  }
save_context_and_dispatch:
  uVar9 = *(uint32_t *)((int)sp + 4);
  if (DAT_6a003aa8 == '\0') {
                    /* WARNING: Unimplemented instruction - Truncating control flow here */
    halt_unimplemented();
  }
  puVar10 = (uint32_t *)((int)sp + 8);
  if ((*(char *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c0a) == '\0') && (puVar10 = (uint32_t *)((int)sp + 8), *(int *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c24) != 0)) {
    *(uint *)((int)sp + 4) = *(uint *)((int)sp + 0xc) & 0xffffffef;
    *(code **)sp = rtos_context_switch;
    puVar10 = (uint32_t *)sp;
  }
  *DAT_10011c5c/*ROM*/ = 0;
  uVar8 = *(uint32_t *)((int)puVar10 + 0x14);
  *(uint32_t *)((int)puVar10 + 0x14) = *(uint32_t *)((int)puVar10 + 0x10);
  *(uint32_t *)((int)puVar10 + 0x10) = *(uint32_t *)((int)puVar10 + 0xc);
  *(uint32_t *)((int)puVar10 + 0xc) = *(uint32_t *)((int)puVar10 + 8);
  *(uint32_t *)((int)puVar10 + 8) = *(uint32_t *)((int)puVar10 + 4);
  piVar6 = (int *)((uint)_DAT_6a003758 * 4 + 0x6a003778);
  iVar5 = *piVar6;
  if (((iVar5 == -0x33) || (iVar5 == -0x31)) || (iVar5 == -0x32)) {
    *piVar6 = 0;
  }
  *(uint32_t *)((int)puVar10 + 0x14) = uVar9;
  *(uint32_t *)((int)puVar10 + 0x10) = uVar8;
  lens_fw_update_stub_1053708a();
  return;
}
