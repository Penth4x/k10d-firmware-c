/*
 * #219 ImagingCtxOps (47 imaging/EXIF/settings context helpers from 237_/240_/244_): clean Phase-A consolidation
 * Consolidated from 237_menu_settings_manager, 240_menu_event_system, 244_menu_context_builder (47 functions).
 * VA range: 0x104ccbe0..0x104d3c50.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "imaging_ctx_ops.h"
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
#include "ae_metering_ops.h"
#include "ae_settings_calc_driver.h"
#include "rtos_task.h"
#include "object_base.h"
#include "exif_subifd_tag_entry.h"
#include "exif_ifd_table.h"
#include "rtos_event_flag.h"
#include "async_listener_slot.h"
#include "rtos_semaphore.h"
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"
#include "gui_glyph_text.h"
#include "sr_calibration.h"
#include "camera_model_info.h"
#include "cpucom_pkt_n.h"
#include "cpucom_status_channel.h"
#include "cpucom_channel_mgr.h"
#include "gui_rect_frame.h"
#include "cpucom_cam_ctrl.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "ae_exposure_table_helper.h"
#include "settings_pair_mgr.h"
#include "camera_settings_store.h"
#include "cpucom_strobe_info.h"
#include "cpucom_lens_info.h"
#include "cpucom_body_status.h"
#include "cpucom_ae_info.h"
#include "ev_display_mapping.h"
#include "camera_settings_mgr.h"
#include "shooting_mode_ctx_ops.h"
#include "exif_sr_meta_ops.h"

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

void imaging_ctx_process_sensor_readout_event_a(int param_1)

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

/* @k10d process_sensor_readout_event_104cd384 @ 0x104cd384
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * @end */

void imaging_ctx_process_sensor_readout_event_b(int param_1)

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

/* @k10d process_sensor_readout_buffers @ 0x104cd5d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and processes up to four sensor data buffers based on a mode bitmask, writing
 *   results to output pointers.
 * summary:
 *   The function allocates four 1KB heap buffers and determines dimensions (width/height)
 *   from a source object. It checks a 4-bit mode mask at param_1+0x1fc to selectively
 *   process up to four data streams. For each enabled stream, it calls a processing routine
 *   (build_exposure_param_block) and stores the result pointer in the corresponding output
 *   slot (param_1+0x200..0x20c). If processing fails, it zeroes the output buffers.
 *   Finally, it sets a status code at param_1+0x214 and frees the temporary buffers.
 * @end */

void process_sensor_readout_buffers(int param_1)

{
  uint16_t uVar1;
  uint16_t uVar2;
  uint32_t uVar3;
  cls_105b934c *pcVar4;
  cls_105b934c *pcVar5;
  cls_105b934c *pcVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  int *piVar10;
  uint uVar11;
  uint uVar12;
  uint64_t d1, d2, d3, d4;
  int iVar13;
  uint32_t *puVar14;
  int iVar15;
  int iVar16;
  int *piVar17;
  uint64_t uVar18;
  /* stock frame offsets 0x3b4..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_3b4[3];
    uint8_t pad_0_[28];
    uint uStack_38c;
    uint uStack_388;
    uint8_t pad_1_[116];
    uint32_t auStack_310[3];
    uint8_t pad_2_[755];
    uint8_t uStack_11;
    ushort auStack_10[4];
  } frame_;
  struct {   /* stock frame layout: SP-0x304 .. SP-0x14 (0x2f0 bytes) */
    cls_105b9458 cStack_304;  /* +0x00 */
    uint32_t auStack_f0[2];  /* +0x214 */
    uint8_t auStack_e8[8];  /* +0x21c */
    uint32_t auStack_e0[22];  /* +0x224 */
    uint32_t auStack_88[22];  /* +0x27c */
    uint32_t auStack_30[7];  /* +0x2d4 */
  
  uint8_t tail_[3];
} _cfg_304;
  piVar17 = (int *)frame_.auStack_3b4;
  piVar7 = (int *)heap_alloc_2(0x400);
  piVar8 = (int *)heap_alloc_2(0x400);
  piVar9 = (int *)heap_alloc_2(0x400);
  piVar10 = (int *)heap_alloc_2(0x400);
  frame_.auStack_10[0] = 0;
  frame_.auStack_10[1] = 0;
  frame_.auStack_10[2] = 0;
  frame_.auStack_10[3] = 0;
  copy_two_words_from_param2((int)_cfg_304.auStack_e8,*(int *)(param_1 + 0x1f8));
  iVar13 = 8;
  do {
    iVar15 = iVar13 + -4;
    *(uint32_t *)((int)frame_.auStack_310 + iVar13) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar13);
    iVar13 = iVar15;
  } while (iVar15 != 0);
  puVar14 = frame_.auStack_310 + 1;
  uVar11 = gui_size_get_width((const GuiSize *)(const void *)puVar14);
  gui_size_delete((GuiSize *)(void *)puVar14, 2);
  copy_two_words_from_param2((int)_cfg_304.auStack_e8,*(int *)(param_1 + 0x1f8));
  iVar13 = 8;
  do {
    iVar15 = iVar13 + -4;
    *(uint32_t *)((int)frame_.auStack_310 + iVar13) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar13);
    iVar13 = iVar15;
  } while (iVar15 != 0);
  uVar12 = gui_size_get_height((const GuiSize *)(const void *)puVar14);
  gui_size_delete((GuiSize *)(void *)puVar14, 2);
  if ((uVar11 < 0x281) || (uVar12 < 0x1e1)) {
    frame_.uStack_38c = ((uVar11 >> 5) - 1) * 0x20;
    d1 = compute_lens_fw_crc32(uVar11);
    d2 = compute_lens_fw_crc32(uVar12);
    d3 = compute_lens_fw_crc32(frame_.uStack_38c);
    uVar18 = multiply_fixed_point_values_105445a2((uint)(d2 >> 32),(uint)d2,(uint)(d1 >> 32),(uint)d1);
    d4 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar18 >> 0x20),(uint)uVar18,(uint)(d3 >> 32),(uint)d3);
    frame_.uStack_388 = normalize_fixed_point_value_105448ac((uint)(d4 >> 32),(uint)d4);
    frame_.uStack_388 = frame_.uStack_388 & 0xfffe;
  }
  else {
    playback_viewport_new((PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0));
    *(short *)((int)piVar17 + 2) = (short)uVar12;
    *(uint16_t *)((int)piVar17 + 6) = 100;
    playback_viewport_init((PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0),0x280,0x1e0,uVar11 & 0xffff,*(uint16_t *)((int)piVar17 + 2),
                 *(uint16_t *)((int)piVar17 + 6));
    playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0),5);
    playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_304.auStack_e8),(PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0));
    iVar13 = 8;
    do {
      iVar15 = iVar13 + -4;
      *(uint32_t *)((int)_cfg_304.auStack_88 + iVar13) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar13);
      iVar13 = iVar15;
    } while (iVar15 != 0);
    puVar14 = _cfg_304.auStack_88 + 1;
    frame_.uStack_38c = gui_size_get_width((const GuiSize *)(const void *)puVar14);
    gui_size_delete((GuiSize *)(void *)puVar14, 2);
    playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_304.auStack_e8),(PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0));
    iVar13 = 8;
    do {
      iVar15 = iVar13 + -4;
      *(uint32_t *)((int)_cfg_304.auStack_88 + iVar13) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar13);
      iVar13 = iVar15;
    } while (iVar15 != 0);
    frame_.uStack_388 = gui_size_get_height((const GuiSize *)(const void *)puVar14);
    gui_size_delete((GuiSize *)(void *)puVar14, 2);
    playback_viewport_delete((PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0),2);
  }
  cls_105b9458_new(&_cfg_304.cStack_304);
  gui_size_new((GuiSize *)(void *)(uintptr_t)(&_cfg_304.auStack_f0[0]), frame_.uStack_38c, frame_.uStack_388);
  iVar13 = sp_process_two_point_event(param_1,&_cfg_304.auStack_f0[0],*(uint8_t **)(param_1 + 0x1f8),&_cfg_304.cStack_304);
  if (iVar13 != 0) {
    if (((*(uint *)(param_1 + 0x1fc) & 1) != 0) && (*(int *)(param_1 + 0x200) != 0)) {
      uVar3 = *(uint32_t *)(param_1 + 0x4c);
      copy_two_words_from_param2((int)_cfg_304.auStack_e8,(int)&_cfg_304.cStack_304);
      iVar15 = 8;
      do {
        iVar16 = iVar15 + -4;
        *(uint32_t *)((int)_cfg_304.auStack_88 + iVar15 + 8) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar15);
        iVar15 = iVar16;
      } while (iVar16 != 0);
      *piVar17 = (int)&frame_.auStack_10[0];
      build_exposure_param_block(uVar3,_cfg_304.cStack_304.field_0x20,_cfg_304.auStack_88 + 3,piVar7,(uint16_t *)*piVar17);
      gui_size_delete((GuiSize *)(void *)(uintptr_t)(_cfg_304.auStack_88 + 3), 2);
      uVar11 = piVar7[frame_.auStack_10[0]];
      puVar14 = *(uint32_t **)(param_1 + 0x200);
      uVar1 = *(uint16_t *)(puVar14 + 1);
      uVar2 = *(uint16_t *)((int)puVar14 + 6);
      *piVar17 = *puVar14;
      *(uint16_t *)((int)piVar17 + 6) = uVar1;
      *(uint16_t *)((int)piVar17 + 10) = uVar2;
      resample_histogram_to_bars_1052c3a4(&frame_.uStack_11,piVar7,uVar11,frame_.uStack_38c * frame_.uStack_388,(uint8_t *)*piVar17,
                   *(ushort *)((int)piVar17 + 6),*(ushort *)((int)piVar17 + 10));
    }
    if ((*(uint *)(param_1 + 0x1fc) & 0xe) != 0) {
      pcVar4 = (cls_105b934c *)(_cfg_304.auStack_88 + 5);
      aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)(pcVar4));
      pcVar5 = (cls_105b934c *)(_cfg_304.auStack_88 + 0xb);
      aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)(pcVar5));
      pcVar6 = (cls_105b934c *)(_cfg_304.auStack_88 + 0x11);
      aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)(pcVar6));
      *piVar17 = (int)pcVar6;
      iVar13 = sp_compute_three_channel_metric(param_1,(int)&_cfg_304.cStack_304,(int *)pcVar4,(int *)pcVar5,(int *)*piVar17);
      if (iVar13 != 0) {
        uVar11 = 0;
        if (((*(uint *)(param_1 + 0x1fc) & 2) != 0) && (*(int *)(param_1 + 0x204) != 0)) {
          uVar3 = *(uint32_t *)(param_1 + 0x4c);
          uVar12 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)pcVar4));
          copy_two_words_from_param2((int)_cfg_304.auStack_e8,(int)&_cfg_304.cStack_304);
          iVar15 = 8;
          do {
            iVar16 = iVar15 + -4;
            *(uint32_t *)((int)_cfg_304.auStack_30 + iVar15) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar15);
            iVar15 = iVar16;
          } while (iVar16 != 0);
          *piVar17 = (int)&frame_.auStack_10[1];
          build_exposure_param_block(uVar3,uVar12,_cfg_304.auStack_30 + 1,piVar8,(uint16_t *)*piVar17);
          gui_size_delete((GuiSize *)(void *)(uintptr_t)(_cfg_304.auStack_30 + 1), 2);
          if (piVar8[frame_.auStack_10[1]] != 0) {
            uVar11 = piVar8[frame_.auStack_10[1]];
          }
        }
        if (((*(uint *)(param_1 + 0x1fc) & 4) != 0) && (*(int *)(param_1 + 0x208) != 0)) {
          uVar3 = *(uint32_t *)(param_1 + 0x4c);
          uVar12 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)pcVar5));
          copy_two_words_from_param2((int)_cfg_304.auStack_e8,(int)&_cfg_304.cStack_304);
          iVar15 = 8;
          do {
            iVar16 = iVar15 + -4;
            *(uint32_t *)((int)_cfg_304.auStack_30 + iVar15 + 8) =
                 *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar15);
            iVar15 = iVar16;
          } while (iVar16 != 0);
          *piVar17 = (int)&frame_.auStack_10[2];
          build_exposure_param_block(uVar3,uVar12,_cfg_304.auStack_30 + 3,piVar9,(uint16_t *)*piVar17);
          gui_size_delete((GuiSize *)(void *)(uintptr_t)(_cfg_304.auStack_30 + 3), 2);
          if (uVar11 < (uint)piVar9[frame_.auStack_10[2]]) {
            uVar11 = piVar9[frame_.auStack_10[2]];
          }
        }
        if (((*(uint *)(param_1 + 0x1fc) & 8) != 0) && (*(int *)(param_1 + 0x20c) != 0)) {
          frame_.auStack_310[0] = *(uint32_t *)(param_1 + 0x4c);
          uVar12 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)pcVar6));
          copy_two_words_from_param2((int)(_cfg_304.auStack_30 + 5),(int)&_cfg_304.cStack_304);
          *piVar17 = (int)&frame_.auStack_10[3];
          build_exposure_param_block(frame_.auStack_310[0],uVar12,_cfg_304.auStack_30 + 5,piVar10,(uint16_t *)*piVar17);
          gui_size_delete((GuiSize *)(void *)(uintptr_t)(_cfg_304.auStack_30 + 5), 2);
          if (uVar11 < (uint)piVar10[frame_.auStack_10[3]]) {
            uVar11 = piVar10[frame_.auStack_10[3]];
          }
        }
        if (((*(uint *)(param_1 + 0x1fc) & 2) != 0) &&
           (puVar14 = *(uint32_t **)(param_1 + 0x204), puVar14 != (uint32_t *)0x0)) {
          uVar1 = *(uint16_t *)(puVar14 + 1);
          uVar2 = *(uint16_t *)((int)puVar14 + 6);
          *piVar17 = *puVar14;
          *(uint16_t *)((int)piVar17 + 6) = uVar1;
          *(uint16_t *)((int)piVar17 + 10) = uVar2;
          resample_histogram_to_bars_1052c3a4(&frame_.uStack_11,piVar8,uVar11,frame_.uStack_38c * frame_.uStack_388,(uint8_t *)*piVar17,
                       *(ushort *)((int)piVar17 + 6),*(ushort *)((int)piVar17 + 10));
        }
        if (((*(uint *)(param_1 + 0x1fc) & 4) != 0) &&
           (puVar14 = *(uint32_t **)(param_1 + 0x208), puVar14 != (uint32_t *)0x0)) {
          uVar1 = *(uint16_t *)(puVar14 + 1);
          uVar2 = *(uint16_t *)((int)puVar14 + 6);
          *piVar17 = *puVar14;
          *(uint16_t *)((int)piVar17 + 6) = uVar1;
          *(uint16_t *)((int)piVar17 + 10) = uVar2;
          resample_histogram_to_bars_1052c3a4(&frame_.uStack_11,piVar9,uVar11,frame_.uStack_38c * frame_.uStack_388,(uint8_t *)*piVar17,
                       *(ushort *)((int)piVar17 + 6),*(ushort *)((int)piVar17 + 10));
        }
        if (((*(uint *)(param_1 + 0x1fc) & 8) != 0) &&
           (puVar14 = *(uint32_t **)(param_1 + 0x20c), puVar14 != (uint32_t *)0x0)) {
          uVar1 = *(uint16_t *)(puVar14 + 1);
          uVar2 = *(uint16_t *)((int)puVar14 + 6);
          *piVar17 = *puVar14;
          *(uint16_t *)((int)piVar17 + 6) = uVar1;
          *(uint16_t *)((int)piVar17 + 10) = uVar2;
          resample_histogram_to_bars_1052c3a4(&frame_.uStack_11,piVar10,uVar11,frame_.uStack_38c * frame_.uStack_388,(uint8_t *)*piVar17,
                       *(ushort *)((int)piVar17 + 6),*(ushort *)((int)piVar17 + 10));
        }
      }
      aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)(pcVar6),2);
      aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)(pcVar5),2);
      aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)(pcVar4),2);
    }
  }
  heap_free_2((void *)piVar7);
  heap_free_2((void *)piVar8);
  heap_free_2((void *)piVar9);
  heap_free_2((void *)piVar10);
  if (iVar13 == 0) {
    if ((((*(uint *)(param_1 + 0x1fc) & 1) != 0) &&
        (piVar7 = *(int **)(param_1 + 0x200), piVar7 != (int *)0x0)) &&
       (iVar13 = 0, *(short *)((int)piVar7 + 6) != 0)) {
      do {
        *(uint8_t *)(*piVar7 + iVar13) = 0;
        piVar7 = *(int **)(param_1 + 0x200);
        iVar13 = iVar13 + 1;
      } while (iVar13 < (int)(uint)*(ushort *)((int)piVar7 + 6));
    }
    if ((*(uint *)(param_1 + 0x1fc) & 0xe) != 0) {
      if ((((*(uint *)(param_1 + 0x1fc) & 2) != 0) &&
          (piVar7 = *(int **)(param_1 + 0x204), piVar7 != (int *)0x0)) &&
         (iVar13 = 0, *(short *)((int)piVar7 + 6) != 0)) {
        do {
          *(uint8_t *)(*piVar7 + iVar13) = 0;
          piVar7 = *(int **)(param_1 + 0x204);
          iVar13 = iVar13 + 1;
        } while (iVar13 < (int)(uint)*(ushort *)((int)piVar7 + 6));
      }
      if ((((*(uint *)(param_1 + 0x1fc) & 4) != 0) &&
          (piVar7 = *(int **)(param_1 + 0x208), piVar7 != (int *)0x0)) &&
         (iVar13 = 0, *(short *)((int)piVar7 + 6) != 0)) {
        do {
          *(uint8_t *)(*piVar7 + iVar13) = 0;
          piVar7 = *(int **)(param_1 + 0x208);
          iVar13 = iVar13 + 1;
        } while (iVar13 < (int)(uint)*(ushort *)((int)piVar7 + 6));
      }
      if ((((*(uint *)(param_1 + 0x1fc) & 8) != 0) &&
          (piVar7 = *(int **)(param_1 + 0x20c), piVar7 != (int *)0x0)) &&
         (iVar13 = 0, *(short *)((int)piVar7 + 6) != 0)) {
        do {
          *(uint8_t *)(*piVar7 + iVar13) = 0;
          piVar7 = *(int **)(param_1 + 0x20c);
          iVar13 = iVar13 + 1;
        } while (iVar13 < (int)(uint)*(ushort *)((int)piVar7 + 6));
      }
    }
    if (*(char *)(param_1 + 0x219) == '\0') {
      *(uint32_t *)(param_1 + 0x214) = 0;
    }
    else {
      *(uint32_t *)(param_1 + 0x214) = 3;
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x214) = 1;
  }
  *(uint32_t *)(param_1 + 0x210) = 0xc0017;
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(&_cfg_304.auStack_f0[0]), 2);
  cls_105b9458_delete(&_cfg_304.cStack_304,2);
  return;
}

