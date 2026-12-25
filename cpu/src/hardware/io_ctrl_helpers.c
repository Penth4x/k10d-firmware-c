/*
 * #218 IoCtrlHelpers (24 IO control driver helpers from 111_/112_): clean Phase-A consolidation
 * Consolidated from 111_menu_status_manager, 112_settings_menu_init (24 functions).
 * VA range: 0x1042ecc0..0x1042f67a.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "io_ctrl_helpers.h"
#include "sd_activity_led_driver.h"
#include "battery_monitor.h"
#include "top_lcd_subsystem.h"
#include "osd_display_driver.h"
#include "settings_snapshot.h"
#include "cpucom_fwinfo_channel.h"
#include "cpucom_status_ctx.h"
#include "osd_blitter.h"
#include "service_registry.h"
#include "spi_reg_driver.h"
#include "ae_exposure_table_helper.h"
#include "service_ctrl_mgr.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_status_channel.h"
#include "service_ctrl.h"
#include "cpucom_svc_channel.h"
#include "settings_ctx_mgr_109.h"
#include "mode_ctrl_subsys_mgr.h"
#include "rtos_semaphore.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"
#include "imaging_ctx_ops.h"
#include "core_descriptor_ops.h"
#include "shooting_mode_ctx_ops.h"
#include "mode_dispatch_ops.h"

/* @k10d dispatch_display_mode_command @ 0x1042ecc0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 111_menu_status_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_display_mode_command(int param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  void *pvVar5;
  int iVar6;
  uint32_t uVar7;
  
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x68))), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (!bVar2) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar3 = cpucom_fwinfo_get_hi3_byte4((CpucomFwInfoChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x70))));
    uVar4 = cpucom_fwinfo_get_lo5_byte4((CpucomFwInfoChannel *)(uintptr_t)(*(int **)(param_1 + 0x70)));
    uVar4 = (iVar3 << 5 | uVar4) & 0xff;
    goto LAB_1042ed4c;
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar4 = cpucom_fwinfo_get_u32_0((CpucomFwInfoChannel *)(uintptr_t)(*(int **)(param_1 + 0x70)));
    goto LAB_1042ed4c;
  case 2:
  case 6:
  case 7:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
    return 0x81;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = osd_blitter_get_sensor();
    osd_display_driver_init_lcd_panel((OsdDisplayDriver *)(uintptr_t)(*(uint32_t *)(iVar3 + 4)));
    break;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = osd_blitter_get_sensor();
    iVar6 = *(int *)(iVar3 + 4);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar3 == 0) {
      osd_display_driver_disable((OsdDisplayDriver *)(uintptr_t)(iVar6));
    }
    else {
      osd_display_driver_enable((OsdDisplayDriver *)(uintptr_t)((uint32_t)iVar6));
    }
    break;
  case 5:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    pvVar5 = (void *)service_registry_get_instance();
    uVar7 = service_registry_lookup(pvVar5,0xa9);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar3 == 0) {
      spi_reg_driver_reset_pin_low((SpiRegDriver *)(uintptr_t)uVar7);
    }
    else {
      spi_reg_driver_reset_pin_high((SpiRegDriver *)(uintptr_t)uVar7);
    }
    break;
  case 8:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    pvVar5 = (void *)service_registry_get_instance();
    pvVar5 = (void *)service_registry_lookup(pvVar5,0xcd);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar3 == 0) {
      sd_activity_led_driver_off((SdActivityLedDriver *)(void *)(pvVar5));
    }
    else {
      sd_activity_led_driver_on((SdActivityLedDriver *)(void *)(pvVar5));
    }
    break;
  case 0xe:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)top_lcd_subsystem_get_instance();
    uVar7 = *(uint32_t *)(iVar3 + 8);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    battery_monitor_set_muted((BatteryMonitor *)(uintptr_t)(uVar7),iVar3 != 0);
    break;
  case 0xf:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar3 = (int)(uintptr_t)top_lcd_subsystem_get_instance();
    iVar3 = battery_monitor_is_muted((BatteryMonitor *)(uintptr_t)(*(uint32_t *)(iVar3 + 8)));
    uVar4 = (uint)(iVar3 != 0);
LAB_1042ed4c:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar4, 0);
    break;
  default:
    return 0x81;
  }
  return 0;
}

/* @k10d build_status_word_from_flags @ 0x1042eeec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 111_menu_status_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t build_status_word_from_flags(int param_1,uint32_t *param_2)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  cls_105a6eac cStack_10;
  
  get_or_init_heap_block();
  uVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x68))), (int)(1));
  *param_2 = uVar2;
  iVar3 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
  iVar4 = *(int *)(iVar3 + 4);
  param_2[1] = 0;
  iVar3 = svc_is_script_en_mode_enabled((ServiceCtrl *)(uintptr_t)(iVar4));
  uVar1 = 8;
  if (iVar3 == 0) {
    uVar1 = 0;
  }
  param_2[1] = param_2[1] | uVar1;
  iVar3 = svc_is_write_cf_vndr_enabled((ServiceCtrl *)(uintptr_t)(iVar4));
  uVar1 = 4;
  if (iVar3 == 0) {
    uVar1 = 0;
  }
  param_2[1] = param_2[1] | uVar1;
  iVar3 = svc_is_cfdoor_open_enabled((ServiceCtrl *)(uintptr_t)(iVar4));
  uVar1 = 2;
  if (iVar3 == 0) {
    uVar1 = 0;
  }
  param_2[1] = param_2[1] | uVar1;
  iVar3 = svc_is_debug_mode_enabled((ServiceCtrl *)(uintptr_t)(iVar4));
  param_2[1] = param_2[1] | (uint)(iVar3 != 0);
  uVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x68))), (int)(0x18));
  param_2[2] = uVar2;
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x60)),&cStack_10);
  iVar3 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 0x1b);
  param_2[3] = iVar3;
  iVar3 = cpucom_ctrl_get_flag((CpucomCtrlChannel *)(uintptr_t)((CpucomSvcChannel *)(uintptr_t)(*(uint32_t *)(param_1 + 100))));
  if (iVar3 != 0) {
    param_2[3] = param_2[3] | (uint)DAT_105a66b4/*ROM*/ << (3U - (char)_DAT_105a66b0/*ROM*/ & 0x1f);
  }
  iVar3 = cpucom_ctrl_get_busy_flag((CpucomCtrlChannel *)(uintptr_t)((CpucomSvcChannel *)(uintptr_t)(*(uint32_t *)(param_1 + 100))));
  if (iVar3 != 0) {
    param_2[3] = param_2[3] | (uint)DAT_105a66cc/*ROM*/ << (3U - (char)_DAT_105a66c8/*ROM*/ & 0x1f);
  }
  uVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x68))), (int)(0x19));
  param_2[4] = uVar2;
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  return 5;
}

