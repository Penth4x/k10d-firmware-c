/* @k10d copy_block_and_dispatch_or_queue @ 0x1047b202
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_168.h"
#include "settings_handle_mgr.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "dcf_reply_buf.h"

void copy_block_and_dispatch_or_queue(int param_1,int *param_2,uint32_t param_3,int param_4)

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
    iVar2 = 0x14;
    do {
      iVar2 = iVar2 + -4;
      *(uint32_t *)(iVar2 + param_4) = *(uint32_t *)(iVar2 + param_1 + 0x74);
    } while (iVar2 != 0);
    dcf_reply_buf_new((DcfReplyBuf *)frame_.auStack_20);
    frame_.auStack_20[0] = 0;
    (((vtbl_entry*)(*param_2))[2].fn)
              ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x1000f,frame_.auStack_20);
    dcf_reply_buf_delete((DcfReplyBuf *)frame_.auStack_20,2);
  }
  else {
    iVar2 = (uintptr_t)(alloc_dynamic_array_header(0,1));
    *(int **)(iVar2 + 8) = param_2;
    *(uint32_t *)(iVar2 + 4) = 0x10000;
    **(int **)(iVar2 + 0xc) = param_4;
    rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar2, 0x1);
  }
  return;
}