/* @k10d configure_sensor_readout_params_104ce0a4 @ 0x104ce0a4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes sensor readout configuration bytes and a 16-entry table to a companion chip via
 *   SPI-like helpers.
 * summary:
 *   The function checks a mode field at offset 0x80 (values 1 or 2) to conditionally call
 *   setup helpers. It then writes several byte and short values from a state structure
 *   (offset 0x48) to a target device (offset 0x8c) using a series of small write functions
 *   (FUN_1051e4xx). It loops 16 times, calling playback_catalog_get_cache_slot to compute a value and
 *   writing it via write_array_element_1051e4e2. Finally, it stores a success flag (1) or
 *   failure flag (0) at offset 0x214 of the input structure.
 * @end */

/* WARNING: Instruction at (ram,0x104ce0b6) overlaps instruction at (ram,0x104ce0b4)
    */

uint32_t imaging_ctx_configure_sensor_readout_params(int param_1)

{
  int iVar1;
  uint8_t uVar3;
  uint32_t uVar2;
  byte bVar4;
  uint32_t uVar5;
  
  if ((*(int *)(param_1 + 0x80) == 2) || (*(int *)(param_1 + 0x80) == 1)) {
    iVar1 = read_byte_at_offset_11(*(uint32_t *)(param_1 + 0x8c));
    if ((iVar1 != 0) && (iVar1 = read_byte_at_offset_10_1051e520(*(uint32_t *)(param_1 + 0x8c)), iVar1 == 0)) {
      return 0;
    }
    iVar1 = playback_catalog_update_cursor_state((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),*(uint32_t *)(param_1 + 0x80));
    store_byte_at_offset_10(*(uint32_t *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb90))
    ;
    set_byte_at_offset_11(*(uint32_t *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb91))
    ;
    if (iVar1 == 0) {
      return 0;
    }
  }
  iVar1 = *(int *)(param_1 + 0x48);
  uVar3 = read_byte_at_offset_one_1051e4f6(*(uint32_t *)(param_1 + 0x8c));
  *(uint8_t *)(iVar1 + 0xeb88) = uVar3;
  iVar1 = playback_catalog_advance_cursor((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),*(uint32_t *)(param_1 + 0x80));
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    write_byte_at_offset_four(*(uint32_t *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb8e))
    ;
    bVar4 = 0;
    write_two_bytes_to_offset_six_1051e4ca(*(uint32_t *)(param_1 + 0x8c),*(short *)(*(int *)(param_1 + 0x48) + 0xeb8a) + 1);
    write_two_bytes_at_offset_eight_1051e4d0(*(uint32_t *)(param_1 + 0x8c),*(short *)(*(int *)(param_1 + 0x48) + 0xeb8c) + 1);
    store_byte_at_offset_10(*(uint32_t *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb90))
    ;
    set_byte_at_offset_11(*(uint32_t *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb91))
    ;
    do {
      uVar5 = *(uint32_t *)(param_1 + 0x8c);
      uVar2 = playback_catalog_get_cache_slot((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),bVar4);
      write_array_element_1051e4e2(uVar5,bVar4,uVar2);
      bVar4 = bVar4 + 1;
    } while (bVar4 < 0x10);
    if (*(int *)(param_1 + 0x80) == 0) {
      set_byte_at_offset_five(*(int *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb8f));
    }
    uVar2 = 1;
  }
  *(uint32_t *)(param_1 + 0x214) = uVar2;
  return 1;
}

/* @k10d write_params_and_table_to_device @ 0x104ce224
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes scalar parameters and a 16-entry table to a device via a series of helper calls.
 * summary:
 *   The function reads a pointer from param_1+0x48 and a handle from param_1+0x94. It calls
 *   playback_catalog_step_index to check a condition; if successful, it writes several scalar
 *   values (bytes/shorts) from the object at param_1+0x48 using helpers
 *   set_byte_at_offset_four through set_byte_at_offset_10. It then loops 16 times, calling
 *   write_array_element_1051e8f8 to transfer data from an array at offset 0xdf8c (stride
 *   0xc). Finally, it sets a flag at param_1+0x214 to 1 and conditionally calls
 *   write_byte_at_offset_five.
 * @end */

