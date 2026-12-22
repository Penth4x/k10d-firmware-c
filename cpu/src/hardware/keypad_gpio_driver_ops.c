/* KeypadGpioDriverOps (12 flat C image processor + keypad GPIO helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_entry_mgr_264.h"
#include "sensor_sync_ctx.h"
#include "keypad_gpio_driver_ops.h"

/* @k10d kp_FUN_104fff0a @ 0x104fff0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 263_keypad_gpio_driver (address-natural: after kp_adjust_image_processor_gain_104ffb94 0x104ffb94)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t kp_FUN_104fff0a(uint32_t param_1,uint param_2,uint param_3,int param_4,uint param_5)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_4 == 1) {
    if ((param_2 & 0xf) != 0) {
      uVar1 = 0xc;
    }
    if ((param_3 & 7) != 0) {
      uVar1 = 0xc;
    }
  }
  else if (param_4 == 2) {
    if ((param_2 & 0xf) != 0) {
      uVar1 = 0xc;
    }
    if ((param_3 & 0xf) != 0) {
      uVar1 = 0xc;
    }
  }
  else {
    uVar1 = 0xf;
  }
  if (0x2000 < (int)param_2) {
    uVar1 = 0xc;
  }
  if (0x1000 < (int)param_3) {
    uVar1 = 0xc;
  }
  if (16700000 < param_5) {
    uVar1 = 0xc;
  }
  return uVar1;
}

/* @k10d kp_adjust_image_processor_gain_104ff85c @ 0x104ff85c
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

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void kp_adjust_image_processor_gain_104ff85c(int param_1,uint32_t *param_2)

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

/* @k10d kp_adjust_image_processor_gain_104ffb94 @ 0x104ffb94
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Iteratively adjusts an image processor parameter by stepping a value down until a
 *   target condition is met.
 * summary:
 *   The function builds a command structure on the stack from param_2 and param_3, then
 *   enters a loop that calls configure_object_with_mode_flags and
 *   reset_object_fields_and_call_vtable to interact with the image processor. It reads a
 *   value from *(param_1 + 0x24) and compares it to param_3[1]. If the value is too high,
 *   it decrements a local variable (_cfg_40.uStack_c) by 500 in a loop, re-sending commands until
 *   the condition is satisfied or the value reaches a minimum of 100. This behavior is
 *   consistent with an automatic gain or exposure adjustment loop for the image pipeline.
 * @end */
#include "imgp_engine_scheduler.h"

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void kp_adjust_image_processor_gain_104ffb94(int param_1,int param_2,uint32_t *param_3)

