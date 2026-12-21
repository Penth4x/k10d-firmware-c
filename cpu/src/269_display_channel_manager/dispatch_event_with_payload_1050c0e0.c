/* @k10d dispatch_event_with_payload_1050c0e0 @ 0x1050c0e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a stack-based event structure and dispatches it via a virtual method call.
 * summary:
 *   The function initializes a local structure with specific flags (0x20, 0xffffffff) and
 *   data derived from an object at param_1+0x28. It calls helper functions
 *   eventflag_clr_flg and eventflag_wai_flg with a size of 0x80000, likely for memory
 *   management or buffer setup. Finally, it invokes virtual method slot 1
 *   (virtual_destructor_free_10428222) on the constructed structure, passing a count of 2,
 *   and returns a boolean indicating if the initial lookup (arw_get_value_if_flag_set_10514eb4)
 *   succeeded.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_msg_task.h"
#include "ae_register_writer_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool dispatch_event_with_payload_1050c0e0(int param_1,uint32_t param_2,uint *param_3)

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
  struct {   /* stock frame layout: SP-0x3c .. SP-0x1c (0x20 bytes) */
    int iStack_3c;  /* +0x00 */
    uint16_t uStack_38;  /* +0x04 */
    uint16_t uStack_36;  /* +0x06 */
    uint16_t uStack_34;  /* +0x08 */
    uint8_t _pad_0a[2];  /* +0x0a */
    uint32_t uStack_30;  /* +0x0c */
    ushort uStack_2c;  /* +0x10 */
    uint16_t uStack_2a;  /* +0x12 */
    uint16_t uStack_28;  /* +0x14 */
    uint8_t _pad_16[2];  /* +0x16 */
    uint32_t uStack_24;  /* +0x18 */
    uint32_t uStack_20;  /* +0x1c */
  
  uint8_t tail_[4];
} _cfg_3c;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  iVar1 = arw_get_value_if_flag_set_10514eb4(*(uint32_t *)(param_1 + 0x28));
  if (iVar1 != 0) {
    _cfg_3c.uStack_2c = 0;
    _cfg_3c.uStack_2a = 0x20;
    _cfg_3c.uStack_28 = 0x20;
    _cfg_3c.uStack_24 = 0xffffffff;
    _cfg_3c.uStack_20 = 0xffffffff;
    _cfg_3c.iStack_3c = *(int *)(iVar1 + 0x708) +
                (uint)*(ushort *)(iVar1 + 0x718) * (uint)*(ushort *)(iVar1 + 0x6a6);
    _cfg_3c.uStack_38 = *(uint16_t *)(iVar1 + 0x718);
    _cfg_3c.uStack_36 = *(uint16_t *)(iVar1 + 0x714);
    _cfg_3c.uStack_34 = *(uint16_t *)(iVar1 + 0x6a8);
    _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
    _cfg_1c.piStack_18 = &_cfg_3c.iStack_3c;
    _cfg_1c.uStack_14 = 0xa00007;
    _cfg_1c.iStack_1c = param_1 + 4;
    puVar2 = (uint32_t *)(param_1 + 0x68);
    _cfg_1c.uStack_10 = 0;
    _cfg_3c.uStack_30 = param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x80000);
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x40) + 8), &_cfg_1c.iStack_1c, 0x2);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 0x80000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x80000);
    *param_3 = (uint)_cfg_3c.uStack_2c;
    virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  return iVar1 != 0;
}
