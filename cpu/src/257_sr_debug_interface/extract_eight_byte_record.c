/* @k10d extract_eight_byte_record @ 0x104f3484
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Allocates a temporary object, populates it via a helper, and copies eight bytes of its
 *   state into a destination buffer.
 * summary:
 *   The function retrieves a pointer from cpucom_channel_mgr_get_instance and reads an
 *   offset at +0x24. It initializes a local object (cls_105a5d5c) and calls
 *   cpucom_batt_send_cmd with that offset and a pointer derived from param_1. If
 *   successful, it processes the object through eventflag_wai_flg and eventflag_clr_flg,
 *   then calls cpucom_batt_get_info. Finally, it extracts eight individual bytes
 *   from the object using a series of getter functions (cpucom_batt_get_active_level through
 *   cpucom_batt_get_body_load_ad) and writes them sequentially to param_2. The local
 *   object is deleted before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "cpucom_batt_channel.h"
#include "cpucom_batt_info.h"
#include "cpucom_channel_mgr.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void extract_eight_byte_record(int param_1,uint8_t *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint8_t uVar3;
  int iVar4;
  cls_105a5d5c acStack_18 [3];
  uint32_t uStack_c;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  iVar4 = *(int *)(iVar1 + 0x24);
  cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_18));
  uStack_c = 0;
  iVar1 = cpucom_batt_send_cmd((CpucomBattChannel *)(uintptr_t)((int *)(iVar4)),(char *)(param_1 + 4),(int)(0),(uint8_t)(0));
  if (iVar1 != 0) {
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x28)), 8, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x28)), uStack_c);
    cpucom_batt_get_info((CpucomBattChannel *)(uintptr_t)(iVar4),acStack_18);
    uVar2 = cpucom_batt_get_active_level((CpucomBattInfo *)(uintptr_t)(acStack_18));
    *param_2 = (char)uVar2;
    uVar2 = cpucom_batt_get_active_noload_ad((CpucomBattInfo *)(uintptr_t)(acStack_18));
    param_2[1] = (char)uVar2;
    uVar2 = cpucom_batt_get_active_load_ad((CpucomBattInfo *)(uintptr_t)(acStack_18));
    param_2[2] = (char)uVar2;
    uVar3 = cpucom_batt_get_kind((CpucomBattInfo *)(uintptr_t)((int *)acStack_18));
    param_2[3] = uVar3;
    uVar2 = cpucom_batt_has_kind_flag((CpucomBattInfo *)(uintptr_t)((int *)acStack_18));
    param_2[4] = (char)uVar2;
    uVar3 = cpucom_batt_get_body_level((CpucomBattInfo *)(uintptr_t)((int *)acStack_18));
    param_2[5] = uVar3;
    uVar3 = cpucom_batt_get_body_noload_ad((CpucomBattInfo *)(uintptr_t)((int *)acStack_18));
    param_2[6] = uVar3;
    uVar3 = cpucom_batt_get_body_load_ad((CpucomBattInfo *)(uintptr_t)((int *)acStack_18));
    param_2[7] = uVar3;
  }
  cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_18),2);
  return;
}
