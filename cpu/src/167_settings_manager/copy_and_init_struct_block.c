/* @k10d copy_and_init_struct_block @ 0x1047ba52
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 16-byte block from a helper result into a struct and initializes related
 *   fields.
 * summary:
 *   Checks a value at param_1+0x48, then calls query_status_and_fill_result to obtain 16
 *   bytes which are copied into param_1+0x74 and then forwarded to a sub-object at
 *   param_1+0x70+0xc. It initializes a local 16-byte buffer to zero, calls
 *   alloc_and_init_small_struct_1045c524 with a constant, and performs several small helper
 *   calls (dcf_settings_proxy_get_instance, dcf_settings_proxy_is_file_num_mem_on,
 *   dcf_settings_proxy_is_color_srgb, dcf_settings_proxy_is_folder_date_mode) to populate local variables.
 *   Finally it calls call_helper_with_field_0x1c, stores the result and a boolean flag into
 *   the sub-object, and calls dcf_settings_proxy_set_slot_value. The function appears to be
 *   a setup/initialization routine for a data structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_168.h"
#include "capture_state_mgr_276.h"
#include "calendar_date.h"
#include "dcf_settings_proxy.h"
#include "fat_drive_desc.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "imaging_ctx_ops.h"
#include "settings_core_ops_d.h"

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void copy_and_init_struct_block(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint8_t *puVar4;
  uint8_t auStack_54 [16];
  uint8_t *apuStack_30 [4];
  struct {   /* one 16-byte object (stock r14-0x18): init_small_struct_or_alloc fills +0..+0x0D */
    uint8_t auStack_20[2];
    uint8_t _pad2[2];
    uint16_t *puStack_1c;
    uint8_t uStack_18;
    uint8_t _pad9;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint8_t _pade[2];
  } _cfg_20;
  uint16_t auStack_10 [4];
  
  puVar4 = auStack_54;
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if (iVar1 != 0) {
    alloc_zeroed_struct_104ce600((uint32_t *)(apuStack_30 + 1));
    iVar1 = query_status_and_fill_result(param_1, (uint32_t *)(apuStack_30 + 1));
    if (iVar1 != 0) {
      iVar1 = 0xc;
      do {
        iVar3 = iVar1 + -4;
        *(uint32_t *)(iVar3 + param_1 + 0x74) = *(uint32_t *)((int)apuStack_30 + iVar1);
        iVar1 = iVar3;
      } while (iVar3 != 0);
      iVar3 = 0x14;
      iVar1 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
      do {
        iVar3 = iVar3 + -4;
        *(uint32_t *)(iVar3 + iVar1) = *(uint32_t *)(iVar3 + param_1 + 0x74);
      } while (iVar3 != 0);
      puVar4[3] = 0;
      puVar4[7] = 0;
      puVar4[0xb] = 0;
      puVar4[0xf] = 0;
      calendar_date_new(auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar4[3],puVar4[7],puVar4[0xb],puVar4[0xf]);
      iVar3 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
      rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar3 + 4)), auStack_10);
      apuStack_30[0] = &_cfg_20.auStack_20[0];
      init_small_struct_or_alloc(_cfg_20.auStack_20);
      _cfg_20.puStack_1c = auStack_10;
      _cfg_20.auStack_20[0] = dcf_settings_proxy_is_file_num_mem_on((DcfSettingsProxy *)(uintptr_t)dcf_settings_proxy_get_instance());
      _cfg_20.auStack_20[1] = dcf_settings_proxy_is_color_srgb((DcfSettingsProxy *)(uintptr_t)dcf_settings_proxy_get_instance());
      _cfg_20.uStack_18 = dcf_settings_proxy_is_folder_date_mode((DcfSettingsProxy *)(uintptr_t)dcf_settings_proxy_get_instance());
      _cfg_20.uStack_14 = 0;
      _cfg_20.uStack_16 = 0;
      iVar3 = call_helper_with_field_0x1c(*(int *)(param_1 + 0x50),(char *)apuStack_30[0]);
      *(int *)(iVar1 + 0x10) = iVar3;
      *(bool *)(iVar1 + 0xc) = iVar3 != 0;
      uVar2 = dcf_settings_proxy_get_instance();
      dcf_settings_proxy_set_slot_value((DcfSettingsProxy *)(uintptr_t)uVar2,*(uint32_t *)(param_1 + 0x68),iVar3);
      *(uint32_t *)(param_1 + 0x34) = 0;
      free_if_flag_set_1051d1de(apuStack_30[0],2);
      calendar_date_delete(auStack_10,2);
    }
    free_if_flag_set_104ce624(apuStack_30 + 1,2);
  }
  return;
}
