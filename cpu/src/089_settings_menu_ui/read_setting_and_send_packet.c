/* @k10d read_setting_and_send_packet @ 0x103f6a3c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 089_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Reads a conditional setting value and transmits it along with 8 bytes of object data
 *   via helper functions.
 * summary:
 *   The function retrieves a setting (0x96) from the object's context. Based on whether
 *   that setting is 1, it selects a secondary setting (0xa6 or 0xa5) and a tertiary setting
 *   (0xa8 or 0xa7). It then calls rtc_clock_get_home_time with these values and a flag
 *   indicating if the tertiary setting is non-zero. Finally, it copies 8 bytes from offset
 *   0x2a of the input object to the stack and passes them to
 *   rtc_clock_hw_read_time and free_heap_if_flag_set_1045c56c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "calendar_date.h"
#include "camera_settings_store.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"

void read_setting_and_send_packet(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  uint8_t auStack_10 [8];
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 8)),0x96);
  if (iVar1 == 1) {
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 8)),0xa6);
    iVar1 = 0xa8;
  }
  else {
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 8)),0xa5);
    iVar1 = 0xa7;
  }
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 8)),iVar1);
  iVar3 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();

  rtc_clock_get_home_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar3 + 4)), (uint16_t *)(param_1 + 0x2a), uVar2, iVar1 != 0);
  iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  iVar3 = *(int *)(iVar1 + 4);
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -1;
    auStack_10[iVar4] = *(uint8_t *)(iVar4 + param_1 + 0x2a);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  rtc_clock_hw_read_time((RtcClock *)(uintptr_t)(iVar3), auStack_10);
  calendar_date_delete(auStack_10,2);
  return;
}
