/* @k10d query_setting_status_code @ 0x104c9d20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 235_settings_menu (unit names are model-proposed)
 * purpose:
 *   Queries a setting value via playback_catalog_query_state_and_flag and maps the result to a status
 *   code (0, 1, 4, or 5).
 * summary:
 *   If param_5 is zero, it refreshes the settings working copy and reads setting ID 0xc2.
 *   It then calls playback_catalog_query_state_and_flag with a computed offset
 *   (param_2+param_3+param_4) and two output variables. Based on the return value and
 *   output variables, it sets a status field at param_1+0x214 to 0, 4, or 5, and returns 0
 *   or 1. If param_5 is non-zero, it calls read_struct_field_at_index_104c2890 with a
 *   pointer from param_1+0xd8 and argument 6.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"

uint32_t query_setting_status_code(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  uint8_t *puVar4;
  int iFlagSrc;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_24[4];
    uint8_t pad_0_[16];
    int iStack_10;
    uint8_t pad_1_[3];
    char cStack_9;
  } frame_;
  puVar4 = frame_.auStack_24;
  puVar3 = (uint32_t *)frame_.auStack_24;
  if (param_5 == 0) {
    iVar1 = camera_settings_mgr_get_instance();
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(iVar1 + 0x14)));
    iVar1 = camera_settings_mgr_get_instance();
    iFlagSrc = (int)setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(iVar1 + 0x14)),0xc2);
    puVar3 = (uint32_t *)puVar4;
  }
  else {
    iFlagSrc = read_struct_field_at_index_104c2890(*(void **)(param_1 + 0xd8),6);
    if (iFlagSrc == 1) {
      iFlagSrc = 0;
    }
    else if (iFlagSrc == 2) {
      iFlagSrc = 1;
    }
  }
  iVar1 = playback_catalog_query_media_slot5((PlaybackImageCatalog *)(uintptr_t)(*(int *)(param_1 + 0x48)),(uint32_t)(iFlagSrc != 0));
  frame_.iStack_10 = 0;
  frame_.cStack_9 = '\0';
  uVar2 = *(uint32_t *)(param_1 + 0x48);
  *puVar3 = 0;
  iVar1 = playback_catalog_query_state_and_flag((PlaybackImageCatalog *)(uintptr_t)(uVar2),&frame_.iStack_10,&frame_.cStack_9,iVar1 + param_4 + param_3 + param_2,*puVar4);
  if (iVar1 == 0) {
    *(uint32_t *)(param_1 + 0x214) = 0;
    uVar2 = 0;
  }
  else if (frame_.iStack_10 == 0) {
    uVar2 = 5;
    if (frame_.cStack_9 == '\0') {
      uVar2 = 4;
    }
    *(uint32_t *)(param_1 + 0x214) = uVar2;
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}