{
  struct {
    uint32_t uStack_40;
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint32_t uStack_28;
    uint8_t uStack_24;
    uint8_t uStack_23;
    uint uStack_20;
    uint8_t uStack_1c;
    uint8_t uStack_1b;
    uint32_t uStack_18;
    uint8_t uStack_14;
    uint32_t uStack_10;
    uint uStack_c;
  } _cfg_40;
  int iVar1;
  uint32_t *puVar2;
  uint uVar3;
  int iVar4;
  uint uStack_6c;
  uStack_6c = 0;
  _cfg_40.uStack_10 = 0;
  _cfg_40.uStack_c = 0x251c;
  _cfg_40.uStack_24 = 0;
  _cfg_40.uStack_23 = 0;
  iVar4 = 0;
  _cfg_40.uStack_14 = 0;
  iVar1 = param_1 + 4;
  do {
    _cfg_40.uStack_40 = *(uint32_t *)(param_2 + 4);
    _cfg_40.uStack_3c = *(uint32_t *)(param_2 + 8);
    _cfg_40.uStack_38 = *(uint32_t *)(param_2 + 0xc);
    _cfg_40.uStack_34 = *param_3;
    _cfg_40.uStack_30 = *(uint16_t *)(param_2 + 0x10);
    _cfg_40.uStack_2e = *(uint16_t *)(param_2 + 0x12);
    if (param_3[4] == 2) {
      _cfg_40.uStack_18 = 2;
    }
else {
      _cfg_40.uStack_18 = 1;
    }
    _cfg_40.uStack_1c = 1;
    if (*(ushort *)(param_2 + 0x10) < 0x280) {
      _cfg_40.uStack_1b = 0;
    }
else {
      _cfg_40.uStack_1b = 4;
    }
    _cfg_40.uStack_28 = param_3[2];
    _cfg_40.uStack_2c = *(uint16_t *)(param_3 + 5);
    puVar2 = (uint32_t *)(param_1 + 0x3c);
    _cfg_40.uStack_20 = _cfg_40.uStack_c;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
    configure_object_with_mode_flags(*(int *)(param_1 + 0x30),iVar1,&_cfg_40.uStack_40);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_40.uStack_10), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
    if (*(ushort *)(param_2 + 0x10) < 0x280) {
      uVar3 = *(uint *)(param_1 + 0x24);
LAB_104ffce4:
      uStack_6c = uVar3;
    }
    else {
      uVar3 = *(int *)(param_1 + 0x24) << 4;
      if (iVar4 == 0) goto LAB_104ffce4;
    }
    reset_object_fields_and_call_vtable(*(uint32_t *)(param_1 + 0x30));
    if (uVar3 <= (uint)param_3[1]) {
      *(uint8_t *)(param_1 + 0x2c) = 1;
      goto LAB_104ffd24;
    }
    if (iVar4 == 0) {
      jpeg_quality_ctrl_fit_poly_or_table(*(uint32_t *)(param_1 + 0x34),param_3[1],uVar3,&_cfg_40.uStack_c);
    }
    iVar4 = iVar4 + 1;
    if (1 < iVar4) {
LAB_104ffd24:
      if (*(char *)(param_1 + 0x2c) == '\0') {
        if (uVar3 * 100 < (uint)(param_3[1] * 0x46) / 100) {
          _cfg_40.uStack_c = 0x251c;
          jpeg_quality_ctrl_fit_under_table(*(uint32_t *)(param_1 + 0x34),param_3[1],uStack_6c,&_cfg_40.uStack_c);
        }
        else {
          jpeg_quality_ctrl_step_adjust(*(uint32_t *)(param_1 + 0x34),param_3[1],uVar3,&_cfg_40.uStack_c);
        }
      }
      *(uint8_t *)(param_1 + 0x2c) = 0;
      _cfg_40.uStack_40 = *(uint32_t *)(param_2 + 4);
      _cfg_40.uStack_3c = *(uint32_t *)(param_2 + 8);
      _cfg_40.uStack_38 = *(uint32_t *)(param_2 + 0xc);
      _cfg_40.uStack_34 = *param_3;
      _cfg_40.uStack_30 = *(uint16_t *)(param_2 + 0x10);
      _cfg_40.uStack_2e = *(uint16_t *)(param_2 + 0x12);
      if (param_3[4] == 2) {
        _cfg_40.uStack_18 = 2;
      }
else {
        _cfg_40.uStack_18 = 1;
      }
      _cfg_40.uStack_28 = param_3[2];
      _cfg_40.uStack_2c = *(uint16_t *)(param_3 + 5);
      puVar2 = (uint32_t *)(param_1 + 0x3c);
      _cfg_40.uStack_20 = _cfg_40.uStack_c;
      _cfg_40.uStack_1c = 0;
      _cfg_40.uStack_1b = 0;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
      configure_object_with_mode_flags(*(int *)(param_1 + 0x30),iVar1,&_cfg_40.uStack_40);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_40.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
      param_3[3] = *(uint32_t *)(param_1 + 0x24);
      reset_object_fields_and_call_vtable(*(uint32_t *)(param_1 + 0x30));
      if ((uint)param_3[2] < *(uint *)(param_1 + 0x24)) {
        do {
          _cfg_40.uStack_c = _cfg_40.uStack_c - 500;
          if (_cfg_40.uStack_c < 100) {
            _cfg_40.uStack_c = 100;
          }
          puVar2 = (uint32_t *)(param_1 + 0x3c);
          _cfg_40.uStack_20 = _cfg_40.uStack_c;
          rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
          configure_object_with_mode_flags(*(int *)(param_1 + 0x30),iVar1,&_cfg_40.uStack_40);
          rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_40.uStack_10), _DAT_105a2af0/*ROM*/);
          rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
          param_3[3] = *(uint32_t *)(param_1 + 0x24);
          reset_object_fields_and_call_vtable(*(uint32_t *)(param_1 + 0x30));
        } while (((uint)param_3[2] <= *(uint *)(param_1 + 0x24)) && (100 < _cfg_40.uStack_c));
      }
      return;
    }
  } while( true );
}

/* @k10d kp_cls_105d439c_delete @ 0x104fcaa6
 * name: verified (structural evidence: stores vtable 0x105d439c to *this; heap_free(this) under (param_2 & 1))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d439c (vtable 0x105d439c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d439c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "irq_driver_base.h"

void kp_cls_105d439c_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x105d439c/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105d450c/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d kp_cls_105d4534_delete @ 0x104fcae8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105d4534: resets the vtable and frees the object when
 *   the flag bit is set.
 * summary:
 *   Takes an object pointer (param_1) and a flags word (param_2). If the pointer is non-
 *   NULL, it overwrites the vtable pointer at offset 0 with 0x105d4534 (the class vtable).
 *   If bit 0 of param_2 is set, it calls heap_free on the object. This matches the standard
 *   Cfront deleting-destructor pattern seen in neighbouring functions like
 *   kp_cls_105d439c_delete and cls_105d47d4_delete.
 * @end */

