/* @k10d cls_105d51fc_new @ 0x10507150
 * name: verified (structural evidence: heap_alloc(0x330) when NULL; stores vtable 0x105d51fc; returns param_1)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d51fc (vtable 0x105d51fc, 0x330 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x330) when NULL; stores vtable 0x105d51fc; returns param_1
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

uint32_t * cls_105d51fc_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x330), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)(param_1 + 2));
    *param_1 = 0x105d51fc/*ROM*/;
    param_1[1] = 0x105d5234/*ROM*/;
    param_1[6] = 0x105d524c/*ROM*/;
    get_lens_fw_update_status((char *)param_1 + 0x24, 2, 0x34, (vec_ctor_fn)alloc_and_zero_struct_10508a50);
    param_1[0x23] = 0;
    param_1[0x24] = 0;
    dcf_file_info_new((DcfFileInfo *)(param_1 + 0x25));
    fat_dev_ctx_new((FatDevCtx *)(uintptr_t)((cls_105aae7c *)(param_1 + 0x71)));
    exif_image_slot_table_new((ExifImageSlotTable *)(uintptr_t)(param_1 + 0xb9));
    param_1[0xbf] = 0;
    param_1[0xc0] = 0;
    param_1[0xc1] = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(param_1 + 0xc2)));
    param_1[0xc4] = 0;
    param_1[0xc5] = 0;
    param_1[0xc6] = 0;
    *(uint8_t *)(param_1 + 199) = 0;
    *(uint8_t *)((int)param_1 + 0x31d) = 0;
    param_1[200] = 0;
    param_1[0xc9] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0xca)));
  }
  return param_1;
}