void write_params_and_table_to_device(int param_1)

{
  uint8_t uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = *(int *)(param_1 + 0x48);
  uVar1 = read_byte_at_offset_one_1051e90c(*(uint32_t *)(param_1 + 0x94));
  *(uint8_t *)(iVar2 + 0xeb98) = uVar1;
  iVar2 = playback_catalog_step_index((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),*(uint32_t *)(param_1 + 0x80));
  if (iVar2 == 0) {
    *(uint32_t *)(param_1 + 0x214) = 0;
  }
  else {
    set_byte_at_offset_four(*(uint32_t *)(param_1 + 0x94),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb9e))
    ;
    uVar3 = 0;
    write_two_bytes_at_offset_six(*(uint32_t *)(param_1 + 0x94),*(short *)(*(int *)(param_1 + 0x48) + 0xeb9a) + 1);
    write_two_bytes_at_offset_eight_1051e8ec(*(uint32_t *)(param_1 + 0x94),*(short *)(*(int *)(param_1 + 0x48) + 0xeb9c) + 1);
    set_byte_at_offset_10(*(uint32_t *)(param_1 + 0x94),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeba0))
    ;
    do {
      write_array_element_1051e8f8(*(uint32_t *)(param_1 + 0x94),uVar3,
                   *(int *)(param_1 + 0x48) + 0xdf8c + uVar3 * 0xc);
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < 0x10);
    *(uint32_t *)(param_1 + 0x214) = 1;
    if (*(int *)(param_1 + 0x80) == 0) {
      write_byte_at_offset_five(*(uint32_t *)(param_1 + 0x94),
                   *(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb9f));
    }
  }
  return;
}

/* @k10d get_or_create_singleton_104ce316 @ 0x104ce316
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a global object, initializing it on first call.
 * summary:
 *   Checks the global flag at 0x80059c94. If it is zero, sets it to 1, calls
 *   cls_105b9634_new to construct an object at 0x80059c8c, and calls
 *   prepend_to_singly_linked_list with 0x800107c8. Returns the pointer 0x80059c8c. This is
 *   a standard lazy-initialization singleton pattern.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t imaging_ctx_get_or_create_singleton(void)

{
  if (_DAT_80059c94/*SDRAM*/ == 0) {
    _DAT_80059c94/*SDRAM*/ = 1;
    cls_105b9634_new((cls_105b9634 *)0x80059c8c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800107c8/*SDRAM*/);
  }
  return 0x80059c8c/*SDRAM*/;
}

/* @k10d allocate_and_init_subobject_104ce348 @ 0x104ce348
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * @end */

void imaging_ctx_allocate_and_init_subobject(cls_105b9634 *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)heap_alloc((void *)0x21c);
  param_1->field_0x4 = (uintptr_t)((void *)piVar1);
  if (piVar1 != (int *)0x0) {
    cls_105b9574_new(piVar1);
    (((vtbl_entry*)(*piVar1))[2].fn)((void *)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1),0);
  }
  return;
}

/* @k10d invoke_virtual_slot_two_with_zero_104ce38c @ 0x104ce38c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * @end */

uint32_t imaging_ctx_invoke_vtable_slot2_with_zero(cls_105b9634 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  return 1;
}

/* @k10d release_child_object_slot4_104ce3aa @ 0x104ce3aa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slots 4 and 1 on the object pointer stored at offset 4, then nulls that
 *   pointer.
 * summary:
 *   The function reads a pointer from param_1 + 4. If non-null, it calls virtual slot 4
 *   (offset 0x24) on that object, then re-reads the pointer and calls virtual slot 1
 *   (offset 0xc) with argument 3. Finally, it sets param_1 + 4 to 0. This pattern is
 *   consistent with releasing or detaching a child object held by the parent.
 * @end */

void imaging_ctx_release_child_object_slot4(cls_105b9634 *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[4].fn)((void *)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1));
    piVar1 = (int *)param_1->field_0x4;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x4 = (uintptr_t)((void *)0x0);
  return;
}

/* @k10d call_helper_with_offset_arg_104ce3f0 @ 0x104ce3f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 4 of the object and calls a helper with that pointer plus
 *   4.
 * summary:
 *   This is virtual slot 5 of cls_105b9634. It dereferences the field at param_1+4, adds 4
 *   to the resulting value, and passes it as the sole argument to rtos_task_start. No
 *   other side effects are visible.
 * @end */

void imaging_ctx_call_helper_with_offset_arg(cls_105b9634 *param_1)

{
  rtos_task_start((RtosTask *)((param_1->field_0x4 + 4)));
  return;
}

/* @k10d cls_105b9634_new @ 0x104ce404
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b9634; returns param_1)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9634 (vtable 0x105b9634, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b9634; returns param_1
 * @end */

__attribute__((noinline, noipa)) cls_1059e380 * cls_105b9634_new(cls_105b9634 *param_1)

