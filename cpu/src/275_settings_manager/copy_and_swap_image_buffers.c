/* @k10d copy_and_swap_image_buffers @ 0x1051bd56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 275_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "img_proc_subsys_mgr.h"
#include "rtos_msg_task.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void copy_and_swap_image_buffers(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  /* stock frame offsets 0x5e..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    uint16_t auStack_5e[9];
    uint32_t auStack_4c[2];
    uint16_t uStack_44;
    uint8_t pad_1_[2];
    int iStack_40;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint8_t pad_2_[2];
    uint16_t* puStack_2c;
    uint16_t uStack_28;
    uint8_t uStack_26;
    uint8_t pad_3_[1];
    uint32_t uStack_24;
    uint8_t pad_4_[20];
    uint32_t uStack_c;
  } frame_;
  struct {   /* stock frame layout: SP-0x20 .. SP-0xc (0x14 bytes) */
    int iStack_20;  /* +0x00 */
    uint32_t *puStack_1c;  /* +0x04 */
    uint32_t uStack_18;  /* +0x08 */
    uint32_t *puStack_14;  /* +0x0c */
    void *puStack_10;  /* +0x10 */
  
  uint8_t tail_[4];
} _cfg_20;
  iVar4 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
  iVar7 = *(int *)(iVar4 + 100);
  iVar4 = 0;
  if (*(short *)(param_1 + 0x28) != 0) {
    uVar3 = (uint)*(ushort *)(param_1 + 0x26);
    do {
      uVar1 = *(ushort *)(param_1 + 0x14);
      iVar2 = (int)uVar3 >> 1;
      iVar6 = 0;
      if ((int)uVar3 >> 3 != 0) {
        iVar5 = 0;
        do {
          *(uint32_t *)(iVar5 + iVar4 * iVar2 + param_3) =
               *(uint32_t *)(iVar5 + iVar4 * ((int)(uint)uVar1 >> 1) + param_2);
          uVar3 = (uint)*(ushort *)(param_1 + 0x26);
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + 4;
        } while (iVar6 < (int)uVar3 >> 3);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)*(ushort *)(param_1 + 0x28));
  }
  frame_.uStack_36 = 0;
  frame_.uStack_34 = 0;
  frame_.uStack_32 = 0;
  frame_.uStack_30 = 0;
  frame_.uStack_28 = 0;
  frame_.auStack_4c[0] = 0;
  _cfg_20.puStack_1c = &frame_.auStack_4c[0];
  frame_.uStack_44 = (uint16_t)((int)(uint)*(ushort *)(param_1 + 0x26) >> 1);
  frame_.uStack_3c = (uint16_t)((int)(uint)*(ushort *)(param_1 + 0x26) >> 1);
  frame_.uStack_3a = (uint16_t)((int)(uint)*(ushort *)(param_1 + 0x26) >> 1);
  frame_.uStack_38 = *(uint16_t *)(param_1 + 0x28);
  frame_.auStack_5e[0] = 0;
  frame_.auStack_5e[1] = 0;
  frame_.auStack_5e[2] = 0;
  frame_.auStack_5e[3] = 0;
  frame_.auStack_5e[4] = 0x100;
  frame_.auStack_5e[5] = 0;
  frame_.auStack_5e[6] = 0;
  frame_.auStack_5e[7] = 0;
  frame_.auStack_5e[8] = 0;
  frame_.puStack_2c = &frame_.auStack_5e[0];
  frame_.uStack_24 = 0x105d69fc/*ROM*/;
  _cfg_20.puStack_10 = &DAT_1059e4d0/*ROM*/;
  frame_.uStack_26 = 1;
  _cfg_20.uStack_18 = 0x10f0001;
  _cfg_20.iStack_20 = param_1 + 0x2c;
  frame_.uStack_c = 0;
  (*(int *)&frame_.auStack_4c[1]) = param_3;
  frame_.iStack_40 = param_3;
  _cfg_20.puStack_14 = _cfg_20.puStack_1c;
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x8005a15c/*SDRAM*/)), (uint)(1));
  rtos_msg_task_send((RtosMsgTask *)(iVar7 + 8), &_cfg_20.iStack_20, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)0x8005a15c/*SDRAM*/), 1, (uint32_t *)(void *)(&frame_.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x8005a15c/*SDRAM*/)), (uint)(1));
  iVar4 = 0;
  if (*(short *)(param_1 + 0x28) != 0) {
    uVar3 = (uint)*(ushort *)(param_1 + 0x26);
    do {
      iVar7 = (int)uVar3 >> 1;
      uVar1 = *(ushort *)(param_1 + 0x14);
      iVar2 = 0;
      if ((int)uVar3 >> 3 != 0) {
        iVar6 = 0;
        do {
          *(uint32_t *)(iVar6 + iVar4 * ((int)(uint)uVar1 >> 1) + param_2) =
               *(uint32_t *)(iVar6 + iVar4 * iVar7 + param_3);
          uVar3 = (uint)*(ushort *)(param_1 + 0x26);
          iVar2 = iVar2 + 1;
          iVar6 = iVar6 + 4;
        } while (iVar2 < (int)uVar3 >> 3);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)*(ushort *)(param_1 + 0x28));
  }
  virtual_destructor_free_10428222(&_cfg_20.iStack_20,2);
  return;
}
