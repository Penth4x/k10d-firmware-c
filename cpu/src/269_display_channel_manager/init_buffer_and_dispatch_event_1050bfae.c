/* @k10d init_buffer_and_dispatch_event_1050bfae @ 0x1050bfae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a buffer structure at param_1+0x68 and dispatches a virtual event if a
 *   resource check passes.
 * summary:
 *   The function first calls call_kernel_with_short_id on param_1+0x60. It then checks a
 *   value derived from param_1+0x28 via arw_get_value_if_flag_set_10514eb4. If non-zero, it
 *   constructs a local structure on the stack, initializes a buffer at param_1+0x68 using
 *   eventflag_clr_flg and eventflag_wai_flg, and calls virtual_destructor_free_10428222
 *   (virtual slot 1) with a pointer to the local structure. Finally, it calls
 *   check_kernel_call_success_10459d88 on param_1+0x60 and returns the result of the
 *   initial check.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_msg_task.h"
#include "ae_register_writer_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool init_buffer_and_dispatch_event_1050bfae(int param_1,uint16_t *param_2)

{
  struct {
    int iStack_1c;
    int * piStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  int iVar1;
  uint32_t *puVar2;
  struct {   /* stock frame layout: SP-0x50 .. SP-0x1e (0x32 bytes) */
    uint32_t auStack_50[2];
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint8_t uStack_40;
    uint8_t uStack_3f;
    uint8_t _pad_3e[2];
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
  
  uint8_t tail_[2];
} _cfg_50;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  iVar1 = arw_get_value_if_flag_set_10514eb4(*(uint32_t *)(param_1 + 0x28));
  if (iVar1 != 0) {
    _cfg_50.uStack_24 = 0;
    _cfg_50.uStack_22 = 0x80;
    _cfg_50.uStack_20 = 0x80;
    (*(int *)&_cfg_50.auStack_50[0]) = iVar1 + 0x6e8;
    _cfg_50.uStack_40 = 1;
    _cfg_50.uStack_3f = 0;
    _cfg_50.uStack_3c = 0;
    _cfg_50.uStack_38 = 0;
    _cfg_50.uStack_34 = 0;
    _cfg_50.uStack_30 = 0;
    _cfg_50.uStack_2c = 0;
    _cfg_50.uStack_28 = 0;
    _cfg_50.auStack_50[1] = *(uint32_t *)(param_2 + 4);
    _cfg_1c.piStack_18 = (int *)&_cfg_50.auStack_50[0];
    _cfg_50.uStack_48 = param_2[2];
    _cfg_50.uStack_46 = param_2[3];
    _cfg_50.uStack_44 = *param_2;
    _cfg_50.uStack_42 = param_2[1];
    _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
    _cfg_1c.uStack_14 = 0x1130001;
    _cfg_1c.iStack_1c = param_1 + 4;
    puVar2 = (uint32_t *)(param_1 + 0x68);
    _cfg_1c.uStack_10 = 0;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x40000);
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x50) + 8), &_cfg_1c.iStack_1c, 0x2);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 0x40000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x40000);
    *(uint32_t *)(param_2 + 6) = _cfg_50.uStack_3c;
    *(uint32_t *)(param_2 + 8) = _cfg_50.uStack_38;
    *(uint32_t *)(param_2 + 10) = _cfg_50.uStack_34;
    *(uint32_t *)(param_2 + 0xc) = _cfg_50.uStack_30;
    *(uint32_t *)(param_2 + 0xe) = _cfg_50.uStack_2c;
    *(uint32_t *)(param_2 + 0x10) = _cfg_50.uStack_28;
    virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  return iVar1 != 0;
}