{
  if ((param_1 != (cls_105b9634 *)0x0) ||
     (param_1 = (cls_105b9634 *)heap_alloc((void *)8), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)param_1));
    ((cls_1059e380 *)param_1)->field_0x0 = (uint32_t)&DAT_105b9634/*ROM*/;
    ((cls_1059e380 *)param_1)->field1_0x4 = (uint32_t)(void *)0x0;
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d cls_105b9634_delete @ 0x104ce43e
 * name: verified (structural evidence: stores vtable 0x105b9634 to *this; heap_free(this) under (param_2 & 1))
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9634 (vtable 0x105b9634): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9634 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9634_delete(cls_105b9634 *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (cls_105b9634 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_105b9634/*ROM*/);
    piVar1 = (int *)param_1->field_0x4;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
    object_base_delete((ObjectBase *)(void *)(&param_1->field_0x0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_min_of_two_104ce48e @ 0x104ce48e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the smaller of two unsigned integer arguments.
 * summary:
 *   Compares param_1 and param_2, and if param_2 is less than or equal to param_1, returns
 *   param_2; otherwise returns param_1. No side effects or memory accesses are visible in
 *   the pseudocode. The caller combine_two_helper_results is not named, so the specific
 *   camera subsystem context is unknown.
 * @end */

__attribute__((noinline, noipa)) uint imaging_ctx_return_min_of_two(uint param_1,uint param_2)

{
  if (param_2 <= param_1) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d alloc_and_init_small_object @ 0x104ce496
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * @end */

int alloc_and_init_small_object(void *param_1)

{
  if ((param_1 != 0) || (param_1 = (void *)heap_alloc((void *)0x14), param_1 != 0)) {
    imaging_ctx_alloc_zeroed_struct(param_1);
    *(uint8_t *)((int)param_1 + 0xc) = 0;
    *(uint32_t *)((int)param_1 + 0x10) = 9999;
  }
  return (int)param_1;
}

/* @k10d destroy_and_maybe_free_object @ 0x104ce4d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a member cleanup routine on the object, then frees the heap block if the flag bit
 *   is set.
 * summary:
 *   Takes a pointer and a flags word. If the pointer is non-null it calls
 *   imaging_ctx_free_if_flag_set(param_1, 2) to perform some member/base cleanup, and if bit 0
 *   of param_2 is set it calls heap_free on the object. This is the common Cfront idiom for
 *   a deleting destructor: reset/cleanup then free when the heap-allocated flag is set. The
 *   role of imaging_ctx_free_if_flag_set is not independently verified, so the specific
 *   subsystem is unknown.
 * @end */

void destroy_and_maybe_free_object(void *param_1,uint param_2)

{
  if ((param_1 != 0) && (imaging_ctx_free_if_flag_set(param_1,2), (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d combine_two_helper_results @ 0x104ce4fe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls two helpers on param_1 and passes their results to a third helper, returning the
 *   final value.
 * summary:
 *   The function takes a single pointer argument and invokes compute_division_ratio with it
 *   plus two additional register arguments (in_r5, in_r6). It then calls
 *   get_field_if_flag_set with the same pointer. The results of these two calls are passed
 *   as arguments to imaging_ctx_return_min_of_two, and the return value of
 *   imaging_ctx_return_min_of_two is returned to the caller. The specific roles of the callees
 *   are unknown, so the operation is described mechanically as a composition of three
 *   helper calls.
 * @end */

__attribute__((noinline, noipa)) uint32_t combine_two_helper_results(void *param_1,int r5_in,uint32_t r6_in)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar1 = compute_division_ratio((int)param_1,r5_in,r6_in);
  uVar2 = get_field_if_flag_set((int)param_1);
  uVar2 = imaging_ctx_return_min_of_two(uVar1,uVar2);
  return uVar2;
}

/* @k10d call_helper_with_three_args_104ce518 @ 0x104ce518
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards three register arguments to compute_division_ratio and returns its result.
 * summary:
 *   This is a thin wrapper that passes in_r4, in_r5, and in_r6 to compute_division_ratio
 *   and returns the uint result. No local state is modified and no other side effects are
 *   visible. The caller is compute_clamped_division_value.
 * @end */

uint imaging_ctx_call_helper_with_three_args(int r4_in,int r5_in,uint32_t r6_in)

{
  uint uVar1;
  
  uVar1 = compute_division_ratio(r4_in,r5_in,r6_in);
  return uVar1;
}

/* @k10d get_field_if_flag_set @ 0x104ce520
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value at offset 0x10 of the object if the byte at offset 0xc is non-
 *   zero, otherwise returns 0.
 * summary:
 *   The function performs a simple conditional read from a structure passed in param_1. It
 *   checks if the byte at offset 0xc is zero; if so, it returns 0. If the byte is non-zero,
 *   it returns the 32-bit integer located at offset 0x10. No other side effects or memory
 *   writes occur.
 * @end */

__attribute__((noinline, noipa)) uint32_t get_field_if_flag_set(int param_1)

{
  uint32_t uVar1;
  
  if (*(char *)(param_1 + 0xc) == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 0x10);
  }
  return uVar1;
}

/* @k10d compute_division_ratio @ 0x104ce532
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes the ratio of a difference to a value derived from two parameters.
 * summary:
 *   The function takes a base pointer (param_1) and two indices (param_2, param_3). It
 *   calls ceil_divide_by_field_size twice with these indices to obtain two values. It then
 *   compares the second value against a field at offset 4 of the object pointed to by
 *   param_1. If the second value is smaller, it calculates the difference between the field
 *   and the second value, and divides that by the first value. The result is returned as an
 *   unsigned integer.
 * @end */

__attribute__((noinline, noipa)) uint compute_division_ratio(int param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (param_2 == 0) {
    uVar3 = 0;
  }
  else {
    uVar1 = ceil_divide_by_field_size(param_1,param_2);
    uVar2 = ceil_divide_by_field_size(param_1,param_3);
    if (uVar2 < *(uint *)(param_1 + 4)) {
      uVar3 = (*(uint *)(param_1 + 4) - uVar2) / uVar1;
    }
  }
  return uVar3;
}

/* @k10d ceil_divide_by_field_size @ 0x104ce5a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes the ceiling of (param_2 - 1) divided by the value stored at param_1 + 8.
 * summary:
 *   The function performs a ceiling division of (param_2 - 1) by the unsigned integer
 *   located at offset 8 of the structure pointed to by param_1. If param_2 is zero, it
 *   returns zero. The specific meaning of the structure field at offset 8 is not
 *   determinable from the pseudocode alone, as there are no callees or additional context
 *   to identify the subsystem.
 * @end */

__attribute__((noinline, noipa)) uint ceil_divide_by_field_size(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = (param_2 + -1 + *(uint *)(param_1 + 8)) / *(uint *)(param_1 + 8);
  }
  return uVar1;
}

/* @k10d alloc_zeroed_struct_104ce600 @ 0x104ce600
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 12-byte heap block and zeroes its three 32-bit fields, or uses a provided
 *   pointer.
 * summary:
 *   If param_1 is NULL, it calls heap_alloc(0xc) to obtain a 12-byte block. It then writes
 *   0 to the first three 32-bit words of the resulting pointer. The function returns void,
 *   so the allocated pointer is not returned to the caller, implying the caller may manage
 *   the pointer separately or this is a helper for a specific initialization pattern.
 * @end */

__attribute__((noinline, noipa)) void imaging_ctx_alloc_zeroed_struct(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d free_if_flag_set_104ce624 @ 0x104ce624
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void imaging_ctx_free_if_flag_set(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105b9664_delete @ 0x104ce63c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b9664: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   Writes the vtable address 0x105b9664 into offset 0x28 of the object (param_1), then
 *   calls heap_free on the object if param_2 has bit 0 set. This matches the standard
 *   Cfront deleting-destructor idiom: store the vtable, then free the heap block when the
 *   allocation flag is present. It is virtual slot 1 of cls_105b9664 and is invoked by the
 *   deleting destructors of cls_105b9a6c and cls_105d67cc.
 * @end */

__attribute__((noinline, noipa)) void cls_105b9664_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x28) = 0x105b9664/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d FUN_104ce65e @ 0x104ce65e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 237_menu_settings_manager (address-natural: after cls_105b9664_delete 0x104ce63c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t imaging_ctx_extract_low_byte(int param_1)

{
  uint8_t uVar1;
  
  if (*(int *)(param_1 + 8) == 0) {
    uVar1 = *(uint8_t *)(param_1 + 0x24);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d cls_105b9734_new @ 0x104cee4e
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b9734; returns param_1)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9734 (vtable 0x105b9734, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b9734; returns param_1
 * @end */

void cls_105b9734_new(cls_105b9734 *param_1)

{
  if ((param_1 != (cls_105b9734 *)0x0) ||
     (param_1 = (cls_105b9734 *)heap_alloc((void *)8), param_1 != (cls_105b9734 *)0x0)) {
    param_1->field_0x4 = 0x105b9734/*ROM*/;
    param_1->field_0x0 = 0;
  }
  return;
}

/* @k10d reset_vtable_and_free_if_flagged_104cee74 @ 0x104cee74
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Resets the object's vtable pointer to 0x105b9734 and frees the heap block if the low
 *   bit of param_2 is set.
 * summary:
 *   This function is virtual slot 1 of class cls_105b9734. It writes the class vtable
 *   address (0x105b9734) to offset 4 of the object, then calls heap_free on the object if
 *   param_2 & 1 is true. It is called by several verified deleting destructors of other
 *   classes, suggesting it serves as a base-class cleanup or virtual destructor helper that
 *   marks the object and conditionally releases memory.
 * @end */

void imaging_ctx_reset_vtable_and_free_if_flagged(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (*(uint32_t *)((int)param_1 + 4) = 0x105b9734/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d traverse_tree_with_virtual_handlers @ 0x104cee96
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Recursively walks a tree structure, invoking virtual methods on a context object for
 *   each node.
 * summary:
 *   The function iterates through a linked list or tree starting at param_2. For each node,
 *   it calls a virtual method (slot 3) on the object in param_1 to check a condition. If
 *   the condition is false, it calls another virtual method (slot 2) to process the node.
 *   If the condition is true, it recursively processes child nodes obtained via
 *   read_array_element_by_index. It also handles a 'next' pointer at offset 0x2c of the
 *   node structure. The specific domain role is unclear without more context on the virtual
 *   methods.
 * @end */

uint traverse_tree_with_virtual_handlers(int param_1,int param_2,int param_3,uint32_t param_4)

{
  short sVar1;
  code *pcVar2;
  int iVar3;
  uint16_t *puVar4;
  uint32_t uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint32_t *puVar9;
  uint8_t local_28 [4];
  
  puVar9 = (uint32_t *)local_28;
  uVar8 = 0;
  iVar3 = (((vtbl_entry*)(*(int *)(param_1 + 4)))[2].fn)
                    (((vtbl_entry*)(*(int *)(param_1 + 4)))[2].adj + param_1,param_2,param_3,param_4);
  if ((iVar3 != 0) && (param_2 != 0)) {
    puVar4 = (uint16_t *)exif_ifd_table_first((ExifIfdTable *)(uintptr_t)(param_2));
    while (puVar4 != (uint16_t *)0x0) {
      iVar3 = (((vtbl_entry*)(*(int *)(param_1 + 4)))[4].fn)
                        (((vtbl_entry*)(*(int *)(param_1 + 4)))[4].adj + param_1,*puVar4);
      if (iVar3 == 0) {
        sVar1 = *(short *)(*(int *)(param_1 + 4) + 0x18);
        pcVar2 = *(code **)(*(int *)(param_1 + 4) + 0x1c);
        uVar5 = *(uint32_t *)(param_2 + 0x20);
        *puVar9 = param_4;
        uVar8 = (*pcVar2)(sVar1 + param_1,puVar4,uVar5,param_3,*puVar9);
      }
      else {
        uVar6 = 0;
        if (*(int *)(puVar4 + 2) != 0) {
          do {
            uVar7 = uVar6 + 1;
            uVar5 = exif_subifd_tag_entry_get_subifd((ExifSubIfdTagEntry *)(uintptr_t)((int)puVar4),uVar6);
            uVar8 = traverse_tree_with_virtual_handlers(param_1,uVar5,param_3,uVar7);
            uVar6 = uVar7;
          } while (uVar7 < *(uint *)(puVar4 + 2));
        }
      }
      if (uVar8 == 0) break;
      puVar4 = (uint16_t *)exif_ifd_table_next((ExifIfdTable *)(uintptr_t)(param_2));
    }
    uVar8 = (uint)(puVar4 == (uint16_t *)0x0);
    if ((uVar8 != 0) && (*(int *)(param_2 + 0x2c) != 0)) {
      uVar8 = traverse_tree_with_virtual_handlers(param_1,*(int *)(param_2 + 0x2c),param_3 + 1,0);
    }
  }
  return uVar8;
}

/* @k10d cls_105b979c_new @ 0x104cef80
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x105b979c; returns param_1)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b979c (vtable 0x105b979c, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x105b979c; returns param_1
 * @end */

uint32_t * cls_105b979c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x40), param_1 != (uint32_t *)0x0)) {
    cls_1059e100_new(param_1);
    rtos_task_new((RtosTask *)((param_1 + 1)));
    *param_1 = 0x105b979c/*ROM*/;
    param_1[5] = 0x105b97cc/*ROM*/;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 6))));
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 8)));
    param_1[0xe] = 0;
    param_1[0xf] = 0;
  }
  return param_1;
}

/* @k10d cls_105b979c_delete @ 0x104cefec
 * name: verified (structural evidence: stores vtable 0x105b979c to *this; heap_free(this) under (param_2 & 1))
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b979c (vtable 0x105b979c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b979c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b979c_delete(cls_105b979c *param_1,uint param_2)

{
  if (param_1 != (cls_105b979c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b979c/*ROM*/);
    param_1->field_0x14 = 0x105b97cc/*ROM*/;
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x20,2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x18), 2);
    rtos_task_delete((RtosTask *)(&param_1->field_0x4),0);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_fields_with_helpers_104cf056 @ 0x104cf056
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Initializes three fields of a 0x40-byte object by calling three helper functions with
 *   fixed parameters.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls three unnamed helpers. It
 *   passes offsets 4, 0x18, and 0x24 within the object to rtos_task_alloc_and_create,
 *   wait_flg_obj, and forward_three_args_to_helper_10459edc respectively. The first call
 *   uses arguments 0x10, 0x1000, and 4; the second uses 0; the third uses 1, 1. It returns
 *   1. The specific roles of the callees and the object are unknown.
 * @end */

uint32_t imaging_ctx_init_object_fields_with_helpers(cls_105b979c *param_1)

{
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),0x10,0x1000,4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x18), 0);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x20))[1]), 1, 1);
  return 1;
}

/* @k10d initialize_subsystem_with_four_channels @ 0x104cf096
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Allocates and configures a subsystem object with four child channel objects linked to a
 *   parent.
 * summary:
 *   The function allocates a 0x20-byte object via heap_alloc and stores it at offset 0x38
 *   of the parent structure. It creates a parent object
 *   (gui_factory_get_instance) and four child objects (gui_factory_create_component) with IDs
 *   0x4000000 through 0x4000003, configuring them with parameters like 0x240 and 0x20. The
 *   children are linked to the parent via gui_container_add_child, and the parent is
 *   associated with the 0x20-byte object via ui_screen_set_event_ctx. The specific
 *   subsystem (display, sensor, etc.) is not determinable from the available callee names.
 * @end */

uint32_t initialize_subsystem_with_four_channels(cls_105b979c *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  int *piVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  uint8_t *puVar7;
  int iVar8;
  
  piVar1 = (int *)heap_alloc((void *)0x20);
  param_1->field_0x38 = (uintptr_t)(piVar1);
  if (piVar1 != (int *)0x0) {
    ui_screen_new((UiScreenBase *)(uintptr_t)piVar1);
    (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1,0);
    iVar8 = *(int *)param_1->field_0x38;
    (((vtbl_entry*)(iVar8))[8].fn)((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar8))[8].adj,0);
  }
  pvVar2 = (void *)gui_factory_get_instance();
  param_1->field_0x3c = (uintptr_t)(pvVar2);
  gui_factory_register_info_table(pvVar2,(uint *)0x105b9838/*ROM*/,param_3,param_4);
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x3c),(void *)0x4000000,(void *)(0),(void *)(0));
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x3c),(void *)0x4000001,(void *)0x20,(void *)0xc0);
  gui_glyph_text_set_mode_and_flag(pvVar3,0x240,1);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x3c),(void *)0x4000002,(void *)0x20,(void *)0xf0);
  gui_glyph_text_set_mode_and_flag(pvVar4,0x240,1);
  puVar7 = (uint8_t *)0x78;
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x3c),(void *)0x4000003,(void *)0x20,(void *)0x78);   /* stock: ldi #0x78,r7 */
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x240,1);
  pvVar6 = (void *)0x1;
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x90,1);   /* stock: ldi #1,r6 in the delay slot */
  gui_container_add_child(pvVar2,pvVar3,pvVar6,puVar7);
  gui_container_add_child(pvVar2,pvVar4,pvVar6,puVar7);
  gui_container_add_child(pvVar2,pvVar5,pvVar6,puVar7);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)pvVar3 + (int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8),0);
  (((vtbl_entry*)(*(int *)((int)pvVar4 + 0xc)))[1].fn)
            ((int)pvVar4 + (int)*(short *)(*(int *)((int)pvVar4 + 0xc) + 8),0);
  (((vtbl_entry*)(*(int *)((int)pvVar5 + 0xc)))[1].fn)
            ((int)pvVar5 + (int)*(short *)(*(int *)((int)pvVar5 + 0xc) + 8),0);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x38),(void *)(pvVar2));
  return 1;
}

