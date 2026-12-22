/* @k10d submit_request_and_handle_result @ 0x1047b7e4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Submits a request built from object fields and handles success or failure outcomes.
 * summary:
 *   Checks a condition via fat_drive_desc_is_ready on the field at param_1+0x48. If true,
 *   builds a local struct using values from a pointer at param_1+0x70 and calls
 *   link_object_into_list_10477ee6 to submit the request. On success, sets a flag at
 *   param_1+0x34. On failure, calls cleanup/error handlers
 *   (allocate_and_init_buffer_1047a664, call_helper_with_offset_0x1c), potentially sets a
 *   flag at param_1+0x80, and manipulates a queue or list via
 *   dcf_settings_proxy_get_instance/5a/48. Finally, calls fat_geom_req_delete
 *   to finalize the local struct.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_settings_proxy.h"
#include "fat_drive_desc.h"
#include "fat_geom_req.h"
#include "settings_core_ops_d.h"

void submit_request_and_handle_result(int param_1)

{
  struct {   /* stock SP-0x20 .. SP-0x8 (0x18 bytes; fat_geom_req_new zeroes 0x18) */
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;  /* +0x0a */
    uint32_t pad_14;     /* +0x0c */
    uint32_t pad_10;     /* +0x10 */
    int iStack_c;        /* +0x14 */
  } _cfg_20;
  int iVar1;
  uint32_t uVar2;
  uint16_t *puVar3;
  
  iVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)(param_1 + 0x48));
  if (iVar1 != 0) {
    puVar3 = (uint16_t *)**(uint32_t **)(*(int *)(param_1 + 0x70) + 0xc);
    fat_geom_req_new((FatGeomReq *)(uintptr_t)(&_cfg_20.uStack_20));
    _cfg_20.iStack_c = param_1 + 0x20;
    _cfg_20.uStack_20 = 1;
    _cfg_20.uStack_1c = 1;
    _cfg_20.uStack_18 = *puVar3;
    _cfg_20.uStack_16 = puVar3[1];
    iVar1 = link_object_into_list_10477ee6(*(int *)(param_1 + 0x50),(int)&_cfg_20.uStack_20);
    if (iVar1 == 0) {
      *(uint32_t *)(param_1 + 0x34) = 1;
    }
    else {
      allocate_and_init_buffer_1047a664(*(uint32_t *)(param_1 + 0x54));
      iVar1 = call_helper_with_offset_0x1c(*(int *)(param_1 + 0x50));
      if (iVar1 != 0) {
        *(uint8_t *)(param_1 + 0x80) = 1;
      }
      iVar1 = dcf_settings_proxy_get_instance();
      iVar1 = dcf_settings_proxy_get_file_num((DcfSettingsProxy *)(uintptr_t)iVar1);
      if (0 < iVar1) {
        uVar2 = dcf_settings_proxy_get_instance();
        dcf_settings_proxy_set_file_num((DcfSettingsProxy *)(uintptr_t)uVar2,iVar1 - 1U & 0xffff);
      }
      *(uint32_t *)(param_1 + 0x34) = 0;
    }
    fat_geom_req_delete((FatGeomReq *)(uintptr_t)(&_cfg_20.uStack_20), 2);
  }
  return;
}
