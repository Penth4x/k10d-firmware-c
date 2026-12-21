/* @k10d cls_105d51fc_delete @ 0x10507246
 * name: verified (structural evidence: stores vtable 0x105d51fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d51fc (vtable 0x105d51fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d51fc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_msg_task.h"
#include "exif_image_slot_table.h"
#include "dcf_file_info.h"
#include "fat_dev_ctx.h"

void cls_105d51fc_delete(cls_105d51fc *param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_14[2];
  
  puVar1 = (uint32_t *)auStack_14;
  if (param_1 != (cls_105d51fc *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d51fc/*ROM*/);
    param_1->field_0x4 = 0x105d5234/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d524c/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x328), 2);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x308, 2);
    exif_image_slot_table_delete((ExifImageSlotTable *)(uintptr_t)(&param_1->field_0x2e4),2);
    fat_dev_ctx_delete((FatDevCtx *)(uintptr_t)((cls_105aae7c *)&param_1->field_0x1c4), 2);
    dcf_file_info_delete((DcfFileInfo *)&param_1->field_0x94,2);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x24 + (uint32_t)param_1,0x2,0x34,(void *)free_object_if_flag_set_10508ac0,0);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
