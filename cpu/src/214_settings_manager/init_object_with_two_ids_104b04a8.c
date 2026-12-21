/* @k10d init_object_with_two_ids_104b04a8 @ 0x104b04a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_session.h"
#include "settings_snapshot.h"
#include "settings_dispatcher_mgr.h"

void init_object_with_two_ids_104b04a8(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  iVar1 = (uint32_t)(uintptr_t)settings_disp_mgr_get_instance();
  uVar3 = *(uint32_t *)(iVar1 + 4);
  uVar2 = (uint32_t)settings_snap_new((SettingsSnapshot *)(uintptr_t)((uint32_t *)0x0));
  *(uint32_t *)((int)param_1 + 4) = uVar2;
  iVar1 = (int)cls_105d8b38_new(0);
  *(int *)((int)param_1 + 8) = iVar1;
  *(uint32_t *)(iVar1 + 8) = *(uint32_t *)((int)param_1 + 4);
  *(uint32_t *)(*(int *)((int)param_1 + 8) + 0x10) = uVar3;
  uVar2 = (uint32_t)(uintptr_t)usb_msc_session_get_instance();
  usb_msc_session_set_ext_arg((UsbMscSession *)(uintptr_t)(uVar2),*(uint32_t *)((int)param_1 + 8));
  return;
}
