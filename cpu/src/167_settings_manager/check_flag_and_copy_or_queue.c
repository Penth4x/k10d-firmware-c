/* @k10d check_flag_and_copy_or_queue @ 0x1047afb6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a flag object; if set, copies 6 bytes and calls a virtual method, otherwise
 *   allocates a struct and stores pointers.
 * summary:
 *   The function first calls init_object_with_three_queries. It then checks a flag using
 *   twai_flg_obj with a specific address and value. If the flag is true, it copies 6 bytes
 *   from param_1+0x48 to param_4, initializes a stack buffer, and invokes virtual slot 2 on
 *   param_2 with ID 0x10036. If the flag is false, it allocates memory via
 *   alloc_dynamic_array_header, stores param_2 and param_4 into the allocated structure,
 *   and calls rtos_msg_task_send.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_168.h"
#include "settings_handle_mgr.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "dcf_reply_buf.h"

void check_flag_and_copy_or_queue(int param_1,int *param_2,uint32_t param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  /* stock frame offsets 0x20..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_20[5];
    uint32_t uStack_c;
  } frame_;
  init_object_with_three_queries((int)(param_1)/* B-3: stock r4 = param_1 */);
  frame_.uStack_c = 0;
  bVar1 = rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 0x80000003/*SDRAM*/, (uint32_t *)(void *)(&frame_.uStack_c), iRam105a2af4);
  if (bVar1) {
    iVar2 = 6;
    do {
      iVar2 = iVar2 + -1;
      *(uint8_t *)(iVar2 + param_4) = *(uint8_t *)(iVar2 + param_1 + 0x48);
    } while (iVar2 != 0);
    dcf_reply_buf_new((DcfReplyBuf *)frame_.auStack_20);
    frame_.auStack_20[0] = 0;
    (((vtbl_entry*)(*param_2))[2].fn)
              ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x10036,frame_.auStack_20);
    dcf_reply_buf_delete((DcfReplyBuf *)frame_.auStack_20,2);
  }
  else {
    iVar2 = (uintptr_t)(alloc_dynamic_array_header(0,1));
    *(int **)(iVar2 + 8) = param_2;
    *(uint32_t *)(iVar2 + 4) = 0x200000;
    **(int **)(iVar2 + 0xc) = param_4;
    rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar2, 0x2);
  }
  return;
}