/* @k10d invoke_virtual_slot_on_nested_object_104cf21e @ 0x104cf21e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 240_menu_event_system (unit names are model-proposed)
 * @end */

void imaging_ctx_invoke_vtable_on_nested_object(cls_105b979c *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x38;
  (((vtbl_entry*)(iVar1))[9].fn)((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar1))[9].adj);
  return;
}

/* @k10d store_value_and_set_flag_104cf23a @ 0x104cf23a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 240_menu_event_system (unit names are model-proposed)
 * @end */

bool imaging_ctx_store_value_and_set_flag(int param_1,void *param_2,int param_3)

{
  bool bVar1;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x20),param_2);
  if (bVar1) {
    *(uint32_t *)(param_1 + 0x2c) = *(uint32_t *)(param_3 * 8 + 0x105b975c/*ROM*/);
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x18)), *(uint32_t *)((int)param_3 * 8 + 0x105b975c + 4));
  }
  return bVar1;
}

/* @k10d poll_display_state_and_dispatch @ 0x104cf27e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Continuously polls a state flag at param_1+0x18 and dispatches to virtual methods or
 *   display-off based on the flag's bit pattern.
 * summary:
 *   This function runs an infinite loop that calls eventflag_wai_flg to read a state value
 *   into a local variable, then eventflag_clr_flg to update the state. It branches on the
 *   low 8 bits of this state: if bit 0 is set, it either calls display_off_locked or
 *   invokes virtual methods on an object at param_1+0x38; if bit 0 is clear, it performs
 *   various combinations of calls to register_menu_item_with_status_104cf4e6,
 *   build_and_send_two_param_message, and virtual method slot 5 (offset 0x2c) on the object
 *   at param_1+0x38. The loop ends each iteration by calling invoke_listener_slot_two on
 *   param_1+0x20.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void poll_display_state_and_dispatch(cls_105b979c *param_1)

{
  char cVar3;
  int iVar1;
  uint32_t *puVar2;
  uint uStack_c;
  
  uStack_c = 0;
  do {
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(&param_1->field_0x18), 0xffffffff, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x18), uStack_c);
    if ((uStack_c & 1) == 0) {
      if ((uStack_c & 2) == 0) {
        if ((uStack_c & 4) == 0) {
          if ((uStack_c & 8) == 0) {
            if ((uStack_c & 0x10) == 0) {
              if ((uStack_c & 0x20) == 0) {
                if ((uStack_c & 0x40) == 0) {
                  if ((uStack_c & 0x80) == 0) goto code_r0x104cf4cc;
                  register_menu_item_with_status_104cf4e6((int)(param_1),(int)(1));
                  build_and_send_two_param_message((int)(param_1),(int)(1));
                  iVar1 = *(int *)param_1->field_0x38;
                  (((vtbl_entry*)(iVar1))[5].fn)
                            ((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar1))[5].adj);
                }
                else {
                  register_menu_item_with_status_104cf4e6((int)(param_1),(int)(0));
                  build_and_send_two_param_message((int)(param_1),(int)(0));
                  iVar1 = *(int *)param_1->field_0x38;
                  (((vtbl_entry*)(iVar1))[5].fn)
                            ((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar1))[5].adj);
                }
              }
              else {
                build_and_send_two_param_message((int)(param_1),(int)(1));
                iVar1 = *(int *)param_1->field_0x38;
                (((vtbl_entry*)(iVar1))[5].fn)
                          ((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar1))[5].adj);
              }
            }
            else {
              build_and_send_two_param_message((int)(param_1),(int)(0));
              iVar1 = *(int *)param_1->field_0x38;
              (((vtbl_entry*)(iVar1))[5].fn)((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar1))[5].adj);
            }
          }
          else {
            register_menu_item_with_status_104cf4e6((int)(param_1),(int)(1));
            iVar1 = *(int *)param_1->field_0x38;
            (((vtbl_entry*)(iVar1))[5].fn)((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar1))[5].adj);
          }
        }
        else {
          register_menu_item_with_status_104cf4e6((int)(param_1),(int)(0));
          iVar1 = *(int *)param_1->field_0x38;
          (((vtbl_entry*)(iVar1))[5].fn)((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar1))[5].adj);
        }
      }
      else {
        iVar1 = menu_item_register((int)param_1->field_0x38,0x4000003);
        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
        iVar1 = *(int *)param_1->field_0x38;
        (((vtbl_entry*)(iVar1))[5].fn)((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar1))[5].adj);
      }
      ui_screen_request_sync_pair_b((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x38),(int)(1));
    }
    else {
      cVar3 = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)param_1->field_0x38);
      if (cVar3 == '\0') {
        puVar2 = (uint32_t *)get_or_init_sram_block_1052b6fc();
        display_off_locked(puVar2);
      }
      else {
        iVar1 = menu_item_register((int)param_1->field_0x38,0x4000001);
        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
        iVar1 = menu_item_register((int)param_1->field_0x38,0x4000002);
        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
        iVar1 = menu_item_register((int)param_1->field_0x38,0x4000003);
        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
        ui_screen_request_sync_pair_b((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x38),(int)(0));
        iVar1 = *(int *)param_1->field_0x38;
        (((vtbl_entry*)(iVar1))[6].fn)((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar1))[6].adj);
      }
    }
code_r0x104cf4cc:
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)(AsyncListenerSlot *)(int *)&param_1->field_0x20,*(uint32_t *)((int)&param_1->field_0x20 + 0xc),0);
  } while( true );
}

/* @k10d register_menu_item_with_status_104cf4e6 @ 0x104cf4e6
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Constructs a two-byte command from a local state buffer and dispatches it to a
 *   companion object.
 * summary:
 *   The function initializes a local state structure via heap_alloc_one_byte_1045926e, then
 *   reads two 16-bit values (or a 32-bit value split into bytes) using
 *   return_global_word_104592ce and return_global_word_104592d8. It formats these values
 *   into a buffer using format_string_to_buffer_10545140 with a base address in ROM
 *   (0x105b97e4 or 0x105b9800). It then retrieves an object pointer from param_1+0x38 via
 *   menu_item_register, sends the formatted buffer to it using gui_glyph_text_draw, and finally
 *   invokes a virtual method (slot 2) on that object with an argument of 1. The function
 *   cleans up the local state with heap_free_if_flagged.
 * @end */

__attribute__((noinline, noipa)) void register_menu_item_with_status_104cf4e6(int param_1,int param_2)

{
  ushort uVar4;
  ushort uVar5;
  int iVar1;
  uint uVar2;
  void *pvVar3;
  char *pcVar6;
  /* stock frame offsets 0x80..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_80[8];
    uint8_t pad_0_[28];
    byte abStack_5c[83];
    uint8_t uStack_9;
  } frame_;
  camera_model_info_new((int)&frame_.uStack_9);
  if (param_2 == 0) {
    uVar4 = camera_model_info_get_fw_major();
    uVar5 = camera_model_info_get_fw_major();
    pcVar6 = (char *)0x105b9800/*ROM*/;
    format_string_to_buffer_10545140(frame_.abStack_5c,pcVar6,(int)(uint)uVar4 >> 8,(int)(uVar5 & 0xff));
  }
  else {
    uVar4 = camera_model_info_get_fw_major();
    uVar5 = camera_model_info_get_fw_major();
    iVar1 = camera_model_info_get_fw_minor((uint32_t)(&frame_.uStack_9));
    uVar2 = camera_model_info_get_fw_minor((uint32_t)(&frame_.uStack_9));
    pcVar6 = (char *)0x105b97e4/*ROM*/;
    format_string_to_buffer_10545140(frame_.abStack_5c,pcVar6,(int)(uint)uVar4 >> 8,(int)(uVar5 & 0xff),iVar1 >> 8,(int)(uVar2 & 0xff));
  }
  pvVar3 = (void *)menu_item_register(*(int *)(param_1 + 0x38),0x4000001);
  gui_glyph_text_draw(pvVar3,frame_.abStack_5c);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)pvVar3 + (int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8),1);
  camera_model_info_delete(&frame_.uStack_9,2);
  return;
}

/* @k10d build_and_send_two_param_message @ 0x104cf5d4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Constructs a message from two or four parameters and dispatches it to a target object.
 * summary:
 *   The function allocates a temporary object (cls_105a6f84), retrieves a context pointer
 *   via cpucom_channel_mgr_get_instance, and populates the object with values from
 *   cpucom_pkt_n_get_byte0/932 (and 96e/98c if param_2 is non-zero). It then
 *   formats these values into a buffer using format_string_to_buffer_10545140 with a mode-
 *   dependent string pointer, retrieves a target object from param_1+0x38, and sends the
 *   buffer to it via gui_glyph_text_draw and a virtual call. The temporary object is deleted at the
 *   end.
 * @end */

__attribute__((noinline, noipa)) void build_and_send_two_param_message(int param_1,int param_2)