/* @k10d serialize_object_fields_to_buffer @ 0x1042f040
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 111_menu_status_manager (unit names are model-proposed)
 * purpose:
 *   Serializes fields from an object into a buffer by calling a series of field-specific
 *   writers.
 * summary:
 *   The function first calls build_status_word_from_flags to determine the starting offset
 *   in the output buffer. It then writes two values derived from a global context (via
 *   get_or_create_singleton_104e7b68) into the buffer. Subsequently, it iteratively calls
 *   six different helper functions (imaging_ctx_build_mode_settings_snapshot,
 *   build_exposure_parameter_table_1042af90, read_two_values_from_object_1042b964,
 *   read_two_values_from_object_1042d8a4, populate_eight_entry_array,
 *   extract_three_values_from_object), passing pointers to specific fields of the input
 *   object (param_1) and the current write position in the buffer. Each helper returns the
 *   number of bytes written, which is added to the offset for the next call. The total
 *   length of the serialized data is returned.
 * @end */

int serialize_object_fields_to_buffer(int param_1,uint32_t *param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar1 = build_status_word_from_flags(param_1,param_2);
  iVar2 = (int)(uintptr_t)mode_ctrl_subsys_mgr_get_instance();
  uVar3 = call_helper_with_offset_0x38_104e8f3c(*(int *)(iVar2 + 8));
  param_2[iVar1] = uVar3;
  iVar2 = (int)(uintptr_t)mode_ctrl_subsys_mgr_get_instance();
  uVar3 = return_constant_0x1ff(*(uint32_t *)(iVar2 + 8));
  param_2[iVar1 + 1] = uVar3;
  iVar2 = imaging_ctx_build_mode_settings_snapshot(*(uint32_t *)(param_1 + 0x58),param_2 + iVar1 + 2);
  iVar2 = iVar1 + 2 + iVar2;
  iVar1 = build_exposure_parameter_table_1042af90(*(uint32_t *)(param_1 + 0x4c),param_2 + iVar2);
  iVar2 = iVar2 + iVar1;
  iVar1 = read_two_values_from_object_1042b964(*(uint32_t *)(param_1 + 0x50),param_2 + iVar2);
  iVar2 = iVar2 + iVar1;
  iVar1 = read_two_values_from_object_1042d8a4(*(uint32_t *)(param_1 + 0x5c),param_2 + iVar2);
  iVar2 = iVar2 + iVar1;
  iVar1 = populate_eight_entry_array(*(uint32_t *)(param_1 + 0x54),param_2 + iVar2);
  iVar2 = iVar2 + iVar1;
  iVar1 = extract_three_values_from_object(*(uint32_t *)(param_1 + 0x54),param_2 + iVar2);
  return iVar2 + iVar1;
}

