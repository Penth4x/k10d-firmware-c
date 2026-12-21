/* @k10d dispatch_event_via_virtual_slot_1050d12e @ 0x1050d12e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Builds a stack event structure and invokes virtual method slot 1 of a class object.
 * summary:
 *   The function retrieves a pointer from param_1+0x28 via arw_get_value_if_flag_set_10514eb4.
 *   If non-null, it constructs a stack-based structure containing fields from the retrieved
 *   object and param_2, then calls virtual_destructor_free_10428222 (virtual slot 1) with a
 *   pointer to this structure and the value 2. It also calls several other helpers
 *   (eventflag_clr_flg, rtos_msg_task_send, eventflag_wai_flg) with a pointer to
 *   param_1+0x68 and the constant 0x100000. Returns 1 on success, 0 if the initial lookup
 *   fails.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "ae_register_writer_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_event_via_virtual_slot_1050d12e(int param_1,void *param_2,int param_3)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t uVar3;
  struct {   /* stock frame layout: the callee reads past puStack_48 */
    uint32_t * puStack_48;
    void * pvStack_44;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint8_t pad_3a[2];
    uint32_t auStack_38[4];
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint8_t pad_1e[2];
    int iStack_1c;
    uint32_t ** ppuStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_48;
  
  iVar1 = arw_get_value_if_flag_set_10514eb4(*(uint32_t *)(param_1 + 0x28));
  uVar3 = 0;
  if (iVar1 != 0) {
    _cfg_48.ppuStack_18 = &_cfg_48.puStack_48;
    _cfg_48.uStack_40 = 0;
    _cfg_48.uStack_3e = 0x80;
    _cfg_48.uStack_3c = 0x80;
    _cfg_48.puStack_48 = (uint32_t *)(iVar1 + 0x704);
    if (param_3 != 0) {
      _cfg_48.uStack_22 = 0;
      _cfg_48.auStack_38[0] = *_cfg_48.puStack_48;
      _cfg_48.auStack_38[1] = *(uint32_t *)(iVar1 + 0x708);
      _cfg_48.auStack_38[2] = *(uint32_t *)(iVar1 + 0x70c);
      _cfg_48.auStack_38[3] = *(uint32_t *)(iVar1 + 0x710);
      _cfg_48.uStack_28 = *(uint16_t *)(iVar1 + 0x714);
      _cfg_48.uStack_26 = *(uint16_t *)(iVar1 + 0x6a8);
      _cfg_48.uStack_24 = *(uint16_t *)(iVar1 + 0x718);
      _cfg_48.uStack_20 = *(uint16_t *)(iVar1 + 0x6a6);
      _cfg_48.puStack_48 = &_cfg_48.auStack_38[0];
    }
    _cfg_48.puStack_c = &DAT_1059e4d0/*ROM*/;
    _cfg_48.uStack_14 = 0x900001;
    _cfg_48.iStack_1c = param_1 + 4;
    puVar2 = (uint32_t *)(param_1 + 0x68);
    _cfg_48.uStack_10 = 0;
    _cfg_48.pvStack_44 = param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x100000);
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x54) + 8), &_cfg_48.iStack_1c, 0x2);
    uVar3 = 1;
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 0x100000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x100000);
    virtual_destructor_free_10428222(&_cfg_48.iStack_1c,2);
  }
  return uVar3;
}
