/* @k10d init_object_with_three_queries @ 0x1047c7a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries three values from a helper object and stores them in the target struct if all
 *   are non-zero.
 * summary:
 *   The function first calls eventflag_wai_flg with a pointer to offset 0x2c of the input
 *   object. If that call fails, it proceeds to call dcf_settings_proxy_get_instance to get
 *   a handle, then calls dcf_settings_proxy_get_slot_field_a,
 *   dcf_settings_proxy_get_slot_field_b, and dcf_settings_proxy_get_slot_field_c with that
 *   handle and a value from offset 0x68. If all three results are non-zero, it sets several
 *   byte flags at offsets 0x48-0x49 and stores the three results at offsets 0x74, 0x78, and
 *   0x7c. It also calls dcf_settings_proxy_get_slot_state and stores the result at 0x84. Finally,
 *   it calls set_flg_obj on the pointer at offset 0x2c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "dcf_settings_proxy.h"

void init_object_with_three_queries(int param_1)

{
  uint32_t *puVar1;
  bool bVar6;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint32_t uStack_c;
  
  uStack_c = 0;
  puVar1 = (uint32_t *)(param_1 + 0x2c);
  bVar6 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 2, (uint32_t *)(void *)(&uStack_c), iRam105a2af4);
  if (!bVar6) {
    iVar2 = dcf_settings_proxy_get_instance();
    iVar3 = dcf_settings_proxy_get_slot_field_a((DcfSettingsProxy *)(uintptr_t)iVar2,*(uint32_t *)(param_1 + 0x68));
    iVar4 = dcf_settings_proxy_get_slot_field_b((DcfSettingsProxy *)(uintptr_t)iVar2,*(uint32_t *)(param_1 + 0x68));
    iVar5 = dcf_settings_proxy_get_slot_field_c((DcfSettingsProxy *)(uintptr_t)iVar2,*(uint32_t *)(param_1 + 0x68));
    if (((iVar3 != 0) && (iVar4 != 0)) && (iVar5 != 0)) {
      *(uint8_t *)(param_1 + 0x49) = 1;
      *(uint8_t *)(param_1 + 0x4c) = 0;
      *(uint8_t *)(param_1 + 0x4b) = 1;
      *(uint8_t *)(param_1 + 0x48) = 1;
      *(uint8_t *)(param_1 + 0x4a) = 0;
      *(int *)(param_1 + 0x74) = iVar3;
      *(int *)(param_1 + 0x78) = iVar4;
      *(int *)(param_1 + 0x7c) = iVar5;
      iVar2 = dcf_settings_proxy_get_slot_state((DcfSettingsProxy *)(uintptr_t)iVar2,*(uint32_t *)(param_1 + 0x68));
      *(int *)(param_1 + 0x84) = iVar2;
      *(bool *)(param_1 + 0x80) = iVar2 != 0;
      rtos_event_flag_set((RtosEventFlag *)(void *)(puVar1), 0x1);
    }
    rtos_event_flag_set((RtosEventFlag *)(void *)(puVar1), 0x2);
  }
  return;
}