/* @k10d init_64_byte_struct @ 0x1042f108
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 111_menu_status_manager (unit names are model-proposed)
 * purpose:
 *   Zero-initializes a 64-byte heap-allocated structure, allocating it first if the pointer
 *   is NULL.
 * summary:
 *   If param_1 is NULL, it calls heap_alloc to obtain 0x40 bytes. It then loops four times,
 *   writing 16 bytes of zeros at a time to the buffer, clearing the entire 64-byte region.
 *   The function returns the pointer in r4 (implicit), which the caller cls_1059eec4_new
 *   uses as the newly allocated object.
 * @end */

void init_64_byte_struct(void *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != 0) || (param_1 = (void *)heap_alloc((void *)0x40), param_1 != 0)) {
    iVar2 = 3;
    iVar1 = 0;
    do {
      *(uint32_t *)(iVar1 + (int)param_1) = 0;
      *(uint32_t *)(iVar1 + 4 + (int)param_1) = 0;
      *(uint32_t *)(iVar1 + 8 + (int)param_1) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0xc) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x10;
    } while (-1 < iVar2);
  }
  return;
}

/* @k10d free_heap_if_flagged_1042f144 @ 0x1042f144
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 111_menu_status_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flagged_1042f144(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d copy_twelve_words @ 0x1042f1b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * @end */

void copy_twelve_words(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 3;
  iVar1 = 0;
  do {
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)(iVar1 + param_2);
    *(uint32_t *)(iVar1 + 4 + param_1) = *(uint32_t *)(iVar1 + 4 + param_2);
    iVar2 = iVar1 + 0xc;
    *(uint32_t *)(iVar1 + 8 + param_1) = *(uint32_t *)(iVar1 + 8 + param_2);
    iVar1 = iVar1 + 0x10;
    *(uint32_t *)(iVar2 + param_1) = *(uint32_t *)(iVar2 + param_2);
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  return;
}

/* @k10d copy_48_bytes @ 0x1042f1e0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Copies 48 bytes (12 words) from a source buffer to a destination buffer.
 * summary:
 *   The function performs a simple memory copy of 48 bytes from param_1 to param_2. It
 *   iterates 3 times, copying 16 bytes (4 words) per iteration. No callees are involved,
 *   and no specific camera subsystem behavior is evident from the code alone.
 * @end */