void kp_cls_105d4534_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x105d4534/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d kp_cls_105d49dc_delete @ 0x104ff37a
 * name: verified (structural evidence: stores vtable 0x105d49dc to *this; heap_free(this) under (param_2 & 1))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d49dc (vtable 0x105d49dc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d49dc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"

void kp_cls_105d49dc_delete(cls_105d49dc *param_1,uint param_2)

{
  if (param_1 != (cls_105d49dc *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d49dc/*ROM*/);
    param_1->field_0x4 = 0x105d4a14/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d4a2c/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x3c), 2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d kp_cls_105d49dc_new @ 0x104ff2f2
 * name: verified (structural evidence: heap_alloc(0x44) when NULL; stores vtable 0x105d49dc; returns param_1)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d49dc (vtable 0x105d49dc, 0x44 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x44) when NULL; stores vtable 0x105d49dc; returns param_1
 * @end */
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"

uint32_t * kp_cls_105d49dc_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x44), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105d49dc/*ROM*/;
    param_1[1] = 0x105d4a14/*ROM*/;
    param_1[6] = 0x105d4a2c/*ROM*/;
    param_1[9] = 0;
    param_1[10] = 0;
    *(uint8_t *)(param_1 + 0xb) = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 0xf))));
  }
  return param_1;
}

