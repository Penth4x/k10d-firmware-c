/* @k10d populate_object_from_globals @ 0x104ef938
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Fills a 0x4c-byte object structure with values retrieved from several global state
 *   accessors.
 * summary:
 *   The function writes multiple 32-bit values into the object pointed to by param_1 at
 *   offsets 0xc through 0x44. It retrieves these values by calling
 *   cpucom_channel_mgr_get_instance (five times),
 *   cpucom_cam_ctrl_mgr_instance, camera_settings_mgr_get_instance,
 *   media_root_mgr_get_instance, and get_or_init_heap_block. It also calls wait_flg_obj to
 *   initialize a sub-structure at offset 0x28 with a zero argument. The function returns 1
 *   upon completion.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "rtos_event_flag.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "camera_settings_mgr.h"
#include "media_root_mgr.h"
#include "cpucom_channel_mgr.h"

uint32_t populate_object_from_globals(cls_105c2e90 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x8 = *(uint32_t *)(iVar1 + 0x1c);
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x10 = *(uint32_t *)(iVar1 + 8);
  iVar1 = cpucom_cam_ctrl_mgr_instance();
  param_1->field_0x20 = *(uint32_t *)(iVar1 + 4);
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x14 = *(uint32_t *)(iVar1 + 0xc);
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x18 = *(uint32_t *)(iVar1 + 0x14);
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x1c = *(uint32_t *)(iVar1 + 0x20);
  iVar1 = camera_settings_mgr_get_instance();
  param_1->field_0xc = *(uint32_t *)(iVar1 + 8);
  iVar1 = media_root_mgr_get_instance();
  param_1->field_0x30 = *(uint32_t *)(iVar1 + 4);
  uVar2 = get_or_init_heap_block();
  param_1->field_0x44 = uVar2;
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x28), 0);
  return 1;
}