void copy_48_bytes(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 3;
  iVar1 = 0;
  do {
    *(uint32_t *)(iVar1 + param_2) = *(uint32_t *)(iVar1 + param_1);
    *(uint32_t *)(iVar1 + 4 + param_2) = *(uint32_t *)(iVar1 + 4 + param_1);
    iVar2 = iVar1 + 0xc;
    *(uint32_t *)(iVar1 + 8 + param_2) = *(uint32_t *)(iVar1 + 8 + param_1);
    iVar1 = iVar1 + 0x10;
    *(uint32_t *)(iVar2 + param_2) = *(uint32_t *)(iVar2 + param_1);
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  return;
}

/* @k10d invert_twelve_words_in_place @ 0x1042f210
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * @end */

void invert_twelve_words_in_place(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 3;
  iVar1 = 0;
  do {
    *(uint *)(iVar1 + param_1) = *(uint *)(iVar1 + param_1) ^ 0xffffffff;
    *(uint *)(iVar1 + 4 + param_1) = *(uint *)(iVar1 + 4 + param_1) ^ 0xffffffff;
    iVar2 = iVar1 + 0xc;
    *(uint *)(iVar1 + 8 + param_1) = *(uint *)(iVar1 + 8 + param_1) ^ 0xffffffff;
    iVar1 = iVar1 + 0x10;
    *(uint *)(iVar2 + param_1) = *(uint *)(iVar2 + param_1) ^ 0xffffffff;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  return;
}

/* @k10d mask_fourteen_words_with_mask @ 0x1042f248
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * @end */

void mask_fourteen_words_with_mask(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 3;
  iVar1 = 0;
  do {
    *(uint *)(iVar1 + param_1) = *(uint *)(iVar1 + param_1) & param_2;
    *(uint *)(iVar1 + 4 + param_1) = *(uint *)(iVar1 + 4 + param_1) & param_2;
    iVar2 = iVar1 + 0xc;
    *(uint *)(iVar1 + 8 + param_1) = *(uint *)(iVar1 + 8 + param_1) & param_2;
    iVar1 = iVar1 + 0x10;
    *(uint *)(iVar2 + param_1) = *(uint *)(iVar2 + param_1) & param_2;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  return;
}

/* @k10d set_bits_in_four_structs @ 0x1042f27c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * @end */

void set_bits_in_four_structs(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 3;
  iVar1 = 0;
  do {
    *(uint *)(iVar1 + param_1) = *(uint *)(iVar1 + param_1) | param_2;
    *(uint *)(iVar1 + 4 + param_1) = *(uint *)(iVar1 + 4 + param_1) | param_2;
    iVar2 = iVar1 + 0xc;
    *(uint *)(iVar1 + 8 + param_1) = *(uint *)(iVar1 + 8 + param_1) | param_2;
    iVar1 = iVar1 + 0x10;
    *(uint *)(iVar2 + param_1) = *(uint *)(iVar2 + param_1) | param_2;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  return;
}

/* @k10d add_scalar_to_four_ints @ 0x1042f2b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * @end */

void add_scalar_to_four_ints(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 3;
  iVar1 = 0;
  do {
    *(int *)(iVar1 + param_1) = *(int *)(iVar1 + param_1) + param_2;
    *(int *)(iVar1 + 4 + param_1) = *(int *)(iVar1 + 4 + param_1) + param_2;
    iVar2 = iVar1 + 0xc;
    *(int *)(iVar1 + 8 + param_1) = *(int *)(iVar1 + 8 + param_1) + param_2;
    iVar1 = iVar1 + 0x10;
    *(int *)(iVar2 + param_1) = *(int *)(iVar2 + param_1) + param_2;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  return;
}

/* @k10d subtract_scalar_from_four_ints @ 0x1042f2e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * @end */

void subtract_scalar_from_four_ints(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 3;
  iVar1 = 0;
  do {
    *(int *)(iVar1 + param_1) = *(int *)(iVar1 + param_1) - param_2;
    *(int *)(iVar1 + 4 + param_1) = *(int *)(iVar1 + 4 + param_1) - param_2;
    iVar2 = iVar1 + 0xc;
    *(int *)(iVar1 + 8 + param_1) = *(int *)(iVar1 + 8 + param_1) - param_2;
    iVar1 = iVar1 + 0x10;
    *(int *)(iVar2 + param_1) = *(int *)(iVar2 + param_1) - param_2;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  return;
}

/* @k10d free_object_if_flag_set_1042f318 @ 0x1042f318
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1042f318(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(void **)(param_1 + 0x10) = &DAT_1059eef4/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_object_if_flag_set_1042f33a @ 0x1042f33a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1042f33a(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x1059ef6c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_1059ef7c_new @ 0x1042f35c
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x1059ef7c; returns param_1)
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059ef7c (vtable 0x1059ef7c, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x1059ef7c; returns param_1
 * @end */

__attribute__((noinline, noipa)) cls_1059ef7c * cls_1059ef7c_new(cls_1059ef7c *param_1,uint32_t param_2,uint32_t param_3)

{
  cls_1059ef7c *pcVar1;
  
  if ((param_1 != (cls_1059ef7c *)0x0) ||
     (param_1 = (cls_1059ef7c *)heap_alloc((void *)0x18), param_1 != (cls_1059ef7c *)0x0)) {
    pcVar1 = param_1;
    if ((param_1 != (cls_1059ef7c *)0x0) ||
       (pcVar1 = (cls_1059ef7c *)heap_alloc((void *)0x14), pcVar1 != (cls_1059ef7c *)0x0)) {
      pcVar1->field_0x10 = 0x1059ef6c/*ROM*/;
      pcVar1->field_0x0 = 0;
      pcVar1->field_0x4 = 0;
      pcVar1->field_0x8 = 0;
      pcVar1->field_0xc = 0;
    }
    param_1->field_0x10 = 0x1059ef7c/*ROM*/;
    param_1->field_0x14 = param_3;
    param_1->field_0x0 = param_2;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
  }
  return param_1;
}

/* @k10d cls_1059ef7c_delete @ 0x1042f3d2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_1059ef7c: resets the vtable pointer and frees the
 *   object if the heap flag is set.
 * summary:
 *   This is virtual slot 1 of class cls_1059ef7c. It writes the vtable address 0x1059ef6c
 *   into the object header (param_1 + 0x10) to mark the object as deleted, then calls
 *   heap_free on the object if param_2 & 1 is set. The pattern matches the Cfront deleting-
 *   destructor idiom where the vtable is overwritten before deallocation.
 * @end */

__attribute__((noinline, noipa)) void cls_1059ef7c_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x1059ef6c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_1059ef8c_new @ 0x1042f3f4
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x1059ef8c; returns param_1)
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059ef8c (vtable 0x1059ef8c, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x1059ef8c; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x1042f412) overlaps instruction at (ram,0x1042f410)
    */

int cls_1059ef8c_new(cls_1059ef8c *param_1,uint32_t param_2,uint32_t param_3)

{
  if ((param_1 != (cls_1059ef8c *)0x0) ||
     (param_1 = (cls_1059ef8c *)heap_alloc((void *)0x18), param_1 != (cls_1059ef8c *)0x0)) {
    cls_1059ef7c_new((cls_1059ef7c *)param_1,param_2,param_3);
    ((cls_1059ef7c *)param_1)->field_0x10 = 0x1059ef8c/*ROM*/;
  }
  return (int)param_1;
}

/* @k10d cls_1059ef8c_delete @ 0x1042f42c
 * name: verified (structural evidence: stores vtable 0x1059ef8c to *this; heap_free(this) under (param_2 & 1))
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059ef8c (vtable 0x1059ef8c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059ef8c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059ef8c_delete(cls_1059ef8c *param_1,uint param_2)

{
  if (param_1 != (cls_1059ef8c *)0x0) {
    param_1->field_0x10 = 0x1059ef8c/*ROM*/;
    cls_1059ef7c_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d deallocate_object_if_flagged_1042f45e @ 0x1042f45e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Restores the vtable pointer and frees the heap block when the low bit of param_2 is
 *   set.
 * summary:
 *   This is virtual slot 1 of cls_1059ef9c, acting as a C++ deleting destructor. It writes
 *   the vtable address 0x1059ef9c back into the object header at offset 0x10, then calls
 *   heap_free on the object pointer if the low bit of param_2 is set. The heap_free callee
 *   is verified to be the operator delete used by C++ deleting destructors.
 * @end */

void deallocate_object_if_flagged_1042f45e(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x1059ef9c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_1059efac_new @ 0x1042f480
 * name: verified (structural evidence: heap_alloc(0xd0) when NULL; stores vtable 0x1059efac; returns param_1)
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059efac (vtable 0x1059efac, 0xd0 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xd0) when NULL; stores vtable 0x1059efac; returns param_1
 * @end */

uint32_t * cls_1059efac_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xd0), param_1 != (uint32_t *)0x0)) {
    cls_1059e100_new(param_1);
    rtos_msg_task_new((RtosMsgTask *)(param_1 + 1));
    *param_1 = 0x1059efac/*ROM*/;
    param_1[5] = 0x1059efdc/*ROM*/;
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)(param_1 + 8)));
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)(param_1 + 10)));
    param_1[0x15] = 0x1059ef9c/*ROM*/;
    param_1[0x11] = 5;
    param_1[0x12] = 0;
    param_1[0x13] = 0;
    *(uint8_t *)(param_1 + 0x14) = 0;
    param_1[0x1a] = 0x1059ef9c/*ROM*/;
    param_1[0x16] = 5;
    param_1[0x17] = 0;
    param_1[0x18] = 0;
    *(uint8_t *)(param_1 + 0x19) = 0;
    param_1[0x1f] = 0x1059ef9c/*ROM*/;
    param_1[0x1b] = 5;
    param_1[0x1c] = 0;
    param_1[0x1d] = 0;
    *(uint8_t *)(param_1 + 0x1e) = 0;
    param_1[0x28] = 0x1059ef9c/*ROM*/;
    param_1[0x24] = 4;
    param_1[0x25] = 0;
    param_1[0x26] = 0;
    *(uint8_t *)(param_1 + 0x27) = 0;
    param_1[0x2d] = 0x1059ef9c/*ROM*/;
    param_1[0x29] = 4;
    param_1[0x2a] = 0;
    param_1[0x2b] = 0;
    *(uint8_t *)(param_1 + 0x2c) = 0;
    param_1[0x32] = 0x1059ef9c/*ROM*/;
    param_1[0x2e] = 4;
    param_1[0x2f] = 0;
    param_1[0x30] = 0;
    *(uint8_t *)(param_1 + 0x31) = 0;
    param_1[0x33] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x20] = 0;
    param_1[0x21] = 0;
    param_1[0x22] = 0;
    param_1[0x23] = 0;
  }
  return param_1;
}

