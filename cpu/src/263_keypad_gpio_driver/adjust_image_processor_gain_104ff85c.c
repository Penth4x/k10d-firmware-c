/* @k10d adjust_image_processor_gain_104ff85c @ 0x104ff85c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Iteratively adjusts a gain parameter based on a target value and sends the updated
 *   configuration to the image processor.
 * summary:
 *   The function enters a loop to calculate an optimal value (uVar5) by comparing a current
 *   state (param_1+0x24) against a target (param_2[10]) with 90% and 110% thresholds. It
 *   constructs a configuration struct on the stack from param_2 and calls
 *   configure_object_with_mode_flags to send it to the device at param_1+0x30. The loop
 *   repeats up to 100 times or until the value converges. Finally, it sends the final
 *   configuration once more.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void adjust_image_processor_gain_104ff85c(int param_1,uint32_t *param_2)

{
  struct {
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint32_t uStack_24;
    uint8_t uStack_20;
    uint8_t uStack_1f;
    uint uStack_1c;
    uint8_t uStack_18;
    uint8_t uStack_17;
    uint32_t uStack_14;
    uint8_t uStack_10;
    uint32_t uStack_c;
  } _cfg_3c;
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint32_t *puVar4;
  uint uVar5;
  struct {   /* stock frame layout: the callee reads past auStack_6c */
    uint32_t auStack_6c[4];
    uint16_t uStack_5c;
    uint16_t uStack_5a;
    uint16_t uStack_58;
    uint8_t pad_56[2];
    uint32_t uStack_54;
    uint8_t uStack_50;
    uint8_t uStack_4f;
    uint8_t pad_4e[2];
    uint uStack_4c;
    uint8_t uStack_48;
    uint8_t uStack_47;
    uint8_t pad_46[2];
    uint32_t uStack_44;
    uint8_t uStack_40;
  
  uint8_t tail_[3];
} _cfg_6c;
  _cfg_3c.uStack_c = 0;
  uVar1 = 0;
  uVar5 = 0x251c;
  while( true ) {
    _cfg_3c.uStack_20 = 0;
    _cfg_3c.uStack_1f = 0;
    _cfg_3c.uStack_10 = 0;
    _cfg_3c.uStack_38 = param_2[1];
    _cfg_3c.uStack_34 = param_2[2];
    _cfg_3c.uStack_30 = param_2[3];
    _cfg_3c.uStack_28 = *(uint16_t *)(param_2 + 5);
    if (param_2[9] == 2) {
      _cfg_3c.uStack_14 = 2;
    }
else {
      _cfg_3c.uStack_14 = 1;
    }
    _cfg_3c.uStack_2c = *(uint16_t *)(param_2 + 4);
    _cfg_3c.uStack_2a = *(uint16_t *)((int)param_2 + 0x12);
    _cfg_3c.uStack_24 = param_2[6];
    _cfg_3c.uStack_3c = *param_2;
    _cfg_3c.uStack_18 = 1;
    if (*(ushort *)(param_2 + 4) < 0x280) {
      _cfg_3c.uStack_17 = 0;
    }
    else {
      _cfg_3c.uStack_17 = 2;
    }
    puVar4 = (uint32_t *)(param_1 + 0x3c);
    _cfg_3c.uStack_1c = uVar5;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 1);
    configure_object_with_mode_flags(*(int *)(param_1 + 0x30),param_1 + 4,&_cfg_3c.uStack_3c);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar4), 1, (uint32_t *)(void *)(&_cfg_3c.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 1);
    reset_object_fields_and_call_vtable(*(uint32_t *)(param_1 + 0x30));
    uVar3 = *(uint *)(param_1 + 0x24);
    if (0x27f < *(ushort *)(param_2 + 4)) {
      uVar3 = uVar3 << 2;
    }
    if (uVar5 < 0x65) break;
    iVar2 = param_2[10];
    if (iVar2 == 0) {
      if (0x251b < uVar5) {
        uVar5 = 0x251c;
      }
      goto LAB_104ffac8;
    }
    if ((0x251b < uVar5) && (uVar3 < (uint)(iVar2 * 0x6e) / 100)) {
      uVar5 = 0x251c;
      goto LAB_104ffac8;
    }
    if (uVar3 < (uint)(iVar2 * 0x5a) / 100) {
      uVar5 = uVar5 + 100;
    }
    else {
      if (uVar3 <= (uint)(iVar2 * 0x6e) / 100) goto LAB_104ffac8;
      uVar5 = uVar5 - 100;
    }
    if (100 < uVar1) goto LAB_104ffac8;
    uVar1 = uVar1 + 1;
  }
  uVar5 = 100;
LAB_104ffac8:
  _cfg_6c.uStack_50 = 0;
  _cfg_6c.uStack_4f = 0;
  _cfg_6c.uStack_48 = 0;
  _cfg_6c.uStack_40 = 0;
  _cfg_6c.uStack_47 = 0;
  _cfg_6c.auStack_6c[1] = param_2[1];
  _cfg_6c.auStack_6c[2] = param_2[2];
  _cfg_6c.auStack_6c[3] = param_2[3];
  _cfg_6c.uStack_58 = *(uint16_t *)(param_2 + 5);
  if (param_2[9] == 2) {
    _cfg_6c.uStack_44 = 2;
  }
else {
    _cfg_6c.uStack_44 = 1;
  }
  _cfg_6c.uStack_5c = *(uint16_t *)(param_2 + 4);
  _cfg_6c.uStack_5a = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_6c.uStack_54 = param_2[6];
  _cfg_6c.auStack_6c[0] = *param_2;
  puVar4 = (uint32_t *)(param_1 + 0x3c);
  _cfg_6c.uStack_4c = uVar5;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 1);
  configure_object_with_mode_flags(*(int *)(param_1 + 0x30),param_1 + 4,&_cfg_6c.auStack_6c[0]);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar4), 1, (uint32_t *)(void *)(&_cfg_3c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 1);
  reset_object_fields_and_call_vtable(*(uint32_t *)(param_1 + 0x30));
  return;
}
