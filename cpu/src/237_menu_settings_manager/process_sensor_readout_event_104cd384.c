/* @k10d process_sensor_readout_event_104cd384 @ 0x104cd384
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_288.h"
#include "state_struct_utils_229.h"
#include "display_channel_manager.h"
#include "playback_image_catalog.h"
#include "aligned_pool_buf.h"
#include "sensor_pipeline_ops.h"
#include "config_mgr_ops.h"
#include "ae_metering_ops.h"

void process_sensor_readout_event_104cd384(int param_1)

{
  uint16_t uVar1;
  uint16_t uVar2;
  uint32_t uVar3;
  void *pvVar4;
  char cVar10;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  bool bVar11;
  int iVar12;
  int *piVar13;
  uint32_t auStack_30[1];
  
  piVar13 = (int *)auStack_30;
  *(uint32_t *)(param_1 + 0x210) = 0xc0016;
  pvVar4 = (void *)empty_stub_1052d61a((uint32_t)(*(uint32_t *)(param_1 + 0x1e0)));
  iVar12 = *(int *)((int)pvVar4 + 8);
  if (((iVar12 == 2) || (iVar12 == 3)) && (cVar10 = cm_read_byte_at_offset_104c2842(pvVar4,3), cVar10 != '\0')) {
    piVar5 = (int *)cls_1059e05c_new((cls_1059e05c *)0x0);
    iVar6 = FUN_1052d6a8((int)(*(uint32_t *)(param_1 + 0x1e0)));
    iVar7 = FUN_1052d6a0((int)(*(uint32_t *)(param_1 + 0x1e0)));
    iVar6 = lookup_table_entry(piVar5,iVar6,iVar7);
    iVar7 = return_0x8000_stub_1042682e((uint32_t)(piVar5));
    iVar8 = return_0x2000_stub_10426834((uint32_t)(piVar5));
    if (piVar5 != (int *)0x0) {
      (((vtbl_entry*)(*piVar5))[1].fn)((int)*(short *)(*piVar5 + 8) + (int)piVar5,3);
    }
    *piVar13 = (int)pvVar4;
    iVar6 = am_query_setting_status_code(param_1,iVar8,iVar7,iVar6,*piVar13);
    if (iVar6 == 0) {
      return;
    }
    *(uint32_t *)(param_1 + 0x214) = 10;
    iVar6 = **(int **)(param_1 + 0x1c);
    (((vtbl_entry*)(iVar6))[2].fn)
              ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar6))[2].adj,
               *(uint32_t *)(param_1 + 0x210),10);
    iVar6 = FUN_1052d61c((int)(*(uint32_t *)(param_1 + 0x1e0)));
    if ((*(int *)(iVar6 + 4) == 0) && (iVar6 = sp_process_sensor_readout_status(param_1), iVar6 == 0)) {
      return;
    }
    playback_catalog_clear_cached_entries((PlaybackImageCatalog *)(uintptr_t)(*(int *)(param_1 + 0x48)));
    iVar6 = 1;
    if (iVar12 == 3) {
      iVar6 = 5;
    }
    else {
      iVar12 = cm_FUN_104c284c((int)(pvVar4), (int)(3));
      if (*(int *)(iVar12 + 0x1c) == 2) {
        iVar6 = 3;
      }
    }
    write_struct_fields_to_target_1052d6d8(*(uint32_t *)(param_1 + 0x1e0));
    iVar12 = get_or_create_singleton_object_1050b118();
    iVar7 = FUN_1052d61c((int)(*(uint32_t *)(param_1 + 0x1e0)));
    uVar9 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)(iVar7));
    uVar3 = FUN_1052d626((int)(*(uint32_t *)(param_1 + 0x1e0)));
    *piVar13 = uVar3;
    bVar11 = initialize_sensor_object_from_config(iVar12,iVar6,uVar9,0,*piVar13);
    if (bVar11) {
      uVar1 = *(uint16_t *)((int)pvVar4 + 4);
      uVar2 = *(uint16_t *)((int)pvVar4 + 6);
      iVar12 = read_struct_field_at_index_104c2890(pvVar4,0);
      iVar6 = playback_catalog_scan_media_entries((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),0,0xffffffff);
      if (iVar6 != 0) {
        if (iVar12 == 1) {
          iVar12 = 0;
LAB_104cd586:
          if (iVar12 != 0) {
LAB_104cd58a:
            iVar6 = playback_catalog_read_buffered_entries((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),iVar12);
          }
        }
        else {
          if (iVar12 == 8) {
            iVar12 = 2;
            goto LAB_104cd586;
          }
          if (iVar12 == 3) {
            iVar12 = 3;
            goto LAB_104cd586;
          }
          if (iVar12 == 6) {
            iVar12 = 1;
            goto LAB_104cd58a;
          }
        }
        if ((iVar6 != 0) &&
           (iVar12 = playback_catalog_bind_slot((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),uVar1,uVar2), iVar12 != 0)) {
          uVar3 = 1;
          goto code_r0x104cd5c0;
        }
      }
    }
  }
  uVar3 = 0;
code_r0x104cd5c0:
  *(uint32_t *)(param_1 + 0x214) = uVar3;
  return;
}