/* @k10d cls_1059efac_delete @ 0x1042f5a0
 * name: verified (structural evidence: stores vtable 0x1059efac to *this; heap_free(this) under (param_2 & 1))
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059efac (vtable 0x1059efac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059efac to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059efac_delete(cls_1059efac *param_1,uint param_2)

{
  if (param_1 != (cls_1059efac *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1059efac/*ROM*/);
    param_1->field_0x14 = 0x1059efdc/*ROM*/;
    param_1->field_0xc8 = 0x1059ef9c/*ROM*/;
    param_1->field_0xb4 = (uintptr_t)((void *)0x1059ef9c/*ROM*/);
    param_1->field_0xa0 = 0x1059ef9c/*ROM*/;
    param_1->field_0x7c = (uintptr_t)((void *)0x1059ef9c/*ROM*/);
    param_1->field_0x68 = 0x1059ef9c/*ROM*/;
    param_1->field_0x54 = 0x1059ef9c/*ROM*/;
    rtos_semaphore_delete((RtosSemaphore *)(void *)&param_1->field_0x28, 2);
    rtos_semaphore_delete((RtosSemaphore *)(void *)&param_1->field_0x20, 2);
    rtos_msg_task_delete((RtosMsgTask *)&param_1->field_0x4,0);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_fields_with_helpers_1042f636 @ 0x1042f636
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Initializes fields of an object by calling two helper functions on offsets 4, 0x20, and
 *   0x28.
 * summary:
 *   The function takes an object pointer (param_1) and calls rtos_task_alloc_and_create on
 *   the field at offset 4 with arguments 10, 0x1000, and 4. It then calls
 *   forward_three_args_to_helper_10459edc twice, first on the field at offset 0x20 with
 *   arguments 4 and 4, and second on the field at offset 0x28 with arguments 1 and 1. It
 *   returns 1. The specific roles of the callees and the object fields are not determinable
 *   from the provided information.
 * @end */

uint32_t init_object_fields_with_helpers_1042f636(cls_1059efac *param_1)

{
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),10,0x1000,4);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)&param_1->field_0x20, 4, 4);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)&param_1->field_0x28, 1, 1);
  return 1;
}

/* @k10d return_true_stub_1042f676 @ 0x1042f676
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 112_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_1059efac that simply returns 1.
 *   It has no arguments, no side effects, and no callees. The specific camera subsystem
 *   role cannot be determined from the code alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t return_true_stub_1042f676(void)

{
  return 1;
}

/* @k10d empty_stub_1042f67a @ 0x1042f67a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 112_settings_menu_init (address-natural: after return_true_stub_1042f676 0x1042f676)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042f67a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