/* @k10d kp_dispatch_image_processor_command @ 0x104ff48e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Handles incoming image processor commands by switching on the command ID and executing
 *   the corresponding pipeline operation.
 * summary:
 *   The function checks the command ID in param_2[2] and branches on values 0xc00001
 *   through 0xc00004. For each case, it processes parameters from param_2[1], calls helper
 *   functions like kp_adjust_image_processor_gain_104ffb94 or
 *   kp_adjust_image_processor_gain_104ff85c, and invokes a virtual method (slot 2) on the
 *   object pointed to by *param_2 to signal completion. The module context indicates this
 *   drives the image processor block.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Instruction at (ram,0x104ff4b2) overlaps instruction at (ram,0x104ff4b0)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void kp_dispatch_image_processor_command(cls_105d49dc *param_1,int *param_2)

{
  struct {
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint32_t uStack_50;
    uint32_t uStack_4c;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint32_t uStack_44;
    uint32_t uStack_40;
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    int iStack_10;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_5c;
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  int iVar6;
  uint32_t *puVar7;
  uint32_t uVar8;
  uint32_t *puVar9;
  _cfg_5c.uStack_14 = 0;
  if (param_2 != (int *)0x0) {
    iVar6 = param_2[2];
    if (iVar6 == 0xc00003) {
      puVar7 = (uint32_t *)param_2[1];
      uVar1 = puVar7[1];
      uVar2 = puVar7[2];
      uVar3 = puVar7[3];
      uVar4 = puVar7[5];
      uVar5 = puVar7[6];
      uVar8 = puVar7[7];
      if (*(char *)(puVar7 + 8) != '\0') {
        kp_adjust_image_processor_gain_104ffb94((int)(param_1),(int)(*puVar7),(uint32_t *)(puVar7[4]));
      }
      iVar6 = *(int *)*param_2;
      (((vtbl_entry*)(iVar6))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar6))[2].adj,0xc00004,param_2[3]);
      if (*(char *)((int)puVar7 + 0x23) != '\0') {
        kp_adjust_image_processor_gain_104ffb94((int)(param_1),(int)(uVar3),(uint32_t *)(uVar8));
      }
      iVar6 = *(int *)*param_2;
      (((vtbl_entry*)(iVar6))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar6))[2].adj,0xc00008,param_2[3]);
      if (*(char *)((int)puVar7 + 0x21) != '\0') {
        kp_adjust_image_processor_gain_104ffb94((int)(param_1),(int)(uVar1),(uint32_t *)(uVar4));
      }
      iVar6 = *(int *)*param_2;
      (((vtbl_entry*)(iVar6))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar6))[2].adj,0xc00005,param_2[3]);
      if (*(char *)((int)puVar7 + 0x22) != '\0') {
        kp_adjust_image_processor_gain_104ffb94((int)(param_1),(int)(uVar2),(uint32_t *)(uVar5));
      }
      iVar6 = *(int *)*param_2;
      (((vtbl_entry*)(iVar6))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar6))[2].adj,0xc00003,param_2[3]);
    }
    else if (iVar6 == 0xc00001) {
      iVar6 = param_2[1];
      kp_adjust_image_processor_gain_104ff85c((int)(param_1),(uint32_t *)(iVar6));
      *(uint32_t *)(iVar6 + 0x2c) = param_1->field_0x24;
      iVar6 = *(int *)*param_2;
      (((vtbl_entry*)(iVar6))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar6))[2].adj,0xc00001,param_2[3]);
    }
    else if (iVar6 == 0xc00002) {
      puVar7 = (uint32_t *)param_2[1];
      _cfg_5c.uStack_40 = 0;
      _cfg_5c.uStack_44 = puVar7[6];
      _cfg_5c.uStack_4c = puVar7[4];
      _cfg_5c.uStack_54 = puVar7[2];
      _cfg_5c.uStack_50 = puVar7[3];
      _cfg_5c.uStack_58 = puVar7[1];
      _cfg_5c.uStack_3c = puVar7[8];
      _cfg_5c.uStack_5c = *puVar7;
      _cfg_5c.uStack_48 = *(uint16_t *)(puVar7 + 5);
      _cfg_5c.uStack_46 = *(uint16_t *)((int)puVar7 + 0x16);
      iVar6 = kp_FUN_104fff0a((uint32_t)param_1, (uint)(*(uint16_t *)(puVar7 + 5)), (uint)(*(uint16_t *)((int)puVar7 + 0x16)), (int)(puVar7[8]), (uint)(puVar7[4]));   /* stack arg: stock stores it at @(r15+0, word at +0x10) */
      if (iVar6 == 0) {
        puVar9 = &param_1->field_0x3c;
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar9), 1);
        init_object_and_dispatch_mode(param_1->field_0x30,(int)&param_1->field_0x4,&_cfg_5c.uStack_5c);
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar9), 1, (uint32_t *)(void *)(&_cfg_5c.uStack_14), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar9), 1);
        iVar6 = (*(code *)&clamp_index_to_fifteen_104fff62)(param_1,param_1->field_0x28);
      }
      puVar7[7] = iVar6;
      reset_object_fields_and_call_vtable(param_1->field_0x30);
      iVar6 = *(int *)*param_2;
      (((vtbl_entry*)(iVar6))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar6))[2].adj,0xc00002,param_2[3]);
    }
    else if (iVar6 == 0xc00004) {
      puVar9 = (uint32_t *)param_2[1];
      _cfg_5c.uStack_1c = 0;
      _cfg_5c.uStack_20 = puVar9[6];
      _cfg_5c.uStack_28 = puVar9[4];
      _cfg_5c.uStack_30 = puVar9[2];
      _cfg_5c.uStack_2c = puVar9[3];
      _cfg_5c.uStack_34 = puVar9[1];
      _cfg_5c.uStack_18 = puVar9[8];
      _cfg_5c.uStack_38 = *puVar9;
      _cfg_5c.uStack_24 = *(uint16_t *)(puVar9 + 5);
      _cfg_5c.uStack_22 = *(uint16_t *)((int)puVar9 + 0x16);
      puVar7 = &param_1->field_0x3c;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 1);
      configure_sensor_readout_sequence(param_1->field_0x30,&param_1->field_0x4,&_cfg_5c.uStack_38);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar7), 1, (uint32_t *)(void *)(&_cfg_5c.uStack_14), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 1);
      uVar1 = clamp_index_to_fifteen_104fff62((uint32_t)(param_1),(int)(param_1->field_0x28));
      puVar9[7] = uVar1;
      _cfg_5c.uStack_c = 0;
      _cfg_5c.iStack_10 = 3;
      _cfg_5c.uStack_a = _cfg_5c.uStack_c;
      FUN_1050166a((int)(param_1->field_0x30), (uint16_t *)(&_cfg_5c.uStack_c), (uint16_t *)(&_cfg_5c.uStack_a), (uint32_t *)(&_cfg_5c.iStack_10));
      *(uint16_t *)(puVar9 + 5) = _cfg_5c.uStack_c;
      *(uint16_t *)((int)puVar9 + 0x16) = _cfg_5c.uStack_a;
      if (_cfg_5c.iStack_10 == 1) {
        puVar9[6] = 1;
      }
      else {
        if (_cfg_5c.iStack_10 == 2) {
          uVar1 = 2;
        }
        else if (_cfg_5c.iStack_10 == 0) {
          uVar1 = 0;
        }
        else {
          uVar1 = 3;
        }
        puVar9[6] = uVar1;
      }
      reset_object_fields_and_call_vtable(param_1->field_0x30);   /* stock: ld @(0x30,..),r4 at all three sites */
      iVar6 = *(int *)*param_2;
      (((vtbl_entry*)(iVar6))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar6))[2].adj,0xc00006,param_2[3]);
    }
  }
  return;
}