{
  int iVar1;
  void *pvVar2;
  void *pvVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  byte abStack_64 [80];
  cls_105a6f84 cStack_14;
  cpucom_pkt_n_new((CpucomPktN *)(uintptr_t)(&cStack_14));
  iVar1 = cpucom_channel_mgr_get_instance();
  cpucom_status_get_pkt_n((CpucomStatusChannel *)(uintptr_t)(*(int *)(iVar1 + 0x1c)),&cStack_14);
  if (param_2 == 0) {
    pvVar2 = (void *)cpucom_pkt_n_get_byte0((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    pvVar3 = (void *)cpucom_pkt_n_get_byte1((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    format_string_to_buffer_10545140(abStack_64,(char *)0x105b9828/*ROM*/,pvVar2,pvVar3);
  }
  else {
    pvVar2 = (void *)cpucom_pkt_n_get_byte0((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    pvVar3 = (void *)cpucom_pkt_n_get_byte1((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    uVar4 = cpucom_pkt_n_get_byte2((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    uVar5 = cpucom_pkt_n_get_byte3((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    format_string_to_buffer_10545140(abStack_64,(char *)0x105b980c/*ROM*/,pvVar2,pvVar3,uVar4,uVar5);
  }
  pvVar2 = (void *)menu_item_register(*(int *)(param_1 + 0x38),0x4000002);
  gui_glyph_text_draw(pvVar2,abStack_64);
  (((vtbl_entry*)(*(int *)((int)pvVar2 + 0xc)))[1].fn)
            ((int)pvVar2 + (int)*(short *)(*(int *)((int)pvVar2 + 0xc) + 8),1);
  cpucom_pkt_n_delete((CpucomPktN *)(uintptr_t)(&cStack_14), 2);
  return;
}

/* @k10d call_helper_and_set_flag_104cf6c8 @ 0x104cf6c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the object and a parameter, then sets byte offset 9 of the object
 *   to 1.
 * summary:
 *   The function takes a pointer param_1 and a 16-bit param_2. It invokes
 *   gui_rect_frame_set_border_width with both arguments, then writes the value 1 to the byte
 *   at offset 9 of the object pointed to by param_1. The role of
 *   gui_rect_frame_set_border_width is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */

void imaging_ctx_call_helper_and_set_flag(int *param_1,uint16_t param_2)

{
  gui_rect_frame_set_border_width((GuiRectFrame *)(uintptr_t)(*param_1),param_2);
  *(uint8_t *)((int)param_1 + 9) = 1;
  return;
}

/* @k10d dispatch_command_by_type_byte @ 0x104d2476
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * @end */

uint32_t dispatch_command_by_type_byte(cls_105b9e6c *param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  uint32_t uVar5;
  
  cVar1 = *(char *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x10)), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    if (cVar1 == '\x06') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = param_1->field_0xc;
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp2f_02((CpucomCamCtrl *)(uintptr_t)(uVar5),uVar4 & 0xff);
    }
    else if (cVar1 == '\a') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = param_1->field_0xc;
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp2f_03((CpucomCamCtrl *)(uintptr_t)(uVar5),iVar3 != 0,uVar4 & 0xff);
    }
    else if (cVar1 == '\b') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = param_1->field_0xc;
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp1f_02((CpucomCamCtrl *)(uintptr_t)(uVar5),uVar4 & 0xff);
    }
    else if (cVar1 == '\t') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = param_1->field_0xc;
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp1f_39((CpucomCamCtrl *)(uintptr_t)(uVar5),uVar4 & 0xff);
    }
    else {
      if (cVar1 != '\n') {
        return 0x81;
      }
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = param_1->field_0xc;
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp1f_2e((CpucomCamCtrl *)(uintptr_t)(uVar5),uVar4 & 0xff);
    }
    uVar5 = 0;
  }
  else {
    uVar5 = 0x84;
  }
  return uVar5;
}

/* @k10d build_mode_settings_snapshot_104d25d0 @ 0x104d25d0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Populates a 54-entry integer array with camera settings and computed parameters for the
 *   current shooting mode.
 * summary:
 *   The function refreshes the settings working copy, instantiates four helper objects
 *   (cls_105a6d8c, cls_105a6abc, cls_105a6cfc, cls_105a6ef4), and extracts numerous
 *   parameters via virtual calls and setting_get. It branches on a mode identifier (uVar7)
 *   to select specific setting offsets and compute derived values (e.g., via
 *   ev_map_mode_code_to_index_1045b3e8, lookup_two_byte_table_entry_1045a690) before writing
 *   them into the output array param_2. The function returns the constant 0x36 (54),
 *   indicating the number of entries filled.
 * @end */

/* WARNING: Instruction at (ram,0x104d270e) overlaps instruction at (ram,0x104d270c)
    */

uint32_t imaging_ctx_build_mode_settings_snapshot(int param_1,int *param_2)

{
  void *puVar1;
  uint32_t uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  uint32_t uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  ushort uVar17;
  uint8_t uVar18;
  int *piVar19;
  uint8_t local_178 [20];
  uint32_t uStack_12c;
  uint32_t uStack_128;
  int iStack_110;
  int iStack_e8;
  int iStack_e4;
  cls_105a6d8c acStack_ac [7];
  cls_105a6abc acStack_90 [5];
  cls_105a6cfc acStack_7c [19];
  cls_105a6ef4 acStack_30 [8];
  ushort auStack_10[4];
  
  piVar19 = (int *)local_178;
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  uVar2 = get_or_init_heap_block();
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_ac));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_ac);
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 3);
  uVar3 = uVar3 & 0xff;
  uVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x29);
  uVar4 = uVar4 & 0xff;
  iVar5 = cpucom_body_status_has_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x2a);
  uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0);
  uVar7 = uVar6 & 0xff;
  iVar8 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x2b);
  iVar9 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0xc);
  iVar10 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0xd);
  iVar11 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0xe);
  iVar9 = cpucom_cam_ctrl_mode_params_to_idx((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),iVar9,iVar10,iVar11);
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_90));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_90);
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_7c));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_7c);
  cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(acStack_30));
  cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_30);
  uVar18 = (uint8_t)uVar6;
  if (0 < iVar8) {
    iVar10 = (iVar8 + -1) * 0x80;
    *param_2 = iVar8;
    uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 7);
    iVar8 = ev_map_mode_code_to_index_1045b3e8(uVar2,uVar6 & 0xff,uVar7);
    param_2[1] = iVar8;
    if (uVar3 == 0) {
      iVar8 = 0x12a;
    }
    else {
      iVar8 = 299;
    }
    uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar8 + iVar10);
    uVar12 = ev_map_index_to_code_value(uVar2,uVar12);
    iVar8 = lookup_exposure_compensation_table(uVar2,uVar3,uVar12);
    param_2[2] = iVar8;
    param_2[3] = 0x100;
    if ((uVar7 == 0x10) || (uVar7 == 0x11)) {
      param_2[4] = 1;
      uVar6 = 0xb4;
    }
    else {
      auStack_10[0] = 0;
      auStack_10[1] = 0;
      uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x2e);
      uVar13 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_90),5);
      *piVar19 = (int)&auStack_10[0];
      piVar19[1] = (int)&auStack_10[1];
      piVar19[2] = (int)acStack_30;
      validate_and_lookup_pair(uVar2,uVar6 & 0xff,uVar3,uVar13 & 0xff,(uint16_t *)*piVar19,
                   (uint16_t *)piVar19[1],(int *)piVar19[2]);
      param_2[4] = (uint)auStack_10[0];
      uVar6 = (uint)auStack_10[1];
    }
    param_2[5] = uVar6;
    uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x2f);
    uVar13 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_90),0x10);
    iVar8 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_90),0x12);
    iVar11 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_7c), 0x29);
    iVar14 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_7c), 1);
    iVar15 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_7c), 8);
    iVar16 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_90),0x13);
    *(char *)((int)piVar19 + 3) = (char)iVar8;
    *(char *)((int)piVar19 + 7) = (char)iVar11;
    *(char *)((int)piVar19 + 0xb) = (char)iVar14;
    *(short *)((int)piVar19 + 0xe) = (short)iVar15;
    *(char *)((int)piVar19 + 0x13) = (char)iVar16;
    iVar8 = dispatch_rtos_call_with_conditional_args(uVar2,uVar6 & 0xff,uVar3,uVar13 & 0xff,*(byte *)((int)piVar19 + 3),
                         *(uint8_t *)((int)piVar19 + 7),*(uint8_t *)((int)piVar19 + 0xb),
                         *(uint16_t *)((int)piVar19 + 0xe),*(byte *)((int)piVar19 + 0x13));
    param_2[6] = iVar8;
    param_2[7] = 10;
    uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x31);
    iVar8 = lookup_two_byte_table_entry_1045a89c(uVar2,uVar3,uVar6 & 0xff);
    param_2[8] = iVar8;
    param_2[9] = 10;
    iVar8 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0xf);
    param_2[10] = iVar8;
    uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x11);
    iVar8 = ev_map_index_to_offset_1045a954(uVar2,1,uVar6 & 0xff);
    param_2[0xb] = iVar8;
    param_2[0xc] = 10;
    iVar8 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x12);
    param_2[0xd] = iVar8;
    iVar8 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x128);
    param_2[0xe] = iVar8;
    iVar8 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x16b);
    param_2[0xf] = iVar8;
    if (iVar8 == 1) {
      iVar8 = 0x16c;
code_r0x104d295c:
      iVar8 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar8 + iVar10);
      param_2[0x10] = iVar8;
    }
    else {
      if (iVar8 == 2) {
        iVar8 = 0x16d;
        goto code_r0x104d295c;
      }
      if (iVar8 == 3) {
        iVar8 = 0x16e;
        goto code_r0x104d295c;
      }
      if (iVar8 == 4) {
        iVar8 = 0x16f;
        goto code_r0x104d295c;
      }
      param_2[0x10] = 0;
    }
    uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0xb);
    if ((((((uVar7 == 0xf) || (uVar7 == 8)) || (uVar7 == 0xb)) || ((uVar7 == 9 || (uVar7 == 0xc))))
        || ((uVar7 == 0x10 || (uVar7 == 0x11)))) ||
       ((uVar7 != 0xd) && (uVar7 != 0xe) && (iVar5 == 0))) {
      *(uint8_t *)((int)piVar19 + 3) = uVar18;
      uVar17 = lookup_two_byte_table_entry_1045a6c0(uVar2,uVar6 & 0xff,uVar4,uVar3,*(char *)((int)piVar19 + 3));
      uVar6 = (uint)uVar17;
    }
    else {
      uVar6 = 0;
    }
    param_2[0x11] = uVar6;
    if (uVar4 == 0) {
      uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x12d);
      uStack_128 = ev_read_byte_from_rodata_table(uVar2,uVar12);
      uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x12e);
    }
    else if (uVar3 == 0) {
      uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x133);
      uStack_128 = ev_read_byte_from_rodata_table(uVar2,uVar12);
      uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x134);
    }
    else {
      uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x130);
      uStack_128 = ev_read_byte_from_rodata_table(uVar2,uVar12);
      uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x131);
    }
    uVar12 = ev_read_byte_from_rodata_table(uVar2,uVar12);
    iVar5 = lookup_two_byte_table_entry_1045a690(uVar2,uStack_128,uVar4,uVar3);
    param_2[0x12] = iVar5;
    iVar5 = lookup_two_byte_table_entry_1045a690(uVar2,uVar12,uVar4,uVar3);
    param_2[0x13] = iVar5;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x15);
    param_2[0x14] = iVar5;
    iVar11 = 0;
    iVar8 = 0;
    puVar1 = DAT_105b9d04/*ROM*/;
    do {
      if (*(int *)((char*)puVar1 + 0xb4) == iVar5) {
        iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),
                             *(int *)(DAT_105b9dbc/*ROM*/ + iVar11 * 0xc) + iVar10);
        param_2[0x15] = iVar5;
        iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),
                             *(int *)(DAT_105b9dc0/*ROM*/ + iVar11 * 0xc) + iVar10);
        param_2[0x16] = iVar5;
        break;
      }
      iVar11 = iVar11 + 1;
      iVar8 = iVar8 + 0xc;
      puVar1 = (char*)puVar1 + 0xc;
    } while (iVar8 < 0xb4);
    uVar12 = get_or_init_heap_block();
    uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x1b);
    iVar5 = map_mode_code_to_index_1045b5a6(uVar12,uVar6 & 0xff);
    param_2[0x17] = iVar5;
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x162);
    param_2[0x18] = iVar5;
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x163);
    param_2[0x19] = iVar5;
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x164);
    param_2[0x1a] = iVar5;
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x160);
    param_2[0x1b] = iVar5;
    if (iVar5 == 0) {
      iStack_e4 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x168);
      iStack_e8 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x169);
      iVar5 = 0x16a;
    }
    else {
      iStack_e4 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x165);
      iStack_e8 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x166);
      iVar5 = 0x167;
    }
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar5 + iVar10);
    param_2[0x1c] = iStack_e4;
    param_2[0x1d] = iStack_e8;
    param_2[0x1e] = iVar5;
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xc2);
    param_2[0x1f] = iVar5;
    param_2[0x20] = uVar3;
    param_2[0x21] = uVar4;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 5);
    param_2[0x22] = iVar5;
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xab);
    param_2[0x23] = iVar5;
    param_2[0x24] = uVar7;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 1);
    param_2[0x25] = iVar5;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 6);
    param_2[0x26] = iVar5;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 8);
    param_2[0x27] = iVar5;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 9);
    param_2[0x28] = iVar5;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 10);
    param_2[0x29] = iVar5;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x27);
    param_2[0x2a] = iVar5;
    uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x28);
    iVar5 = ev_map_mode_code_to_index_1045b3e8(uVar2,uVar3 & 0xff,uVar7);
    param_2[0x2b] = iVar5;
    param_2[0x2c] = iVar9;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 2);
    param_2[0x2d] = iVar5;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x2c);
    param_2[0x2e] = iVar5;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x2d);
    param_2[0x2f] = iVar5;
    iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x13);
    param_2[0x30] = iVar5;
    iVar5 = map_mode_index_to_code_1045b524(uVar2,uVar7);
    param_2[0x31] = iVar5;
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xb0);
    param_2[0x32] = iVar5;
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xbb);
    param_2[0x33] = iVar5;
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xc3);
    param_2[0x34] = iVar5;
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar10 + 0x138);
    if (iVar5 == 0xd) {
      iVar5 = 0x156;
    }
    else if (iVar5 == 0xe) {
      iVar5 = 0x159;
    }
    else {
      iVar5 = 0x153;
    }
    iVar8 = *(int *)(param_1 + 0x14);
    iVar5 = iVar5 + iVar10;
    goto LAB_104d3406;
  }
  *param_2 = iVar8;
  uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 7);
  iVar8 = ev_map_mode_code_to_index_1045b3e8(uVar2,uVar6 & 0xff,uVar7);
  param_2[1] = iVar8;
  iVar8 = 2;
  if (uVar3 != 0) {
    iVar8 = 3;
  }
  uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar8);
  uVar12 = ev_map_index_to_code_value(uVar2,uVar12);
  iVar8 = lookup_exposure_compensation_table(uVar2,uVar3,uVar12);
  param_2[2] = iVar8;
  param_2[3] = 0x100;
  if ((uVar7 == 0x10) || (uVar7 == 0x11)) {
    param_2[4] = 1;
    uVar6 = 0xb4;
  }
  else {
    auStack_10[2] = 0;
    auStack_10[3] = 0;
    uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x2e);
    uVar13 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_90),5);
    *piVar19 = (int)&auStack_10[2];
    piVar19[1] = (int)&auStack_10[3];
    piVar19[2] = (int)acStack_30;
    validate_and_lookup_pair(uVar2,uVar6 & 0xff,uVar3,uVar13 & 0xff,(uint16_t *)*piVar19,
                 (uint16_t *)piVar19[1],(int *)piVar19[2]);
    param_2[4] = (uint)auStack_10[2];
    uVar6 = (uint)auStack_10[3];
  }
  param_2[5] = uVar6;
  uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x2f);
  uVar13 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_90),0x10);
  iVar8 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_90),0x12);
  iVar10 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_7c), 0x29);
  iVar11 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_7c), 1);
  iVar14 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_7c), 8);
  iVar15 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_90),0x13);
  *(char *)((int)piVar19 + 3) = (char)iVar8;
  *(char *)((int)piVar19 + 7) = (char)iVar10;
  *(char *)((int)piVar19 + 0xb) = (char)iVar11;
  *(short *)((int)piVar19 + 0xe) = (short)iVar14;
  *(char *)((int)piVar19 + 0x13) = (char)iVar15;
  iVar8 = dispatch_rtos_call_with_conditional_args(uVar2,uVar6 & 0xff,uVar3,uVar13 & 0xff,*(byte *)((int)piVar19 + 3),
                       *(uint8_t *)((int)piVar19 + 7),*(uint8_t *)((int)piVar19 + 0xb),
                       *(uint16_t *)((int)piVar19 + 0xe),*(byte *)((int)piVar19 + 0x13));
  param_2[6] = iVar8;
  param_2[7] = 10;
  uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x31);
  iVar8 = lookup_two_byte_table_entry_1045a89c(uVar2,uVar3,uVar6 & 0xff);
  param_2[8] = iVar8;
  param_2[9] = 10;
  iVar8 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0xf);
  param_2[10] = iVar8;
  uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x11);
  iVar8 = ev_map_index_to_offset_1045a954(uVar2,1,uVar6 & 0xff);
  param_2[0xb] = iVar8;
  param_2[0xc] = 10;
  iVar8 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x12);
  param_2[0xd] = iVar8;
  iVar8 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0);
  param_2[0xe] = iVar8;
  iVar8 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x5b);
  param_2[0xf] = iVar8;
  if (iVar8 == 1) {
    iVar8 = 0x5c;
LAB_104d3012:
    iVar8 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar8);
    param_2[0x10] = iVar8;
  }
  else {
    if (iVar8 == 2) {
      iVar8 = 0x5d;
      goto LAB_104d3012;
    }
    if (iVar8 == 3) {
      iVar8 = 0x5e;
      goto LAB_104d3012;
    }
    if (iVar8 == 4) {
      iVar8 = 0x5f;
      goto LAB_104d3012;
    }
    param_2[0x10] = 0;
  }
  uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0xb);
  if ((((uVar7 == 0xf) || (uVar7 == 8)) || (uVar7 == 0xb)) ||
     (((uVar7 == 9 || (uVar7 == 0xc)) || ((uVar7 == 0x10 || (uVar7 == 0x11)))))) {
    *(uint8_t *)((int)piVar19 + 3) = uVar18;
LAB_104d307c:
    uVar17 = lookup_two_byte_table_entry_1045a6c0(uVar2,uVar6 & 0xff,uVar4,uVar3,*(char *)((int)piVar19 + 3));
    uVar6 = (uint)uVar17;
  }
  else if ((uVar7 == 0xd) || (uVar7 == 0xe)) {
    uVar6 = 0;
  }
  else {
    if (iVar5 == 0) {
      *(uint8_t *)((int)piVar19 + 3) = uVar18;
      goto LAB_104d307c;
    }
    uVar6 = 0;
  }
  param_2[0x11] = uVar6;
  if (uVar4 == 0) {
    uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),5);
    uStack_12c = ev_read_byte_from_rodata_table(uVar2,uVar12);
    uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),6);
  }
  else if (uVar3 == 0) {
    uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xb);
    uStack_12c = ev_read_byte_from_rodata_table(uVar2,uVar12);
    uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xc);
  }
  else {
    uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),8);
    uStack_12c = ev_read_byte_from_rodata_table(uVar2,uVar12);
    uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),9);
  }
  uVar12 = ev_read_byte_from_rodata_table(uVar2,uVar12);
  iVar5 = lookup_two_byte_table_entry_1045a690(uVar2,uStack_12c,uVar4,uVar3);
  param_2[0x12] = iVar5;
  iVar5 = lookup_two_byte_table_entry_1045a690(uVar2,uVar12,uVar4,uVar3);
  param_2[0x13] = iVar5;
  iVar8 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x15);
  param_2[0x14] = iVar8;
  iVar5 = 0;
  iVar10 = 0;
  do {
    if (*(int *)(DAT_105b9d04/*ROM*/ + iVar10) == iVar8) {
      iVar8 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),*(int *)(DAT_105b9d08/*ROM*/ + iVar5 * 0xc));
      param_2[0x15] = iVar8;
      iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),*(int *)(DAT_105b9d0c/*ROM*/ + iVar5 * 0xc));
      param_2[0x16] = iVar5;
      break;
    }
    iVar10 = iVar10 + 0xc;
    iVar5 = iVar5 + 1;
  } while (iVar10 < 0xb4);
  uVar12 = get_or_init_heap_block();
  uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x1b);
  iVar5 = map_mode_code_to_index_1045b5a6(uVar12,uVar6 & 0xff);
  param_2[0x17] = iVar5;
  iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x52);
  param_2[0x18] = iVar5;
  iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x53);
  param_2[0x19] = iVar5;
  iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x54);
  param_2[0x1a] = iVar5;
  iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x50);
  param_2[0x1b] = iVar5;
  if (iVar5 == 0) {
    iStack_110 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x58);
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x59);
    iVar8 = 0x5a;
  }
  else {
    iStack_110 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x55);
    iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x56);
    iVar8 = 0x57;
  }
  iVar8 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar8);
  param_2[0x1c] = iStack_110;
  param_2[0x1d] = iVar5;
  param_2[0x1e] = iVar8;
  iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xc2);
  param_2[0x1f] = iVar5;
  param_2[0x20] = uVar3;
  param_2[0x21] = uVar4;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 5);
  param_2[0x22] = iVar5;
  iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xab);
  param_2[0x23] = iVar5;
  param_2[0x24] = uVar7;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 1);
  param_2[0x25] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 6);
  param_2[0x26] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 8);
  param_2[0x27] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 9);
  param_2[0x28] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 10);
  param_2[0x29] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x27);
  param_2[0x2a] = iVar5;
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x28);
  iVar5 = ev_map_mode_code_to_index_1045b3e8(uVar2,uVar3 & 0xff,uVar7);
  param_2[0x2b] = iVar5;
  param_2[0x2c] = iVar9;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 2);
  param_2[0x2d] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x2c);
  param_2[0x2e] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x2d);
  param_2[0x2f] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 0x13);
  param_2[0x30] = iVar5;
  iVar5 = map_mode_index_to_code_1045b524(uVar2,uVar7);
  param_2[0x31] = iVar5;
  iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xb0);
  param_2[0x32] = iVar5;
  iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xbb);
  param_2[0x33] = iVar5;
  iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xc3);
  param_2[0x34] = iVar5;
  iVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x10);
  if (iVar5 == 0xd) {
    iVar8 = *(int *)(param_1 + 0x14);
    iVar5 = 0x2e;
  }
  else if (iVar5 == 0xe) {
    iVar8 = *(int *)(param_1 + 0x14);
    iVar5 = 0x31;
  }
  else {
    iVar8 = *(int *)(param_1 + 0x14);
    iVar5 = 0x2b;
  }
