/* @k10d process_sensor_readout_event_104ccbe0 @ 0x104ccbe0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Handles a sensor readout event by validating state, configuring readout parameters, and
 *   updating the status field at offset 0x214.
 * summary:
 *   The function checks the event type from a linked object (offset 0x1e0) and proceeds if
 *   it is 2 or 3. It initializes a local object, reads configuration values, and calls
 *   initialize_sensor_object_from_config to process the event. Depending on the result and
 *   flags at offsets 0x218/0x219, it updates the status word at offset 0x214 to 0, 1, 2, or
 *   3. It also performs arithmetic on 16-bit values (likely sensor timing or gain) using
 *   helpers like abs_uint32.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_288.h"
#include "state_struct_utils_229.h"
#include "display_channel_manager.h"
#include "gui_size.h"
#include "playback_image_catalog.h"
#include "playback_viewport.h"
#include "aligned_pool_buf.h"
#include "sensor_pipeline_ops.h"
#include "config_mgr_ops.h"
#include "runtime_lib_ops.h"
#include "sensor_pipe_cmd_ops.h"
#include "sensor_pipe_buf_ops.h"

void process_sensor_readout_event_104ccbe0(int param_1)

{
  byte bVar1;
  byte bVar2;
  uint32_t uVar3;
  int iVar4;
  uint32_t *puVar5;
  char cVar9;
  int iVar6;
  uint uVar7;
  bool bVar10;
  uint uVar8;
  uint64_t d_tmp;
  void **ppuVar11;
  int *piVar12;
  uint64_t uVar13;
  uint64_t uVar14;
  uint64_t uVar15;
  uint32_t auStack_540[1];
  int iStack_514;
  cls_105b9458 cStack_4e0;
  struct {   /* stock frame layout: the callee reads past auStack_2cc */
    uint32_t auStack_2cc[4];
    uint16_t uStack_2bc;
    uint16_t uStack_2ba;
    uint16_t uStack_2b8;
    uint16_t uStack_2b6;
    uint16_t uStack_2b4;
  
  uint8_t tail_[2];
} _cfg_2cc;
  uint32_t auStack_2b0[23];
  cls_105b9458 cStack_254;
  struct {   /* stock frame layout: the callee reads past auStack_40 */
    uint32_t auStack_40[4];
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint8_t pad_26[2];
    uint32_t auStack_24[4];
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    ushort uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_40;
  
  piVar12 = (int *)auStack_540;
  *(uint32_t *)(param_1 + 0x210) = 0xc0015;
  puVar5 = (uint32_t *)empty_stub_1052d61a((uint32_t)(*(uint32_t *)(param_1 + 0x1e0)));
  iVar4 = puVar5[2];
  if ((iVar4 == 2) || (iVar4 == 3)) {
    cVar9 = cm_read_byte_at_offset_104c2842(puVar5,3);
    if (cVar9 == '\0') {
      uVar3 = 0;
    }
    else {
      iVar6 = FUN_1052d61c((int)(*(uint32_t *)(param_1 + 0x1e0)));
      if ((*(int *)(iVar6 + 4) == 0) && (iVar6 = sp_process_sensor_readout_status(param_1), iVar6 == 0)) {
        return;
      }
      if (*(char *)(param_1 + 0x218) == '\0') {
        playback_catalog_clear_cached_entries((PlaybackImageCatalog *)(uintptr_t)(*(int *)(param_1 + 0x48)));
        cls_105b9458_new(&cStack_4e0);
        iVar6 = compute_buffer_size_and_init(&cStack_4e0,(uint32_t *)(param_1 + 0x1e8),2);
        if (iVar6 == 0) {
          uVar3 = 3;
          if (cStack_4e0.field_0x10 != 2) {
            uVar3 = 0;
          }
          *(uint32_t *)(param_1 + 0x214) = uVar3;
        }
        else {
          _cfg_2cc.uStack_2bc = 0;
          _cfg_2cc.uStack_2ba = 0;
          _cfg_2cc.uStack_2b8 = 0;
          _cfg_2cc.uStack_2b6 = 0;
          _cfg_2cc.uStack_2b4 = 0;
          _cfg_2cc.auStack_2cc[1] = cStack_4e0.field_0x20;
          _cfg_2cc.auStack_2cc[2] = cStack_4e0.field_0x24;
          _cfg_2cc.auStack_2cc[3] = cStack_4e0.field_0x28;
          ppuVar11 = (void **)&cStack_4e0.field_0x2c;
          _cfg_2cc.auStack_2cc[0] = cStack_4e0.field_0x1c;
          uVar3 = gui_size_get_width((const GuiSize *)(const void *)ppuVar11);
          _cfg_2cc.uStack_2b8 = (short)uVar3;
          uVar3 = gui_size_get_width((const GuiSize *)(const void *)ppuVar11);
          _cfg_2cc.uStack_2bc = (short)uVar3;
          uVar3 = gui_size_get_height((const GuiSize *)(const void *)ppuVar11);
          _cfg_2cc.uStack_2b6 = 0;
          _cfg_2cc.uStack_2b4 = 0;
          iStack_514 = 0;
          _cfg_2cc.uStack_2ba = (short)uVar3;
          if (iVar4 == 3) {
            iStack_514 = 4;
          }
          else {
            iVar4 = cm_FUN_104c284c((int)(puVar5), (int)(3));
            if (*(int *)(iVar4 + 0x1c) == 2) {
              iStack_514 = 2;
            }
          }
          write_struct_fields_to_target_1052d6d8(*(uint32_t *)(param_1 + 0x1e0));
          iVar4 = get_or_create_singleton_object_1050b118();
          iVar6 = FUN_1052d61c((int)(*(uint32_t *)(param_1 + 0x1e0)));
          uVar7 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)(iVar6));
          uVar3 = FUN_1052d626((int)(*(uint32_t *)(param_1 + 0x1e0)));
          *piVar12 = uVar3;
          bVar10 = initialize_sensor_object_from_config(iVar4,iStack_514,uVar7,(int)&_cfg_2cc.auStack_2cc[0],*piVar12);
          if (bVar10) {
            if (*(char *)(param_1 + 500) == '\0') {
              iVar4 = compare_two_structs_by_mode(param_1,0,&cStack_4e0,*(void **)(param_1 + 0x1e4));
            }
            else {
              cStack_4e0.field_0x210 = 1;
              copy_large_struct((uint32_t *)&cStack_4e0.field_0x34,puVar5);
              cStack_4e0.field_0x18 = 3;
              playback_viewport_new((PlaybackViewport *)(uintptr_t)(auStack_2b0));
              iVar4 = playback_viewport_exif_orient_to_rot((uint32_t)read_struct_field_at_index_104c2890(puVar5,0));
              if ((iVar4 == 0) || (iVar4 == 2)) {
                iVar4 = compare_two_structs_by_mode(param_1,iVar4,&cStack_4e0,*(void **)(param_1 + 0x1e4));
              }
              else {
                cls_105b9458_new(&cStack_254);
                iVar4 = compare_two_structs_by_mode(param_1,iVar4,&cStack_4e0,&cStack_254);
                if (iVar4 == 0) {
                  iVar4 = 0;
                }
                else {
                  iVar4 = compute_buffer_size_and_init(*(void **)(param_1 + 0x1e4),(uint32_t *)(param_1 + 0x1e8),2
                                      );
                  if (iVar4 == 0) {
                    if (*(int *)(*(int *)(param_1 + 0x1e4) + 0x10) == 2) {
                      *(uint32_t *)(param_1 + 0x214) = 3;
                    }
                    else {
                      *(uint32_t *)(param_1 + 0x214) = 0;
                    }
                    cls_105b9458_delete(&cStack_254,2);
                    playback_viewport_delete((PlaybackViewport *)(uintptr_t)(auStack_2b0),2);
                    goto LAB_104cd368;
                  }
                  _cfg_40.auStack_40[0] = 1;
                  _cfg_40.auStack_40[1] = 0;
                  _cfg_40.auStack_40[2] = 0;
                  _cfg_40.auStack_40[3] = 0;
                  _cfg_40.uStack_30 = 0;
                  _cfg_40.uStack_2e = 0;
                  _cfg_40.uStack_2c = 0;
                  _cfg_40.uStack_2a = 0;
                  _cfg_40.uStack_28 = 0;
                  _cfg_40.uStack_14 = 0;
                  _cfg_40.uStack_12 = 0;
                  _cfg_40.uStack_10 = 0;
                  _cfg_40.uStack_e = 0;
                  _cfg_40.uStack_c = 0;
                  _cfg_40.auStack_24[1] = *(uint32_t *)(*(int *)(param_1 + 0x1e4) + 0x20);
                  _cfg_40.auStack_24[2] = *(uint32_t *)(*(int *)(param_1 + 0x1e4) + 0x24);
                  _cfg_40.auStack_24[3] = *(uint32_t *)(*(int *)(param_1 + 0x1e4) + 0x28);
                  _cfg_40.auStack_24[0] = *(uint32_t *)(*(int *)(param_1 + 0x1e4) + 0x1c);
                  uVar3 = gui_size_get_width((const GuiSize *)(const void *)(*(int *)(param_1 + 0x1e4) + 0x2c));
                  _cfg_40.uStack_10 = (short)uVar3;
                  uVar3 = gui_size_get_width((const GuiSize *)(const void *)(*(int *)(param_1 + 0x1e4) + 0x2c));
                  _cfg_40.uStack_14 = (short)uVar3;
                  uVar3 = gui_size_get_height((const GuiSize *)(const void *)(*(int *)(param_1 + 0x1e4) + 0x2c));
                  _cfg_40.uStack_12 = (short)uVar3;
                  _cfg_40.uStack_e = 0;
                  _cfg_40.uStack_c = 0;
                  uVar3 = *(uint32_t *)(param_1 + 0x4c);
                  iVar4 = *(int *)(param_1 + 0x1f0) * 3;
                  bVar1 = DAT_105b94e0[iVar4];
                  bVar2 = DAT_105b94e1[iVar4];
                  *(ushort *)((int)piVar12 + 2) = (ushort)(byte)DAT_105b94e2[iVar4];
                  forward_event_with_payload(uVar3,&_cfg_40.auStack_24[0],(ushort)bVar1,(ushort)bVar2,
                               *(uint16_t *)((int)piVar12 + 2));
                  _cfg_40.auStack_40[1] = cStack_254.field_0x20;
                  _cfg_40.auStack_40[2] = cStack_254.field_0x24;
                  _cfg_40.auStack_40[3] = cStack_254.field_0x28;
                  _cfg_40.auStack_40[0] = cStack_254.field_0x1c;
                  ppuVar11 = (void **)&cStack_254.field_0x2c;
                  uVar3 = gui_size_get_width((const GuiSize *)(const void *)ppuVar11);
                  _cfg_40.uStack_2c = (short)uVar3;
                  uVar3 = gui_size_get_width((const GuiSize *)(const void *)ppuVar11);
                  _cfg_40.uStack_30 = (short)uVar3;
                  uVar3 = gui_size_get_height((const GuiSize *)(const void *)ppuVar11);
                  _cfg_40.uStack_2a = 0;
                  _cfg_40.uStack_28 = 0;
                  _cfg_40.uStack_2e = (short)uVar3;
                  uVar7 = gui_size_get_height((const GuiSize *)(const void *)ppuVar11);
                  uVar13 = rt_itod(uVar7 & 0xffff);
                  uVar7 = gui_size_get_width((const GuiSize *)(const void *)ppuVar11);
                  uVar14 = rt_itod(uVar7 & 0xffff);
                  uVar7 = gui_size_get_height((const GuiSize *)(const void *)(*(int *)(param_1 + 0x1e4) + 0x2c));
                  uVar15 = rt_itod(uVar7 & 0xffff);
                  uVar13 = multiply_fixed_point_values_105445a2((int)((ulonglong)uVar15 >> 0x20),(int)uVar15,
                                        (int)((ulonglong)uVar13 >> 0x20),(int)uVar13);
                  d_tmp = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar13 >> 0x20),(uint)uVar13,
                               (uint)((ulonglong)uVar14 >> 0x20),(uint)uVar14);
                  uVar7 = normalize_fixed_point_value_105448ac((uint)(d_tmp >> 32),(uint)d_tmp);
                  uVar8 = gui_size_get_width((const GuiSize *)(const void *)(*(int *)(param_1 + 0x1e4) + 0x2c));
                  _cfg_40.auStack_24[1] = *(uint32_t *)(*(int *)(param_1 + 0x1e4) + 0x20);
                  _cfg_40.auStack_24[2] = *(uint32_t *)(*(int *)(param_1 + 0x1e4) + 0x24);
                  _cfg_40.auStack_24[3] = *(uint32_t *)(*(int *)(param_1 + 0x1e4) + 0x28);
                  _cfg_40.auStack_24[0] = *(uint32_t *)(*(int *)(param_1 + 0x1e4) + 0x1c);
                  uVar3 = gui_size_get_width((const GuiSize *)(const void *)(*(int *)(param_1 + 0x1e4) + 0x2c));
                  _cfg_40.uStack_14 = (uint16_t)(uVar7 & 0xfffe);
                  _cfg_40.uStack_10 = (short)uVar3;
                  uVar3 = gui_size_get_height((const GuiSize *)(const void *)(*(int *)(param_1 + 0x1e4) + 0x2c));
                  _cfg_40.uStack_c = 0;
                  _cfg_40.uStack_12 = (short)uVar3;
                  _cfg_40.uStack_e = (ushort)((int)((uVar8 & 0xffff) - (uVar7 & 0xfffe)) / 2) & 0xfffe;
                  iVar4 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_40.auStack_40[0],&_cfg_40.auStack_24[0]);
                  if (iVar4 != 0) {
                    *(uint8_t *)(*(int *)(param_1 + 0x1e4) + 0x210) = 1;
                    copy_large_struct((uint32_t *)(*(int *)(param_1 + 0x1e4) + 0x34),puVar5);
                    *(uint32_t *)(*(int *)(param_1 + 0x1e4) + 0x18) = 3;
                  }
                }
                cls_105b9458_delete(&cStack_254,2);
              }
              playback_viewport_delete((PlaybackViewport *)(uintptr_t)(auStack_2b0),2);
            }
            if (iVar4 != 0) {
              *(uint32_t *)(param_1 + 0x214) = 1;
              goto LAB_104cd368;
            }
          }
          if (*(char *)(param_1 + 0x219) == '\0') {
            *(uint32_t *)(param_1 + 0x214) = 0;
          }
          else {
            *(uint32_t *)(param_1 + 0x214) = 3;
          }
        }
LAB_104cd368:
        cls_105b9458_delete(&cStack_4e0,2);
        return;
      }
      uVar3 = 2;
    }
  }
  else {
    uVar3 = 0;
  }
  *(uint32_t *)(param_1 + 0x214) = uVar3;
  return;
}
