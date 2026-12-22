/* @k10d cls_105aa8bc_delete @ 0x1047aa2e
 * name: verified (structural evidence: stores vtable 0x105aa8bc to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa8bc (vtable 0x105aa8bc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa8bc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "dcf_reply_buf.h"
#include "dcf_req_handler.h"
#include "fat_dev_ctx.h"
#include "fat_drive_desc.h"
#include "imaging_ctx_ops.h"

void cls_105aa8bc_delete(cls_105aa8bc *param_1, uint param_2)

{
  if (param_1 != (cls_105aa8bc *)0x0) {
    param_1->field_0x0 = 0x105aa8bc/*ROM*/;
    param_1->field_0x14 = 0x105aa9a4/*ROM*/;
    param_1->field_0x20 = 0x105aa9c4/*ROM*/;
    fat_dev_ctx_delete((FatDevCtx *)(uintptr_t)((cls_105aae7c *)((char *)param_1 + 0x88)), 2);
    destroy_and_maybe_free_object(((char *)param_1 + 0x74),2);
    fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(((char *)param_1 + 0x48)), 2);
    dcf_reply_buf_delete((DcfReplyBuf *)((char *)param_1 + 0x34),2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x2c)), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x24)), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    rtos_msg_task_delete((RtosMsgTask *)(void *)((char *)param_1 + 0x4),0);
    dcf_req_handler_delete((DcfReqHandler *)&param_1->base_105aacd8,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