LAB_104d3406:
  uVar12 = setting_get((CameraSettingsStore *)(uintptr_t)(iVar8),iVar5);
  iVar5 = read_two_byte_table_entry(uVar2,uVar12);
  param_2[0x35] = iVar5;
  cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)(acStack_30), 2);
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_7c), 2);
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_90),2);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_ac), 2);
  return 0x36;
}

/* @k10d build_settings_output_array @ 0x104d345a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Populates a 30-element integer array with values extracted from a settings object and
 *   helper calculations.
 * summary:
 *   The function refreshes the settings working copy, instantiates a temporary object
 *   (cls_105a6d8c), and fills param_2 with 30 integers. Most values are retrieved via
 *   virtual method slot 2 (cpucom_body_status_get_field) from the temporary object
 *   using specific indices, while others are derived from setting_get and helper functions
 *   lookup_two_byte_table_entry_1045a6c0 and ev_map_code_to_value. It returns the constant
 *   0x1e (30), indicating the number of elements written.
 * @end */

uint32_t build_settings_output_array(int param_1,int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  ushort uVar7;
  uint8_t *puVar8;
  uint8_t auStack_44 [4];
  cls_105a6d8c acStack_24 [7];
  
  puVar8 = auStack_44;
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  iVar1 = camera_settings_mgr_get_instance();
  iVar1 = *(int *)(iVar1 + 4);
  uVar2 = get_or_init_heap_block();
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 3);
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(iVar1),0xb3);
  iVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0);
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0);
  *param_2 = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 1);
  param_2[1] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  param_2[2] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 6);
  param_2[3] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 7);
  param_2[4] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 8);
  param_2[5] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 9);
  param_2[6] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 10);
  param_2[7] = iVar5;
  uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xb);
  puVar8[3] = (char)iVar4;
  uVar7 = lookup_two_byte_table_entry_1045a6c0(uVar2,uVar6 & 0xff,iVar1,uVar3 & 0xff,puVar8[3]);
  param_2[8] = (uint)uVar7;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xc);
  param_2[9] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xd);
  param_2[10] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xe);
  param_2[0xb] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xf);
  param_2[0xc] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x10);
  param_2[0xd] = iVar1;
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x11);
  iVar1 = ev_map_code_to_value(uVar2,uVar3 & 0xff);
  param_2[0xe] = iVar1;
  param_2[0xf] = 10;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x12);
  param_2[0x10] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x13);
  param_2[0x11] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x14);
  param_2[0x12] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x15);
  param_2[0x13] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x16);
  param_2[0x14] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x19);
  param_2[0x15] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x1a);
  param_2[0x16] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x1d);
  param_2[0x17] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x1e);
  param_2[0x18] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x27);
  param_2[0x19] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x28);
  param_2[0x1a] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  param_2[0x1b] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2c);
  param_2[0x1c] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2d);
  param_2[0x1d] = iVar1;
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return 0x1e;
}