/* @k10d kp_empty_stub_104ff422 @ 0x104ff422
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 263_keypad_gpio_driver (address-natural: after kp_return_true_stub_104ff41e 0x104ff41e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t kp_empty_stub_104ff422(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d kp_init_image_processor_channel @ 0x104ff3ee
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Initializes an image processor channel by resetting a control field and configuring a
 *   transfer descriptor.
 * summary:
 *   This function is virtual slot 2 of class cls_105d49dc, which resides in the
 *   image_processor_driver module. It calls wait_flg_obj to write 0 to the object's field
 *   at offset 0x3c, likely resetting a status or enable flag. It then calls
 *   rtos_task_alloc_and_create with parameters (0xe, 0x1000, 4) on the field at offset 8,
 *   which appears to set up a DMA or memory transfer configuration for the image processor
 *   engine. The function returns 1, indicating successful initialization.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_task.h"

uint32_t kp_init_image_processor_channel(cls_105d49dc *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x3c), 0);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0xe,0x1000,4);
  return 1;
}

/* @k10d kp_return_true_stub_104ff41e @ 0x104ff41e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 (true) with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105d49dc, which resides in the image_processor_driver module. No callees
 *   are invoked and no memory is accessed.
 * @end */

uint32_t kp_return_true_stub_104ff41e(void)

{
  return 1;
}

/* @k10d kp_set_image_processor_param @ 0x104ff424
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Sets a parameter in an image processor object based on a command code and raises a
 *   flag.
 * summary:
 *   This function acts as a setter for an object (likely an image processor driver
 *   instance). It checks param_2 against specific command codes (0xe00001, 0xe00002,
 *   0xe00003, 0xe00004) to determine which field (offset 0x24 or 0x28) to update with
 *   param_3 or zero. After updating the field, it calls set_flg_obj on a flag at offset
 *   0x3c to signal a change. It returns 0 on success or if the command is unrecognized.
 * @end */

#include "rtos_event_flag.h"
uint32_t kp_set_image_processor_param(cls_105d49dc *param_1,int param_2,uint32_t param_3)

{
  if (param_2 == 0xe00001) {
    param_1->field_0x24 = param_3;
  }
  else if (param_2 == 0xe00003) {
    param_1->field_0x28 = param_3;
  }
  else if (param_2 == 0xe00002) {
    param_1->field_0x28 = 0;
  }
  else {
    if (param_2 != 0xe00004) {
      return 0;
    }
    param_1->field_0x28 = param_3;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x3c), 0x1);
  return 0;
}

/* @k10d clamp_index_to_fifteen_104fff62 @ 0x104fff62
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns param_2 if it is between 0 and 15, otherwise returns 16.
 * summary:
 *   The function takes two arguments but only uses the second (param_2). It performs a
 *   series of equality checks against values 0 through 15 (0x0f). If param_2 matches any of
 *   these, it returns that value. If param_2 is greater than 15 or negative (falling
 *   through to the else), it returns 16 (0x10). This acts as a saturation/clamp function
 *   for an index or count, capping the value at 16.
 * @end */
uint32_t __attribute__((noinline)) clamp_index_to_fifteen_104fff62(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else if (param_2 == 1) {
    uVar1 = 1;
  }
  else if (param_2 == 2) {
    uVar1 = 2;
  }
  else if (param_2 == 3) {
    uVar1 = 3;
  }
  else if (param_2 == 4) {
    uVar1 = 4;
  }
  else if (param_2 == 5) {
    uVar1 = 5;
  }
  else if (param_2 == 6) {
    uVar1 = 6;
  }
  else if (param_2 == 7) {
    uVar1 = 7;
  }
  else if (param_2 == 8) {
    uVar1 = 8;
  }
  else if (param_2 == 9) {
    uVar1 = 9;
  }
  else if (param_2 == 10) {
    uVar1 = 10;
  }
  else if (param_2 == 0xb) {
    uVar1 = 0xb;
  }
  else if (param_2 == 0xc) {
    uVar1 = 0xc;
  }
  else if (param_2 == 0xd) {
    uVar1 = 0xd;
  }
  else if (param_2 == 0xe) {
    uVar1 = 0xe;
  }
  else if (param_2 == 0xf) {
    uVar1 = 0xf;
  }
  else {
    uVar1 = 0x10;
  }
  return uVar1;
}
