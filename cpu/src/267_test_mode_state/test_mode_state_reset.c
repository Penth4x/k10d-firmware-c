/* @k10d test_mode_state_reset @ 0x1050678c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed init_capture_state_struct)
 * unit: 267_test_mode_state (unit names are model-proposed)
 * purpose:
 *   Initializes a large capture state structure by populating fields from singleton objects
 *   and copying a 64-byte block from SDRAM.
 * summary:
 *   The function takes a pointer to a state structure and initializes it by calling six
 *   helper functions (FUN_1045exxx) that write to specific offsets (0x114, 0xfc, 0x1c,
 *   0xb0, 0xa4). It refreshes a settings working copy and copies a 64-byte block from a
 *   fixed SDRAM address (0x8001e720) to an offset within the structure. Finally, it
 *   initializes a small local object and stores three values from it into the structure at
 *   offsets 0x4d4, 0x4d8, and 0x4da.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_blocks_b.h"
#include "camera_model_info.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "cpucom_batt_channel.h"
#include "cpucom_status_channel.h"
#include "cpucom_channel_mgr.h"

void test_mode_state_reset(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint16_t uVar3;
  int iVar4;
  int iVar5;
  uint8_t uStack_9;
  
                    /* Purpose: Test mode state reset (shared helper for handlers 0-3, 5). Resets
                       capture state machine: calls 6 FUN_1045exxx functions (state clear/notify),
                       nv_settings_subsystem_get_instance + nv_settings_mgr_get_module(0, __frv_reg_unset(5)) (SR reset), copies 0x40 bytes
                       from FUN_10436eda() to [obj+0x4d0] (default config block), reads 3 values via
                       FUN_104592xx (sensor params â [obj+0x4d4/0x4d8/0x4da]), sets up callback
                       args on stack.\nParams: param_1 = state object base (caller_r8 +
                       0x148).\nReturns: void. */
  iVar1 = cpucom_channel_mgr_get_instance();
  iVar4 = *(int *)(iVar1 + 0x1c);
  iVar1 = cpucom_channel_mgr_get_instance();
  iVar5 = *(int *)(iVar1 + 0x24);
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(iVar4),(char *)((int)param_1 + 0x114));
  cpucom_status_get_pkt_a((CpucomStatusChannel *)(uintptr_t)(iVar4),(char *)((int)param_1 + 0xfc));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(iVar4),param_1);
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(iVar4),(char *)((int)param_1 + 0x1c));
  cpucom_status_get_pkt_j((CpucomStatusChannel *)(uintptr_t)(iVar4),(char *)((int)param_1 + 0xb0));
  cpucom_status_get_pkt_n((CpucomStatusChannel *)(uintptr_t)(iVar4),(char *)((int)param_1 + 0xa4));
  iVar1 = camera_settings_mgr_get_instance();
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(iVar1 + 8)));
  iVar1 = camera_settings_mgr_get_instance();
  camera_settings_store_copy_working_copy((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(iVar1 + 8)),(int)param_1 + 0x164);
  iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)), (char *)((int)param_1 + 0x4a8));
  cpucom_batt_get_info((CpucomBattChannel *)(uintptr_t)(iVar5),(char *)((int)param_1 + 0x4b0));
  *(uint32_t *)((int)param_1 + 0x500) = 0;
  *(uint32_t *)((int)param_1 + 0x504) = 0;
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(void **)(iVar1 + 4),0);
  iVar4 = *(int *)((int)param_1 + 0x4d0);
  iVar1 = return_sram_address_0x8001e720();
  iVar5 = 0x40;
  do {
    iVar5 = iVar5 + -4;
    *(uint32_t *)(iVar5 + iVar4) = *(uint32_t *)(iVar5 + iVar1);
  } while (iVar5 != 0);
  camera_model_info_new((int)&uStack_9);
  uVar2 = camera_model_info_get_hw_rev((uint32_t)(&uStack_9));
  *(uint32_t *)((int)param_1 + 0x4d4) = uVar2;
  uVar3 = camera_model_info_get_fw_major();
  *(uint16_t *)((int)param_1 + 0x4d8) = uVar3;
  uVar3 = camera_model_info_get_fw_minor((uint32_t)(&uStack_9));
  *(uint16_t *)((int)param_1 + 0x4da) = uVar3;
  camera_model_info_delete(&uStack_9,2);
  return;
}
