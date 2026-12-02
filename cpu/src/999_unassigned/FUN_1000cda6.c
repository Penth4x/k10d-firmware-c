/* @k10d FUN_1000cda6 @ 0x1000cda6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Control flow encountered unimplemented instructions */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000cda6(uint32_t param_1,uint32_t param_2,int param_3,uint32_t param_4,
                 uint32_t param_5,uint32_t param_6)

{
  ulonglong uVar1;
  ushort uVar2;
  uint32_t r0_in;
  uint32_t r1_in;
  uint32_t r2_in;
  uint8_t *r3_in;
  uint32_t extraout_r4;
  uint32_t extraout_r4_00;
  uint32_t uVar3;
  uint32_t extraout_r4_01;
  uint32_t extraout_r4_02;
  uint32_t extraout_r4_03;
  uint32_t extraout_r5;
  uint32_t extraout_r5_00;
  uint32_t extraout_r5_01;
  uint32_t extraout_r5_02;
  uint32_t extraout_r5_03;
  uint32_t extraout_r5_04;
  uint32_t extraout_r5_05;
  uint32_t extraout_r5_06;
  uint16_t uVar4;
  uint16_t uVar5;
  int iVar6;
  int *piVar7;
  uint16_t *puVar8;
  uintptr_t sp;
  uint *puVar9;
  uint *puVar10;
  uint8_t *puVar11;
  uint32_t *puVar12;
  uint32_t in_mdl;
  uint32_t in_mdh;
  uint32_t *puVar13;
  ulonglong uVar14;
  uint uStack_18;
  uint32_t uStack_14;
  
  uVar14 = CONCAT44(param_1,param_2);
  puVar11 = &stack0xfffffff0;
  if (_DAT_6a003aa4 == 0) goto prepare_task_context_switch_1000cfae;
  uStack_14 = param_6;
  puVar10 = &uStack_18;
  puVar9 = &uStack_18;
  uStack_18 = _DAT_6a003aa4;
  uVar1 = uVar14;
  if ((_DAT_6a003aa4 & 0xd0000000) == 0) {
LAB_1000cf62:
    iVar6 = (uint)_DAT_6a003758 * 0x44;
    if (*(byte *)(iVar6 + 0x6a001c06) == 2) {
      *(uint32_t *)((int)puVar10 + -4) = in_mdh;
      *(uint32_t *)((int)puVar10 + -8) = in_mdl;
      *(uint32_t *)((int)puVar10 + -0xc) = param_4;
      *(int *)((int)puVar10 + -0x10) = param_3;
      *(ulonglong *)((int)puVar10 + -0x18) = uVar1;
      *(uint8_t **)((int)puVar10 + -0x1c) = r3_in;
      *(uint32_t *)((int)puVar10 + -0x20) = r2_in;
      *(uint32_t *)((int)puVar10 + -0x24) = r1_in;
      puVar13 = (uint32_t *)((int)puVar10 + -0x28);
      *puVar13 = r0_in;
      *(uint8_t *)(iVar6 + 0x6a001c06) = 8;
      ready_list_unlink(_DAT_6a003758);
      puVar10 = puVar13 + 10;
    }
    else {
      *(byte *)(iVar6 + 0x6a001c06) = *(byte *)(iVar6 + 0x6a001c06) | 8;
    }
  }
  else {
    iVar6 = (uint)_DAT_6a003758 * 0x44;
    puVar8 = (uint16_t *)(iVar6 + 0x6a001be8);
    puVar10 = &uStack_18;
    if (PTR_FUN_10011c74 != 0) {
      uVar14 = (*(code *)PTR_FUN_10011c74)((uint)_DAT_6a003758);
      puVar10 = puVar9;
    }
    if (*(char *)(iVar6 + 0x6a001c06) == '\x02') {
      ready_list_unlink(_DAT_6a003758);
      uVar2 = _DAT_6a003758;
      uVar1 = (ulonglong)CONCAT24(_DAT_6a003758,extraout_r5_01);
      uVar14 = (ulonglong)CONCAT24(_DAT_6a003758,extraout_r5_01);
      iVar6 = (uint)_DAT_6a003758 * 0x44;
      puVar8 = (uint16_t *)(iVar6 + 0x6a001be8);
      if ((*(byte *)puVar10 & 0xc0) != 0) goto dispatch_kernel_event_1000ce86;
      if ((*(byte *)puVar10 & 0x10) == 0) goto LAB_1000cf62;
      uVar4 = *(uint16_t *)(iVar6 + 0x6a001c18);
      uVar5 = *(uint16_t *)(iVar6 + 0x6a001c14);
      *puVar8 = 0xfffe;
      terminate_task_if_flag_set(uVar2);
      uVar14 = CONCAT44(extraout_r4_02,extraout_r5_04);
LAB_1000cee4:
      if ((*(byte *)((int)puVar10 + 1) & 0x10) == 0) goto dispatch_kernel_event_1000cf16;
      param_3 = _DAT_6a003770;
      initialize_task_control_block_1000f994(_DAT_6a003758,(uint16_t *)&DAT_6a00375c,_DAT_6a003770);
      uVar14 = CONCAT44(extraout_r4_03,extraout_r5_05);
      if ((*(byte *)((int)puVar10 + 1) & 0x40) == 0) {
        *(uint8_t *)(puVar8 + 0xf) = 0x10;
        goto dispatch_kernel_event_1000cf16;
      }
LAB_1000cf4e:
      puVar8[0x16] = uVar5;
      uVar3 = cre_tsk_insert_setup();
      uVar14 = CONCAT44(uVar3,extraout_r5_06);
    }
    else {
      if ((*(char *)(iVar6 + 0x6a001c07) == '\0') || (*(char *)(iVar6 + 0x6a001c07) == '\x01')) {
        if (*(int *)(iVar6 + 0x6a001c1c) != -1) {
          r3_in = &DAT_6a003758;
          remove_task_from_timeout_queue_1001166c(_DAT_6a003758);
          uVar14 = CONCAT44(extraout_r4,extraout_r5);
        }
      }
      else {
        remove_task_from_timeout_queue_1001166c(_DAT_6a003758);
        r3_in = &DAT_6a003758;
        param_3 = 0;
        remove_node_from_queue((uint)*(ushort *)(iVar6 + 0x6a001c08),(uint)_DAT_6a003758,0);
        uVar14 = CONCAT44(extraout_r4_00,extraout_r5_00);
        *(uint8_t *)(iVar6 + 0x6a001c06) = 0x10;
      }
dispatch_kernel_event_1000ce86:
      uVar4 = puVar8[0x18];
      uVar5 = puVar8[0x16];
      if ((*(byte *)((int)puVar10 + 2) & 0x80) == 0) {
        *(uint8_t *)(puVar8 + 0xf) = 0x10;
      }
      else if ((*(byte *)((int)puVar10 + 1) & 0xc0) == 0) {
        uVar3 = call_three_kernel_routines();
        uVar14 = CONCAT44(uVar3,extraout_r5_02);
      }
      if ((*(byte *)puVar10 & 0x10) != 0) {
        if ((puVar8[0x19] & 0x8000) != 0) {
          insert_into_timeout_queue_1000e780((int)(uVar14 >> 0x20));
          uVar14 = CONCAT44(extraout_r4_01,extraout_r5_03);
        }
        *puVar8 = 0xfffe;
        *(uint32_t *)(puVar8 + 6) = 0;
        goto LAB_1000cee4;
      }
dispatch_kernel_event_1000cf16:
      if ((*(byte *)((int)puVar10 + 1) & 0xc0) != 0) {
        r3_in = &DAT_6a003758;
        param_3 = (uint)_DAT_6a003758 * 0x44;
        puVar8 = (uint16_t *)(param_3 + 0x6a001be8);
        goto LAB_1000cf4e;
      }
    }
    if ((*(byte *)((int)puVar10 + 1) & 0x20) != 0) {
      puVar8[0x18] = uVar4;
      uVar1 = uVar14;
      goto LAB_1000cf62;
    }
  }
  param_6 = *(uint32_t *)((int)puVar10 + 4);
  puVar11 = (uint8_t *)((int)puVar10 + 8);
prepare_task_context_switch_1000cfae:
  if (DAT_6a003aa8 == '\0') {
                    /* WARNING: Unimplemented instruction - Truncating control flow here */
    halt_unimplemented();
  }
  if ((*(char *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c0a) == '\0') &&
     (*(int *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c24) != 0)) {
    *(uint *)(puVar11 + -4) = *(uint *)(puVar11 + 4) & 0xffffffef;
    puVar12 = (uint32_t *)(puVar11 + -8);
    puVar11 = puVar11 + -8;
    *puVar12 = rtos_context_switch;
  }
  *DAT_10011c5c/*ROM*/ = 0;
  uVar3 = *(uint32_t *)(puVar11 + 0x14);
  *(uint32_t *)(puVar11 + 0x14) = *(uint32_t *)(puVar11 + 0x10);
  *(uint32_t *)(puVar11 + 0x10) = *(uint32_t *)(puVar11 + 0xc);
  *(uint32_t *)(puVar11 + 0xc) = *(uint32_t *)(puVar11 + 8);
  *(uint32_t *)(puVar11 + 8) = *(uint32_t *)(puVar11 + 4);
  piVar7 = (int *)((uint)_DAT_6a003758 * 4 + 0x6a003778);
  iVar6 = *piVar7;
  if (((iVar6 == -0x33) || (iVar6 == -0x31)) || (iVar6 == -0x32)) {
    *piVar7 = 0;
  }
  *(uint32_t *)(puVar11 + 0x14) = param_6;
  *(uint32_t *)(puVar11 + 0x10) = uVar3;
  lens_fw_update_stub_1053708a();
  return;
}
