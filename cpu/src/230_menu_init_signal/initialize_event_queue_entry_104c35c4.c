/* @k10d initialize_event_queue_entry_104c35c4 @ 0x104c35c4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes an event queue entry structure and dispatches it via a virtual method.
 * summary:
 *   The function sets up a local structure on the stack containing the input parameters and
 *   a constant value 0xc00001. It calls several initialization routines (eventflag_clr_flg,
 *   rtos_msg_task_send, eventflag_wai_flg) on fields of the object pointed to by param_1.
 *   Finally, it invokes virtual method slot 1 of the class associated with DAT_1059e4d0,
 *   passing the initialized structure, likely to enqueue or process the event.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_state_ctrl_107.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t initialize_event_queue_entry_104c35c4(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0xc00001;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 4) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}