/* @k10d apply_three_setting_groups @ 0x104d36e6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Reads three parameter groups from a source object and writes them to the settings block
 *   via setting_set.
 * summary:
 *   The function creates a temporary object, populates it from param_1, and extracts three
 *   sets of byte values (param_2, param_3, param_4) using helper functions. It then writes
 *   these values into the settings block pointed to by *(param_1 + 0x14) using setting_set,
 *   with indices offset by a calculated base value (iVar1 * 0x80). The specific indices
 *   suggest writing to multiple related settings (e.g., 4,7,10 for the first group).
 * @end */

uint32_t apply_three_setting_groups(int param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint32_t uVar5;
  int iVar6;
  int *piVar7;
  uint8_t local_6c [12];
  int iStack_50;
  cls_105a6d8c acStack_30 [7];
  byte auStack_11[9];
  
  piVar7 = (int *)local_6c;
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_30));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_30);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_30), 0x2b);
  iVar2 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_30), 0);
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_30), 3);
  uVar3 = uVar3 & 0xff;
  uVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_30), 0x29);
  uVar4 = uVar4 & 0xff;
  uVar5 = get_or_init_heap_block();
  auStack_11[0] = 0;
  iStack_50 = 0xff;
  auStack_11[2] = 0;
  auStack_11[1] = 0;
  if (0 < (int)param_2) {
    iStack_50 = ev_map_keycode_to_index(uVar5,param_2 & 0xffff);
    *piVar7 = (int)&auStack_11[0];
    piVar7[1] = (int)&auStack_11[2];
    piVar7[2] = (int)&auStack_11[1];
    lookup_three_byte_table_entry_1045a78c(uVar5,iStack_50,uVar4,uVar3,(uint8_t *)*piVar7,(uint8_t *)piVar7[1],
                 (uint8_t *)piVar7[2]);
  }
  auStack_11[3] = 0;
  auStack_11[5] = 0;
  auStack_11[4] = 0;
  if (0 < (int)param_3) {
    iVar6 = ev_map_keycode_to_index(uVar5,param_3 & 0xffff);
    *piVar7 = (int)&auStack_11[3];
    piVar7[1] = (int)&auStack_11[5];
    piVar7[2] = (int)&auStack_11[4];
    lookup_three_byte_table_entry_1045a814(uVar5,iVar6,uVar4,uVar3,(uint8_t *)*piVar7,(uint8_t *)piVar7[1],
                 (uint8_t *)piVar7[2]);
  }
  auStack_11[6] = 0;
  auStack_11[8] = 0;
  auStack_11[7] = 0;
  if (0 < (int)param_4) {
    iVar6 = ev_map_keycode_to_index(uVar5,param_4 & 0xffff);
    *piVar7 = (int)&auStack_11[6];
    piVar7[1] = (int)&auStack_11[8];
    piVar7[2] = (int)&auStack_11[7];
    lookup_three_byte_table_entry_1045a78c(uVar5,iVar6,uVar4,uVar3,(uint8_t *)*piVar7,(uint8_t *)piVar7[1],
                 (uint8_t *)piVar7[2]);
  }
  if (iVar1 < 1) {
    if (iVar2 == 0xf) {
      if (0 < (int)param_2) {
        setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x69,iStack_50);
      }
    }
    else {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),4,(uint)auStack_11[0]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),7,(uint)auStack_11[1]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),10,(uint)auStack_11[2]);
    }
    if (0 < (int)param_3) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),5,(uint)auStack_11[3]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),8,(uint)auStack_11[4]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xb,(uint)auStack_11[5]);
    }
    if (0 < (int)param_4) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),6,(uint)auStack_11[6]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),9,(uint)auStack_11[7]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xc,(uint)auStack_11[8]);
    }
  }
  else {
    iVar1 = (iVar1 + -1) * 0x80;
    if (iVar2 == 0xf) {
      if (0 < (int)param_2) {
        setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x179,iStack_50);
      }
    }
    else {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 300,(uint)auStack_11[0]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x12f,(uint)auStack_11[1]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x132,(uint)auStack_11[2]);
    }
    if (0 < (int)param_3) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x12d,(uint)auStack_11[3]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x130,(uint)auStack_11[4]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x133,(uint)auStack_11[5]);
    }
    if (0 < (int)param_4) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x12e,(uint)auStack_11[6]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x131,(uint)auStack_11[7]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x134,(uint)auStack_11[8]);
    }
  }
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_30), 2);
  return 0;
}

/* @k10d compute_and_store_setting_value_104d39dc @ 0x104d39dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Computes a derived value from object state and stores it via setting_set.
 * summary:
 *   If param_3 is less than 1, returns 0x83. Otherwise, instantiates a temporary
 *   cls_105a6d8c object, calls cpucom_status_get_pkt_b with a field from param_1, and
 *   retrieves two values via virtual slot 2 (cpucom_body_status_get_field) with
 *   indices 0x2b and 3. It calls ev_find_exposure_value_index with these values and
 *   param_2/param_3 to produce a result. It then calculates an index based on the first
 *   retrieved value (clamped to 0x68 if <1, otherwise (val-1)*0x80 + 0x178) and calls
 *   setting_set to store the result at that index. Finally, it deletes the temporary object
 *   and returns 0.
 * @end */

uint32_t imaging_ctx_compute_and_store_setting_a(int param_1,short param_2,int param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  cls_105a6d8c acStack_24 [7];
  
  if (param_3 < 1) {
    uVar2 = 0x83;
  }
  else {
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
    cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
    iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
    uVar2 = get_or_init_heap_block();
    uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 3);
    uVar3 = ev_find_exposure_value_index(uVar2,param_2,(int)(short)param_3,uVar3 & 0xff);
    if (iVar1 < 1) {
      iVar1 = 0x68;
    }
    else {
      iVar1 = (iVar1 + -1) * 0x80 + 0x178;
    }
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1,uVar3);
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d compute_and_store_setting_value_104d3a8a @ 0x104d3a8a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Computes a value from a virtual method call and stores it via setting_set.
 * summary:
 *   Creates a temporary object of class cls_105a6d8c, passes it to cpucom_status_get_pkt_b
 *   along with a field from param_1. Calls virtual slot 2
 *   (cpucom_body_status_get_field) on the object with argument 0x2b. If the result is
 *   less than 1, uses 0; otherwise computes (result-1)*0x80 + 0x128. Stores this computed
 *   value and the low byte of param_2 into the settings block using setting_set. Cleans up
 *   the temporary object.
 * @end */

uint32_t imaging_ctx_compute_and_store_setting_b(int param_1,uint param_2)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  if (iVar1 < 1) {
    iVar1 = 0;
  }
  else {
    iVar1 = (iVar1 + -1) * 0x80 + 0x128;
  }
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1,param_2 & 0xff);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return 0;
}

/* @k10d compute_and_store_setting_value_104d3af8 @ 0x104d3af8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Computes a value from a virtual method call and stores it via setting_set.
 * summary:
 *   Creates a temporary object of class cls_105a6d8c, passes it to cpucom_status_get_pkt_b
 *   along with a field from param_1. Calls virtual slot 2
 *   (cpucom_body_status_get_field) on the object with argument 0x2b. Clamps the
 *   result to a minimum of 1, then transforms it using the formula (result-1)*0x80 + 0x129
 *   if greater than 1. Finally, calls setting_set to write the computed value and the low
 *   byte of param_2 into the settings block at param_1+0x14. Cleans up the temporary
 *   object.
 * @end */

uint32_t imaging_ctx_compute_and_store_setting_c(int param_1,uint param_2)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  if (iVar1 < 1) {
    iVar1 = 1;
  }
  else {
    iVar1 = (iVar1 + -1) * 0x80 + 0x129;
  }
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1,param_2 & 0xff);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return 0;
}

/* @k10d return_constant_0x81 @ 0x104d3b66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * @end */

uint32_t return_constant_0x81(uint32_t param_x0, uint32_t param_x1)

{
  return 0x81;
}

/* @k10d write_setting_entry_with_index @ 0x104d3b6a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Computes a setting index from a class object and writes three byte values to the
 *   settings block.
 * summary:
 *   Instantiates a temporary cls_105a6d8c object, initializes it via
 *   cpucom_status_get_pkt_b, and queries two virtual slots (0x2b and 3) to derive an index.
 *   It calls ev_quantize_exposure_value to compute a value, then uses setting_set to write
 *   param_2, the computed value, and param_5 to the settings block at an offset determined
 *   by the index (either fixed 0x6a-0x6c or calculated as (index-1)*0x80 + 0x17a-0x17c).
 * @end */

uint32_t write_setting_entry_with_index(int param_1,uint param_2,uint32_t param_3,uint32_t param_4,uint param_5)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  uVar2 = get_or_init_heap_block();
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 3);
  uVar2 = ev_quantize_exposure_value(uVar2,param_3,param_4,uVar3 & 0xff);
  if (iVar1 < 1) {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x6a,param_2 & 0xff);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x6b,uVar2);
    iVar1 = 0x6c;
  }
  else {
    iVar1 = (iVar1 + -1) * 0x80;
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x17a,param_2 & 0xff);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x17b,uVar2);
    iVar1 = iVar1 + 0x17c;
  }
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1,param_5 & 0xff);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return 0;
}

/* @k10d write_setting_by_index_and_value @ 0x104d3c50
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Writes a byte value to one or two setting slots selected by an index derived from a
 *   class query.
 * summary:
 *   Creates a temporary cls_105a6d8c object, initializes it from param_1+8, and calls
 *   virtual slot 2 (cpucom_body_status_get_field) with argument 0x2b to obtain an
 *   index. If the index is <1, it writes param_2&0xff to setting slot 0xd and, for specific
 *   param_2 values (4-6 or 0xc-0xe), also writes to slot 0xe or 0x10. If the index is >=1,
 *   it computes a base offset (index-1)*0x80 + 0x135 and writes to that slot and a nearby
 *   slot (0x136 or 0x138) based on param_2. Finally, it deletes the temporary object and
 *   returns 0.
 * @end */

uint32_t write_setting_by_index_and_value(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  uVar2 = param_2 & 0xff;
  if (iVar1 < 1) {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xd,uVar2);
    if (((param_2 == 0xc) || (param_2 == 0xd)) || (param_2 == 0xe)) {
      iVar1 = 0x10;
    }
    else {
      if (((param_2 != 4) && (param_2 != 5)) && (param_2 != 6)) goto LAB_104d3d10;
      iVar1 = 0xe;
    }
  }
  else {
    iVar1 = (iVar1 + -1) * 0x80;
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x135,uVar2);
    if (((param_2 == 0xc) || (param_2 == 0xd)) || (param_2 == 0xe)) {
      iVar1 = iVar1 + 0x138;
    }
    else {
      if (((param_2 != 4) && (param_2 != 5)) && (param_2 != 6)) goto LAB_104d3d10;
      iVar1 = iVar1 + 0x136;
    }
  }
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1,uVar2);
LAB_104d3d10:
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return 0;
}

