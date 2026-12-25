/*
 * ShootingTelemetryOps (33 shooting telemetry/state helpers from 267_/281_)
 * Consolidated from 267_test_mode_state, 281_test_mode_telemetry (33 functions).
 * VA range: 0x10506452..0x10525d56.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "shooting_telemetry_ops.h"
#include "calendar_date.h"
#include "cpucom_temp_pkt.h"
#include "cpucom_strobe_info.h"
#include "cpucom_sr_status.h"
#include "cpucom_pkt_n.h"
#include "cpucom_button_status.h"
#include "cpucom_strobe_pre_bch.h"
#include "cpucom_strobe_pre_ach.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_release_count.h"
#include "cpucom_lens_info.h"
#include "cpucom_body_status.h"
#include "cpucom_ae_ram_dump.h"
#include "cpucom_ram_dump_pkt.h"
#include "cpucom_eeprom_dump_pkt.h"
#include "cpucom_af_info.h"
#include "cpucom_ae_info.h"
#include "cpucom_batt_info.h"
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
#include "object_base.h"
#include "rtos_event_flag.h"
#include "irq_dispatcher.h"
#include "scsi_cmd_base.h"
#include "shooting_param_mgr.h"
#include "scsi_cdb_base.h"
#include "event_handler_state_282.h"
#include "mode_state_ctrl_107.h"
#include "img_proc_subsys_mgr.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "cpucom_cam_ctrl.h"
#include "settings_buf_mgr_259.h"
#include "ae_metering_pipe_ops.h"
#include "shooting_ctrl_ops_b.h"

/* @k10d construct_large_camera_object @ 0x10506452
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 267_test_mode_state (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

cls_105a6d8c * construct_large_camera_object(cls_105a6d8c *cam_obj)

{
  int stride;
  int iter;
  void *lens_buf;
  uint8_t *sp_scratch;
  uint8_t *sp_flags;
  uint8_t sp_flags_arr[16];

  sp_scratch = sp_flags_arr;
  sp_flags = sp_flags_arr;
  if ((cam_obj != (cls_105a6d8c *)0x0) ||
     (cam_obj = (cls_105a6d8c *)heap_alloc((void *)0x530), sp_flags = sp_scratch,
      cam_obj != (cls_105a6d8c *)0x0))
  {
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(cam_obj));
    cpucom_ae_info_new((CpucomAeInfo *)((cls_105a6abc *)(cam_obj + 7)));
    cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)((cls_105a6cfc *)(cam_obj + 0xc)));
    cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)((cls_105a6ef4 *)(cam_obj + 0x1f)));
    cpucom_temp_pkt_new((CpucomTempPkt *)(uintptr_t)((cls_105a6f3c *)(cam_obj + 0x27)));
    cpucom_pkt_n_new((CpucomPktN *)(uintptr_t)((cls_105a6f84 *)(cam_obj + 0x29)));
    cpucom_ae_ram_dump_new((CpucomAeRamDump *)(uintptr_t)((cls_105a6d44 *)(cam_obj + 0x2c)));
    cpucom_strobe_pre_ach_new((CpucomStrobePreAch *)(uintptr_t)((cls_105a6dd4 *)(cam_obj + 0x31)));
    cpucom_strobe_pre_bch_new((CpucomStrobePreBch *)(uintptr_t)((cls_105a6e1c *)(cam_obj + 0x36)));
    cpucom_af_info_new((CpucomAfInfo *)((cls_105a6b04 *)(cam_obj + 0x3b)));
    cpucom_button_status_new((CpucomButtonStatus *)(uintptr_t)((cls_105a705c *)(cam_obj + 0x3f)));
    cpucom_release_count_new((CpucomReleaseCount *)(uintptr_t)((cls_105a6e64 *)(cam_obj + 0x43)));
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)((cls_105a6eac *)(cam_obj + 0x45)));
    cpucom_eeprom_dump_pkt_new((CpucomEepromDumpPkt *)((cls_105a6c24 *)(cam_obj + 0x47)));
    cpucom_ram_dump_pkt_new((CpucomRamDumpPkt *)((cls_105a6c6c *)(cam_obj + 0x50)));
    initialize_lens_update_object(cam_obj + 0x59, 0x344);

    sp_flags[3] = 0;
    sp_flags[7] = 0;
    sp_flags[0xb] = 0;
    sp_flags[0xf] = 0;

    calendar_date_new((uint16_t *)(cam_obj + 0x12a),
                                         (uint)_DAT_105a5c18/*ROM*/, 1, 1,
                                         sp_flags[3], sp_flags[7],
                                         sp_flags[0xb], sp_flags[0xf]);

    cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)((cls_105a5d5c *)(cam_obj + 300)));
    cpucom_sr_status_new((CpucomSrStatus *)(uintptr_t)((cls_105a70a4 *)(cam_obj + 0x12f)));

    cam_obj[0x131].field_0x0 = 0;
    cam_obj[0x132].field_0x0 = 0;
    cam_obj[0x133].field_0x0 = 0;
    cam_obj[0x134].field_0x0 = 0;
    cam_obj[0x135].field_0x0 = 0;
    *(uint16_t *)&cam_obj[0x136].field_0x0 = 0;
    *(uint16_t *)((int)&cam_obj[0x136].field_0x0 + 2) = 0;
    *(uint16_t *)&cam_obj[0x137].field_0x0 = 0;
    *(uint16_t *)((int)&cam_obj[0x137].field_0x0 + 2) = 0;
    *(uint16_t *)&cam_obj[0x138].field_0x0 = 0;
    *(uint16_t *)((int)&cam_obj[0x138].field_0x0 + 2) = 0;
    *(uint16_t *)&cam_obj[0x139].field_0x0 = 0x1800;
    *(uint8_t *)((int)&cam_obj[0x139].field_0x0 + 2) = 0;
    cam_obj[0x13a].field_0x0 = 0;
    cam_obj[0x13b].field_0x0 = 0;
    cam_obj[0x13c].field_0x0 = 0;
    cam_obj[0x13d].field_0x0 = 0;
    cam_obj[0x13e].field_0x0 = 0;
    cam_obj[0x13f].field_0x0 = 0;
    cam_obj[0x140].field_0x0 = 0;
    cam_obj[0x141].field_0x0 = 0;
    cam_obj[0x142].field_0x0 = 0;
    *(uint8_t *)&cam_obj[0x143].field_0x0 = 0;

    lens_buf = (void *)heap_alloc((void *)0x40);
    if (lens_buf == (void *)0x0) {
      lens_buf = (void *)0x0;
    }
    else {
      initialize_lens_update_object(lens_buf, 0x40);
    }
    cam_obj[0x134].field_0x0 = (uintptr_t)lens_buf;

    iter = 1;
    stride = 0;
    do {
      *(uint32_t *)((int)&cam_obj[0x144].field_0x0 + stride) = 0;
      *(uint32_t *)((int)&cam_obj[0x145].field_0x0 + stride) = 0;
      *(uint32_t *)((int)&cam_obj[0x146].field_0x0 + stride) = 0;
      *(uint32_t *)((int)&cam_obj[0x147].field_0x0 + stride) = 0;
      iter = iter + -1;
      stride = stride + 0x10;
    } while (-1 < iter);
  }
  return cam_obj;
}

/* @k10d delete_object_and_members @ 0x1050664c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 267_test_mode_state (unit names are model-proposed)
 * purpose:
 *   Destroys a C++ object by freeing a heap member and calling member destructors, then
 *   freeing the object itself if requested.
 * summary:
 *   Takes a pointer to an object and a flag. If the pointer is non-null, it frees the heap
 *   block at offset 0x134, then calls a series of member destructors (cls_*_delete) at
 *   various offsets within the object. Finally, if the low bit of param_2 is set, it frees
 *   the object's own memory via heap_free. This is a standard C++ destructor or delete
 *   helper for a large composite object.
 * @end */

/* WARNING: Instruction at (ram,0x1050665e) overlaps instruction at (ram,0x1050665c)
    */

void delete_object_and_members(uint32_t *param_1,uint param_2)

{
  if (param_1 != (uint32_t *)0x0) {
    heap_free((void *)param_1[0x134]);
    cpucom_sr_status_delete((CpucomSrStatus *)(uintptr_t)((cls_105a70a4 *)(param_1 + 0x12f)), 2);
    cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)((cls_105a5d5c *)(param_1 + 300)),2);
    calendar_date_delete(param_1 + 0x12a,2);
    cpucom_ram_dump_pkt_delete((CpucomRamDumpPkt *)((cls_105a6c6c *)(param_1 + 0x50)),2);
    cpucom_eeprom_dump_pkt_delete((CpucomEepromDumpPkt *)((cls_105a6c24 *)(param_1 + 0x47)),2);
    cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)((cls_105a6eac *)(param_1 + 0x45)), 2);
    cpucom_release_count_delete((CpucomReleaseCount *)(uintptr_t)((cls_105a6e64 *)(param_1 + 0x43)), 2);
    cpucom_button_status_delete((CpucomButtonStatus *)(uintptr_t)((cls_105a705c *)(param_1 + 0x3f)), 2);
    cpucom_af_info_delete((CpucomAfInfo *)((cls_105a6b04 *)(param_1 + 0x3b)),2);
    cpucom_strobe_pre_bch_delete((CpucomStrobePreBch *)(uintptr_t)((cls_105a6e1c *)(param_1 + 0x36)), 2);
    cpucom_strobe_pre_ach_delete((CpucomStrobePreAch *)(uintptr_t)((cls_105a6dd4 *)(param_1 + 0x31)), 2);
    cpucom_ae_ram_dump_delete((CpucomAeRamDump *)(uintptr_t)((cls_105a6d44 *)(param_1 + 0x2c)), 2);
    cpucom_pkt_n_delete((CpucomPktN *)(uintptr_t)((cls_105a6f84 *)(param_1 + 0x29)), 2);
    cpucom_temp_pkt_delete((CpucomTempPkt *)(uintptr_t)((cls_105a6f3c *)(param_1 + 0x27)), 2);
    cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)((cls_105a6ef4 *)(param_1 + 0x1f)), 2);
    cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)((cls_105a6cfc *)(param_1 + 0xc)), 2);
    cpucom_ae_info_delete((CpucomAeInfo *)((cls_105a6abc *)(param_1 + 7)),2);
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)((cls_105a6d8c *)param_1), 2);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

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
  CpucomChannelMgr *mgr = (CpucomChannelMgr *)(uintptr_t)cpucom_channel_mgr_get_instance();
  iVar4 = (int)mgr->status_ch;
  mgr = (CpucomChannelMgr *)(uintptr_t)cpucom_channel_mgr_get_instance();
  iVar5 = (int)mgr->batt_ch;
  ShootingTelemetryState *state = (ShootingTelemetryState *)(uintptr_t)param_1;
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
  rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)), (char *)state->field_0x4a8);
  cpucom_batt_get_info((CpucomBattChannel *)(uintptr_t)(iVar5),(char *)state->field_0x4b0);
  state->field_0x500 = 0;
  state->field_0x504 = 0;
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(void **)(iVar1 + 4),0);
  iVar4 = state->field_0x4d0;
  iVar1 = return_sram_address_0x8001e720();
  iVar5 = 0x40;
  do {
    iVar5 = iVar5 + -4;
    *(uint32_t *)(iVar5 + iVar4) = *(uint32_t *)(iVar5 + iVar1);
  } while (iVar5 != 0);
  camera_model_info_new((int)&uStack_9);
  uVar2 = camera_model_info_get_hw_rev((uint32_t)(&uStack_9));
  state->field_0x4d4 = uVar2;
  uVar3 = camera_model_info_get_fw_major();
  state->field_0x4d8 = uVar3;
  uVar3 = camera_model_info_get_fw_minor((uint32_t)(&uStack_9));
  state->field_0x4da = uVar3;
  camera_model_info_delete(&uStack_9,2);
  return;
}

/* @k10d bind_struct_fields_to_object @ 0x105068ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 267_test_mode_state (unit names are model-proposed)
 * @end */

void bind_struct_fields_to_object(int param_1)

{
  int iVar1;
  
  CpucomChannelMgr *mgr = (CpucomChannelMgr *)(uintptr_t)cpucom_channel_mgr_get_instance();
  iVar1 = (int)mgr->status_ch;
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(iVar1),(char *)(param_1 + 0xec));
  cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(iVar1),(char *)(param_1 + 0x7c));
  cpucom_status_get_pkt_k((CpucomStatusChannel *)(uintptr_t)(iVar1),(char *)(param_1 + 0xc4));
  cpucom_status_get_pkt_l((CpucomStatusChannel *)(uintptr_t)(iVar1),(char *)(param_1 + 0xd8));
  cpucom_status_get_pkt_r((CpucomStatusChannel *)(uintptr_t)(iVar1),(char *)(param_1 + 0x10c));
  cpucom_status_get_pkt_q((CpucomStatusChannel *)(uintptr_t)(iVar1),(char *)(param_1 + 0x140));
  cpucom_status_get_pkt_y((CpucomStatusChannel *)(uintptr_t)(iVar1),(void *)(uintptr_t)(param_1 + 0x4bc));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(iVar1),(char *)(param_1 + 0x30));
  cpucom_status_get_pkt_s((CpucomStatusChannel *)(uintptr_t)(iVar1),(char *)(param_1 + 0x9c));
  cpucom_status_get_pkt_o((CpucomStatusChannel *)(uintptr_t)(iVar1),(char *)(param_1 + 0x11c));
  return;
}

/* @k10d zero_eight_words_at_offsets @ 0x10506998
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 267_test_mode_state (unit names are model-proposed)
 * purpose:
 *   Writes zero to eight 32-bit words at fixed offsets within a memory block.
 * summary:
 *   The function takes a base pointer and explicitly stores the value 0 into eight distinct
 *   32-bit locations: 0x500, 0x504, 0x4ec, 0x4e8, 0x4fc, 0x4f8, 0x4f4, and 0x4f0 relative
 *   to the base. There are no callees or conditional logic, indicating a simple
 *   initialization or clearing operation for a specific struct or buffer region. The caller
 *   is test_mode_state_init.
 * @end */

void zero_eight_words_at_offsets(void *param_1)

{
  *(uint32_t *)((int)param_1 + 0x500) = 0;
  *(uint32_t *)((int)param_1 + 0x504) = 0;
  *(uint32_t *)((int)param_1 + 0x4ec) = 0;
  *(uint32_t *)((int)param_1 + 0x4e8) = 0;
  *(uint32_t *)((int)param_1 + 0x4fc) = 0;
  *(uint32_t *)((int)param_1 + 0x4f8) = 0;
  *(uint32_t *)((int)param_1 + 0x4f4) = 0;
  *(uint32_t *)((int)param_1 + 0x4f0) = 0;
  return;
}

/* @k10d cls_105d5104_new @ 0x105069c2
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105d5104; returns param_1)
 * unit: 267_test_mode_state (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d5104 (vtable 0x105d5104, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105d5104; returns param_1
 * @end */

uint32_t * cls_105d5104_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x24), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)((param_1 + 1))));
    irq_source_slot_new((IrqSourceSlot *)((param_1 + 2)));
    *param_1 = 0x105d5104/*ROM*/;
    param_1[1] = 0x105d5144/*ROM*/;
    param_1[2] = 0x105d5164/*ROM*/;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 7))));
  }
  return param_1;
}

/* @k10d cls_105d5104_delete @ 0x10506a3c
 * name: verified (structural evidence: stores vtable 0x105d5104 to *this; heap_free(this) under (param_2 & 1))
 * unit: 267_test_mode_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5104 (vtable 0x105d5104): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5104 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105d5104": ignoring multiple overlapping fields */

void cls_105d5104_delete(cls_105d5104 *param_1,uint param_2)

{
  if (param_1 != (cls_105d5104 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d5104/*ROM*/);
    param_1->field_0x4 = 0x105d5144/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105d5164/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x1c), 2);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x8,0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d update_object_pointer_and_notify @ 0x10506ab0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 267_test_mode_state (unit names are model-proposed)
 * purpose:
 *   Stores a pointer to a sub-object at a fixed offset in a target structure and calls two
 *   notification helpers.
 * summary:
 *   The function takes a pointer to an object (param_1), calculates a new pointer value
 *   (param_1 + 4), and writes it to an address derived from a pointer at offset 0x18 in the
 *   object. It then calls cpucom_status_alloc_listener_slot twice with different second
 *   arguments (0 and 0x11) using a pointer from offset 0x14 and the new pointer value.
 *   Finally, it calls wait_flg_obj with a pointer to offset 0x1c and 0. The function
 *   returns 1.
 * @end */

/* WARNING: Struct "cls_105d5104": ignoring multiple overlapping fields */

uint32_t update_object_pointer_and_notify(cls_105d5104 *param_1)

{
  uint32_t *puVar1;
  
  puVar1 = &param_1->field_0x4;
  *(uint32_t **)(param_1->field_0x18 + 0x2c) = puVar1;
  cpucom_status_alloc_listener_slot((CpucomStatusChannel *)(uintptr_t)((void *)(((uint32_t *)&(param_1->field_0x8))[3])),(int)(0),(uint32_t)(puVar1));
  cpucom_status_alloc_listener_slot((CpucomStatusChannel *)(uintptr_t)((void *)(((uint32_t *)&(param_1->field_0x8))[3])),(int)(0x11),(uint32_t)(puVar1));
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x1c), 0);
  return 1;
}

/* @k10d return_constant_one_10506af8 @ 0x10506af8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 267_test_mode_state (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t shooting_telem_vtable_ret1_a(void)

{
  return 1;
}

/* @k10d empty_stub_10506afc @ 0x10506afc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 267_test_mode_state (address-natural: after shooting_telem_vtable_ret1_a 0x10506af8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t shooting_telem_vtable_identity_a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_0_stub_10506afe @ 0x10506afe
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 267_test_mode_state (address-natural: after shooting_telem_vtable_ret1_a 0x10506af8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t shooting_telem_vtable_ret0_a(void)

{
  return 0;
}

/* @k10d return_1_stub_10506b02 @ 0x10506b02
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 267_test_mode_state (address-natural: after shooting_telem_vtable_ret1_a 0x10506af8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t shooting_telem_vtable_ret1_b(void)

{
  return 1;
}

/* @k10d find_index_in_byte_table @ 0x105226a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * @end */

uint find_index_in_byte_table(uint32_t param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (DAT_105d8b70[uVar1] == param_2) {
      return uVar1;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 5);
  return uVar1;
}

/* @k10d call_single_helper_and_return_zero_105226ba @ 0x105226ba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with the given pointer argument and returns zero.
 * summary:
 *   The function takes one pointer parameter, passes it to
 *   invoke_virtual_slot_two_104ae2e4, and returns 0. No other operations, globals, or side
 *   effects are visible in the pseudocode. The role of the callee is unknown, so the
 *   wrapper's specific subsystem cannot be determined.
 * @end */

uint32_t shooting_telem_vtable_call_helper_ret0_a(void *param_1)

{
  scsi_cmd_base_set_sense_invalid_cdb((ScsiCmdBase *)(uintptr_t)(param_1));
  return 0;
}

/* @k10d dispatch_param_based_on_two_flags @ 0x105226ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * @end */

uint32_t dispatch_param_based_on_two_flags(int *param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = (int *)param_1[8];
  iVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),2,1);
  uVar2 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),3,1);
  iVar1 = check_flag_and_dispatch_10522356(piVar4,iVar1,uVar2);
  uVar2 = 0;
  if (iVar1 == 0) {
    scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(param_1));
    uVar2 = 0;
  }
  else if (iVar1 == 1) {
    iVar1 = *(int *)(param_1[8] + 0x28);
    if (iVar1 != 0) {
      uVar2 = scsi_cdb_base_send_data((ScsiCdbBase *)(uintptr_t)(param_1),*(void **)(param_1[8] + 0x24),iVar1);
    }
  }
  else if (iVar1 == 2) {
    iVar1 = *(int *)(param_1[8] + 0x24);
    iVar3 = *(int *)(param_1[8] + 0x28);
    if ((iVar1 != 0) && (iVar3 != 0)) {
      uVar2 = scsi_cdb_base_recv_data((ScsiCdbBase *)(uintptr_t)(param_1),iVar1,iVar3,0);
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d call_helper_with_object_and_value @ 0x10522768
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from an object field, gets a value from a helper, and passes both to
 *   another function.
 * summary:
 *   The function dereferences a pointer stored at offset 0x18 within the structure pointed
 *   to by param_1[8]. It calls return_constant_eight_10522352 to obtain an integer value.
 *   Finally, it calls invoke_virtual_slot_two_104af0c8 with the original object pointer,
 *   the dereferenced pointer, and the integer value as arguments. The specific roles of the
 *   callees and the data structures are unknown.
 * @end */

void call_helper_with_object_and_value(int *param_1)

{
  int iVar1;
  void *pvVar2;
  
  pvVar2 = *(void **)(param_1[8] + 0x18);
  iVar1 = return_constant_eight_10522352();
  scsi_cdb_base_send_data((ScsiCdbBase *)(uintptr_t)(param_1),pvVar2,iVar1);
  return;
}

/* @k10d update_entry_and_dispatch @ 0x10522794
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * @end */

uint32_t update_entry_and_dispatch(int *param_1,int param_2,uint param_3)

{
  uint32_t uVar1;
  ShootingTelemetryState *state = (ShootingTelemetryState *)(uintptr_t)param_1;
  
  uVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),5,1);
  state->f_0x24.b[0] = (char)uVar1;
  uVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),4,1);
  state->f_0x24.b[1] = (char)uVar1;
  uVar1 = 0;
  if (state->field_0x2c <= param_3) {
    state->field_0x28 = param_2;
    uVar1 = scsi_cdb_base_recv_data((ScsiCdbBase *)(uintptr_t)(param_1),param_2,(uint)state->f_0x24.h,0);
  }
  return uVar1;
}

/* @k10d extract_and_dispatch_two_byte_pairs @ 0x105227f2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Extracts two 16-bit values from a struct via helper calls and passes them to a dispatch
 *   function.
 * summary:
 *   The function calls dispatch_virtual_slot_two_104af096 four times with indices 2,3,4,5
 *   to extract bytes, combining them into two 16-bit values (uStack_c and uStack_a). It
 *   then calls copy_if_flag_clear with param_1[8], param_2, and these two values. If
 *   copy_if_flag_clear returns non-zero, it calls invoke_virtual_slot_two_104af0c8 with the
 *   second extracted value; otherwise it returns 0. The specific camera subsystem is not
 *   identifiable from the available callee names.
 * @end */

uint32_t extract_and_dispatch_two_byte_pairs(int *param_1,void *param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  int iVar3;
  uint16_t uStack_c;
  uint16_t uStack_a;
  
  uVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),3,1);
  uVar2 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),2,1);
  uStack_c = CONCAT11((char)uVar1,(char)uVar2);
  uVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),5,1);
  uVar2 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),4,1);
  uStack_a = CONCAT11((char)uVar1,(char)uVar2);
  iVar3 = copy_if_flag_clear(param_1[8],param_2,uStack_c,uStack_a);
  if (iVar3 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = scsi_cdb_base_send_data((ScsiCdbBase *)(uintptr_t)(param_1),param_2,(uint)uStack_a);
  }
  return uVar1;
}

/* @k10d call_single_helper_and_return_zero_1052287e @ 0x1052287e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with the given pointer argument and returns zero.
 * summary:
 *   The function takes one pointer parameter, passes it to
 *   invoke_virtual_slot_two_104ae2e4, and returns 0. No other operations, globals, or side
 *   effects are visible in the pseudocode. The role of the callee is unknown, so the
 *   wrapper's behavior is described mechanically.
 * @end */

uint32_t shooting_telem_vtable_call_helper_ret0_b(void *param_1)

{
  scsi_cmd_base_set_sense_invalid_cdb((ScsiCmdBase *)(uintptr_t)(param_1));
  return 0;
}

/* @k10d build_and_send_two_byte_command @ 0x1052288e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Extracts two bytes from param_1 via helper, packs them into a 16-bit value, and passes
 *   it with other struct fields to a dispatch function.
 * summary:
 *   Calls dispatch_virtual_slot_two_104af096 twice with indices 3 and 2 to retrieve byte
 *   values from the object pointed to by param_1. These bytes are concatenated into a
 *   16-bit value (uStack_a). The function then calls update_buffer_size_and_dispatch with
 *   fields at offsets 0x20, 0x28, 0x24 of param_1 and the packed 16-bit value. If
 *   update_buffer_size_and_dispatch returns non-zero, invoke_virtual_slot_two_104ae294 is
 *   called on param_1. The specific subsystem is not identifiable from the provided
 *   callees.
 * @end */

uint32_t build_and_send_two_byte_command(void *param_1)

{
  uint32_t uVar1;
  uint32_t uVar2;
  int iVar3;
  uint16_t uStack_a;
  
  uVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),3,1);
  uVar2 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),2,1);
  uStack_a = CONCAT11((char)uVar1,(char)uVar2);
  iVar3 = update_buffer_size_and_dispatch(*(uint32_t *)((int)param_1 + 0x20),*(uint32_t *)((int)param_1 + 0x28),
                       uStack_a,*(uint16_t *)((int)param_1 + 0x24));
  if (iVar3 != 0) {
    scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(param_1));
  }
  return 0;
}

/* @k10d call_single_helper_and_return_zero_105228ec @ 0x105228ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with the given pointer argument and returns zero.
 * summary:
 *   The function takes one pointer parameter, passes it to
 *   invoke_virtual_slot_two_104ae294, and returns 0. No other operations, globals, or side
 *   effects are visible in the pseudocode. The role of the callee is unknown, so the
 *   wrapper's behavior is described mechanically.
 * @end */

uint32_t shooting_telem_vtable_call_helper_ret0_c(void *param_1)

{
  scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(param_1));
  return 0;
}

/* @k10d test_mode_config_singleton @ 0x105228fc
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_config_object)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a singleton configuration object, initializing it on first access.
 * summary:
 *   Checks the global flag at 0x8005a3e4; if zero, sets it to 1, constructs a cls_105d8c08
 *   object at 0x8005a3dc, and calls prepend_to_singly_linked_list with 0x800134d0. Returns
 *   the pointer to the object at 0x8005a3dc. The specific role of the configuration object
 *   is not determinable from the provided pseudocode and callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t test_mode_config_singleton(void)

{
                    /* Purpose: Test mode config singleton. One-time init: if _DAT_8005a3e4 == 0,
                       sets it to 1, calls FUN_1052632c(0x8005a3dc) (config ctor) and
                       FUN_105470da(0x800134d0) (register with menu system). Returns config object
                       at 0x8005a3dc.\nReturns: pointer to test-mode config singleton. */
  if (_DAT_8005a3e4/*SDRAM*/ == 0) {
    _DAT_8005a3e4/*SDRAM*/ = 1;
    cls_105d8c08_new((uint32_t *)(0x8005a3dc/*SDRAM*/));
    prepend_to_singly_linked_list((uint32_t *)(0x800134d0/*SDRAM*/));
  }
  return 0x8005a3dc/*SDRAM*/;
}

/* @k10d return_1_stub_10522934 @ 0x10522934
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 281_test_mode_telemetry (address-natural: after test_mode_config_singleton 0x105228fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t shooting_telem_vtable_ret1_c(void)

{
  return 1;
}

/* @k10d return_1_stub_10522938 @ 0x10522938
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 281_test_mode_telemetry (address-natural: after test_mode_config_singleton 0x105228fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t shooting_telem_vtable_ret1_d(void)

{
  return 1;
}

/* @k10d empty_stub_1052293c @ 0x1052293c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 281_test_mode_telemetry (address-natural: after test_mode_config_singleton 0x105228fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t shooting_telem_vtable_identity_b(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d exposure_cfg_loader @ 0x1052293e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed copy_settings_fields_by_mode)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Copies a large set of fields from a settings store into a state object, with the field
 *   set and post-processing gated by a mode parameter.
 * summary:
 *   The function branches on param_3 (values 1, 2, 3, 4, 5, 6, 7, and default). For most
 *   modes it reads values from a sub-object at param_2+0x59 using settings_getter and
 *   writes them to indices in the same object using field_setter. It also makes virtual
 *   calls on param_2 (slot 2) with various arguments to check conditions before writing
 *   specific fields (0x51, 0x5b, 0x60). The prior 'exposure' label is not supported by the
 *   code itself, which performs generic field copying and conditional state updates.
 * @end */

/* WARNING: Instruction at (ram,0x1052335e) overlaps instruction at (ram,0x1052335c)
    */
/* Exposure/flash configuration loader. r8=state+0x164 settings store; reads user settings
   0x128-0x154 via 0x10428ca2, writes fields via 0x10428900; lens/strobe conditional at 1052330e
   (STROBE field 3). */

void exposure_cfg_loader(int param_1,int *param_2,int param_3)

{
  uint8_t uVar2;
  uint16_t uVar1;
  char cVar3;
  int iVar4;
  int *piVar5;
  
  piVar5 = param_2 + 0x59;
  if (param_3 == 5) {
    field_setter((int)piVar5,0x5b,0);
    iVar4 = 0x60;
    uVar2 = 0;
  }
  else {
    if (param_3 == 7) {
      iVar4 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x2b);
      if (iVar4 == 1) {
        uVar2 = settings_getter((int)piVar5,0x128);
        field_setter((int)piVar5,0,uVar2);
        uVar2 = settings_getter((int)piVar5,0x129);
        field_setter((int)piVar5,1,uVar2);
        uVar2 = settings_getter((int)piVar5,0x12a);
        field_setter((int)piVar5,2,uVar2);
        uVar2 = settings_getter((int)piVar5,299);
        field_setter((int)piVar5,3,uVar2);
        uVar2 = settings_getter((int)piVar5,300);
        field_setter((int)piVar5,4,uVar2);
        uVar2 = settings_getter((int)piVar5,0x12d);
        field_setter((int)piVar5,5,uVar2);
        uVar2 = settings_getter((int)piVar5,0x12e);
        field_setter((int)piVar5,6,uVar2);
        uVar2 = settings_getter((int)piVar5,0x12f);
        field_setter((int)piVar5,7,uVar2);
        uVar2 = settings_getter((int)piVar5,0x130);
        field_setter((int)piVar5,8,uVar2);
        uVar2 = settings_getter((int)piVar5,0x131);
        field_setter((int)piVar5,9,uVar2);
        uVar2 = settings_getter((int)piVar5,0x132);
        field_setter((int)piVar5,10,uVar2);
        uVar2 = settings_getter((int)piVar5,0x133);
        field_setter((int)piVar5,0xb,uVar2);
        uVar2 = settings_getter((int)piVar5,0x134);
        field_setter((int)piVar5,0xc,uVar2);
        uVar2 = settings_getter((int)piVar5,0x135);
        field_setter((int)piVar5,0xd,uVar2);
        uVar2 = settings_getter((int)piVar5,0x136);
        field_setter((int)piVar5,0xe,uVar2);
        uVar2 = settings_getter((int)piVar5,0x137);
        field_setter((int)piVar5,0xf,uVar2);
        uVar2 = settings_getter((int)piVar5,0x138);
        field_setter((int)piVar5,0x10,uVar2);
        uVar2 = settings_getter((int)piVar5,0x160);
        field_setter((int)piVar5,0x50,uVar2);
        uVar2 = settings_getter((int)piVar5,0x161);
        field_setter((int)piVar5,0x51,uVar2);
        uVar2 = settings_getter((int)piVar5,0x164);
        field_setter((int)piVar5,0x54,uVar2);
        uVar2 = settings_getter((int)piVar5,0x162);
        field_setter((int)piVar5,0x52,uVar2);
        uVar2 = settings_getter((int)piVar5,0x163);
        field_setter((int)piVar5,0x53,uVar2);
        uVar2 = settings_getter((int)piVar5,0x165);
        field_setter((int)piVar5,0x55,uVar2);
        uVar2 = settings_getter((int)piVar5,0x166);
        field_setter((int)piVar5,0x56,uVar2);
        uVar2 = settings_getter((int)piVar5,0x167);
        field_setter((int)piVar5,0x57,uVar2);
        uVar2 = settings_getter((int)piVar5,0x168);
        field_setter((int)piVar5,0x58,uVar2);
        uVar2 = settings_getter((int)piVar5,0x169);
        field_setter((int)piVar5,0x59,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16a);
        field_setter((int)piVar5,0x5a,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16b);
        field_setter((int)piVar5,0x5b,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16c);
        field_setter((int)piVar5,0x5c,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16d);
        field_setter((int)piVar5,0x5d,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16e);
        field_setter((int)piVar5,0x5e,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16f);
        field_setter((int)piVar5,0x5f,uVar2);
        uVar2 = settings_getter((int)piVar5,0x171);
        field_setter((int)piVar5,0x61,uVar2);
        uVar2 = settings_getter((int)piVar5,0x174);
        field_setter((int)piVar5,100,uVar2);
        uVar2 = settings_getter((int)piVar5,0x175);
        field_setter((int)piVar5,0x65,uVar2);
        uVar2 = settings_getter((int)piVar5,0x176);
        field_setter((int)piVar5,0x66,uVar2);
        uVar2 = settings_getter((int)piVar5,0x177);
        field_setter((int)piVar5,0x67,uVar2);
        uVar2 = settings_getter((int)piVar5,0x178);
        field_setter((int)piVar5,0x68,uVar2);
        uVar2 = settings_getter((int)piVar5,0x179);
        field_setter((int)piVar5,0x69,uVar2);
        uVar2 = settings_getter((int)piVar5,0x17a);
        field_setter((int)piVar5,0x6a,uVar2);
        uVar2 = settings_getter((int)piVar5,0x17b);
        field_setter((int)piVar5,0x6b,uVar2);
        uVar2 = settings_getter((int)piVar5,0x17c);
        field_setter((int)piVar5,0x6c,uVar2);
        uVar1 = read_structured_field((int)piVar5,0,0,0);
        write_two_byte_field((int)piVar5,0,0,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,1,0);
        write_two_byte_field((int)piVar5,0,1,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,2,0);
        write_two_byte_field((int)piVar5,0,2,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,3,0);
        write_two_byte_field((int)piVar5,0,3,uVar1);
        uVar2 = settings_getter((int)piVar5,0x139);
        field_setter((int)piVar5,0x11,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13a);
        field_setter((int)piVar5,0x12,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13b);
        field_setter((int)piVar5,0x13,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13c);
        field_setter((int)piVar5,0x14,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13d);
        field_setter((int)piVar5,0x15,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13e);
        field_setter((int)piVar5,0x16,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13f);
        field_setter((int)piVar5,0x17,uVar2);
        uVar2 = settings_getter((int)piVar5,0x140);
        field_setter((int)piVar5,0x18,uVar2);
        uVar2 = settings_getter((int)piVar5,0x141);
        field_setter((int)piVar5,0x19,uVar2);
        uVar2 = settings_getter((int)piVar5,0x142);
        field_setter((int)piVar5,0x1a,uVar2);
        uVar2 = settings_getter((int)piVar5,0x143);
        field_setter((int)piVar5,0x1b,uVar2);
        uVar2 = settings_getter((int)piVar5,0x144);
        field_setter((int)piVar5,0x1c,uVar2);
        uVar2 = settings_getter((int)piVar5,0x145);
        field_setter((int)piVar5,0x1d,uVar2);
        uVar2 = settings_getter((int)piVar5,0x146);
        field_setter((int)piVar5,0x1e,uVar2);
        uVar2 = settings_getter((int)piVar5,0x147);
        field_setter((int)piVar5,0x1f,uVar2);
        uVar2 = settings_getter((int)piVar5,0x148);
        field_setter((int)piVar5,0x20,uVar2);
        uVar2 = settings_getter((int)piVar5,0x149);
        field_setter((int)piVar5,0x21,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14a);
        field_setter((int)piVar5,0x22,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14b);
        field_setter((int)piVar5,0x23,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14c);
        field_setter((int)piVar5,0x24,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14d);
        field_setter((int)piVar5,0x25,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14e);
        field_setter((int)piVar5,0x26,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14f);
        field_setter((int)piVar5,0x27,uVar2);
        uVar2 = settings_getter((int)piVar5,0x150);
        field_setter((int)piVar5,0x28,uVar2);
        uVar2 = settings_getter((int)piVar5,0x151);
        field_setter((int)piVar5,0x29,uVar2);
        uVar2 = settings_getter((int)piVar5,0x152);
        field_setter((int)piVar5,0x2a,uVar2);
        uVar2 = settings_getter((int)piVar5,0x154);
        field_setter((int)piVar5,0x2c,uVar2);
        uVar2 = settings_getter((int)piVar5,0x155);
        field_setter((int)piVar5,0x2d,uVar2);
        uVar2 = settings_getter((int)piVar5,0x157);
        field_setter((int)piVar5,0x2f,uVar2);
        uVar2 = settings_getter((int)piVar5,0x158);
        field_setter((int)piVar5,0x30,uVar2);
        uVar2 = settings_getter((int)piVar5,0x153);
        field_setter((int)piVar5,0x2b,uVar2);
        uVar2 = settings_getter((int)piVar5,0x156);
        field_setter((int)piVar5,0x2e,uVar2);
        uVar2 = settings_getter((int)piVar5,0x159);
        field_setter((int)piVar5,0x31,uVar2);
        uVar1 = read_structured_field((int)piVar5,0,0,0);
        write_two_byte_field((int)piVar5,0,0,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,2,0);
        write_two_byte_field((int)piVar5,0,2,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,3,0);
        write_two_byte_field((int)piVar5,0,3,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,1,0);
        write_two_byte_field((int)piVar5,0,1,uVar1);
        return;
      }
      return;
    }
    if (param_3 == 1) {
      cVar3 = settings_getter((int)piVar5,0xba);
      if (cVar3 != '\x01') {
        return;
      }
      iVar4 = param_2[0x1f];
      iVar4 = (((vtbl_entry*)(iVar4))[3].fn)((int)(param_2 + 0x1f) + (int)((vtbl_entry*)(iVar4))[3].adj,3);
      if (iVar4 == 0) {
        return;
      }
      iVar4 = 0xd;
      uVar2 = 8;
    }
    else {
      iVar4 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x2b);
      if (iVar4 == 1) {
        uVar2 = settings_getter((int)piVar5,0x128);
        field_setter((int)piVar5,0,uVar2);
        uVar2 = settings_getter((int)piVar5,0x129);
        field_setter((int)piVar5,1,uVar2);
        uVar2 = settings_getter((int)piVar5,0x12a);
        field_setter((int)piVar5,2,uVar2);
        uVar2 = settings_getter((int)piVar5,299);
        field_setter((int)piVar5,3,uVar2);
        uVar2 = settings_getter((int)piVar5,300);
        field_setter((int)piVar5,4,uVar2);
        uVar2 = settings_getter((int)piVar5,0x12d);
        field_setter((int)piVar5,5,uVar2);
        uVar2 = settings_getter((int)piVar5,0x12e);
        field_setter((int)piVar5,6,uVar2);
        uVar2 = settings_getter((int)piVar5,0x12f);
        field_setter((int)piVar5,7,uVar2);
        uVar2 = settings_getter((int)piVar5,0x130);
        field_setter((int)piVar5,8,uVar2);
        uVar2 = settings_getter((int)piVar5,0x131);
        field_setter((int)piVar5,9,uVar2);
        uVar2 = settings_getter((int)piVar5,0x132);
        field_setter((int)piVar5,10,uVar2);
        uVar2 = settings_getter((int)piVar5,0x133);
        field_setter((int)piVar5,0xb,uVar2);
        uVar2 = settings_getter((int)piVar5,0x134);
        field_setter((int)piVar5,0xc,uVar2);
        uVar2 = settings_getter((int)piVar5,0x135);
        field_setter((int)piVar5,0xd,uVar2);
        uVar2 = settings_getter((int)piVar5,0x136);
        field_setter((int)piVar5,0xe,uVar2);
        uVar2 = settings_getter((int)piVar5,0x137);
        field_setter((int)piVar5,0xf,uVar2);
        uVar2 = settings_getter((int)piVar5,0x138);
        field_setter((int)piVar5,0x10,uVar2);
        uVar2 = settings_getter((int)piVar5,0x160);
        field_setter((int)piVar5,0x50,uVar2);
        uVar2 = settings_getter((int)piVar5,0x161);
        field_setter((int)piVar5,0x51,uVar2);
        uVar2 = settings_getter((int)piVar5,0x164);
        field_setter((int)piVar5,0x54,uVar2);
        uVar2 = settings_getter((int)piVar5,0x162);
        field_setter((int)piVar5,0x52,uVar2);
        uVar2 = settings_getter((int)piVar5,0x163);
        field_setter((int)piVar5,0x53,uVar2);
        uVar2 = settings_getter((int)piVar5,0x165);
        field_setter((int)piVar5,0x55,uVar2);
        uVar2 = settings_getter((int)piVar5,0x166);
        field_setter((int)piVar5,0x56,uVar2);
        uVar2 = settings_getter((int)piVar5,0x167);
        field_setter((int)piVar5,0x57,uVar2);
        uVar2 = settings_getter((int)piVar5,0x168);
        field_setter((int)piVar5,0x58,uVar2);
        uVar2 = settings_getter((int)piVar5,0x169);
        field_setter((int)piVar5,0x59,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16a);
        field_setter((int)piVar5,0x5a,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16b);
        field_setter((int)piVar5,0x5b,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16c);
        field_setter((int)piVar5,0x5c,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16d);
        field_setter((int)piVar5,0x5d,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16e);
        field_setter((int)piVar5,0x5e,uVar2);
        uVar2 = settings_getter((int)piVar5,0x16f);
        field_setter((int)piVar5,0x5f,uVar2);
        uVar2 = settings_getter((int)piVar5,0x171);
        field_setter((int)piVar5,0x61,uVar2);
        uVar2 = settings_getter((int)piVar5,0x174);
        field_setter((int)piVar5,100,uVar2);
        uVar2 = settings_getter((int)piVar5,0x175);
        field_setter((int)piVar5,0x65,uVar2);
        uVar2 = settings_getter((int)piVar5,0x176);
        field_setter((int)piVar5,0x66,uVar2);
        uVar2 = settings_getter((int)piVar5,0x177);
        field_setter((int)piVar5,0x67,uVar2);
        uVar2 = settings_getter((int)piVar5,0x178);
        field_setter((int)piVar5,0x68,uVar2);
        uVar2 = settings_getter((int)piVar5,0x179);
        field_setter((int)piVar5,0x69,uVar2);
        uVar2 = settings_getter((int)piVar5,0x17a);
        field_setter((int)piVar5,0x6a,uVar2);
        uVar2 = settings_getter((int)piVar5,0x17b);
        field_setter((int)piVar5,0x6b,uVar2);
        uVar2 = settings_getter((int)piVar5,0x17c);
        field_setter((int)piVar5,0x6c,uVar2);
        uVar1 = read_structured_field((int)piVar5,0,0,0);
        write_two_byte_field((int)piVar5,0,0,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,1,0);
        write_two_byte_field((int)piVar5,0,1,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,2,0);
        write_two_byte_field((int)piVar5,0,2,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,3,0);
        write_two_byte_field((int)piVar5,0,3,uVar1);
        uVar2 = settings_getter((int)piVar5,0x139);
        field_setter((int)piVar5,0x11,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13a);
        field_setter((int)piVar5,0x12,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13b);
        field_setter((int)piVar5,0x13,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13c);
        field_setter((int)piVar5,0x14,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13d);
        field_setter((int)piVar5,0x15,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13e);
        field_setter((int)piVar5,0x16,uVar2);
        uVar2 = settings_getter((int)piVar5,0x13f);
        field_setter((int)piVar5,0x17,uVar2);
        uVar2 = settings_getter((int)piVar5,0x140);
        field_setter((int)piVar5,0x18,uVar2);
        uVar2 = settings_getter((int)piVar5,0x141);
        field_setter((int)piVar5,0x19,uVar2);
        uVar2 = settings_getter((int)piVar5,0x142);
        field_setter((int)piVar5,0x1a,uVar2);
        uVar2 = settings_getter((int)piVar5,0x143);
        field_setter((int)piVar5,0x1b,uVar2);
        uVar2 = settings_getter((int)piVar5,0x144);
        field_setter((int)piVar5,0x1c,uVar2);
        uVar2 = settings_getter((int)piVar5,0x145);
        field_setter((int)piVar5,0x1d,uVar2);
        uVar2 = settings_getter((int)piVar5,0x146);
        field_setter((int)piVar5,0x1e,uVar2);
        uVar2 = settings_getter((int)piVar5,0x147);
        field_setter((int)piVar5,0x1f,uVar2);
        uVar2 = settings_getter((int)piVar5,0x148);
        field_setter((int)piVar5,0x20,uVar2);
        uVar2 = settings_getter((int)piVar5,0x149);
        field_setter((int)piVar5,0x21,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14a);
        field_setter((int)piVar5,0x22,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14b);
        field_setter((int)piVar5,0x23,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14c);
        field_setter((int)piVar5,0x24,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14d);
        field_setter((int)piVar5,0x25,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14e);
        field_setter((int)piVar5,0x26,uVar2);
        uVar2 = settings_getter((int)piVar5,0x14f);
        field_setter((int)piVar5,0x27,uVar2);
        uVar2 = settings_getter((int)piVar5,0x150);
        field_setter((int)piVar5,0x28,uVar2);
        uVar2 = settings_getter((int)piVar5,0x151);
        field_setter((int)piVar5,0x29,uVar2);
        uVar2 = settings_getter((int)piVar5,0x152);
        field_setter((int)piVar5,0x2a,uVar2);
        uVar2 = settings_getter((int)piVar5,0x154);
        field_setter((int)piVar5,0x2c,uVar2);
        uVar2 = settings_getter((int)piVar5,0x155);
        field_setter((int)piVar5,0x2d,uVar2);
        uVar2 = settings_getter((int)piVar5,0x157);
        field_setter((int)piVar5,0x2f,uVar2);
        uVar2 = settings_getter((int)piVar5,0x158);
        field_setter((int)piVar5,0x30,uVar2);
        uVar2 = settings_getter((int)piVar5,0x153);
        field_setter((int)piVar5,0x2b,uVar2);
        uVar2 = settings_getter((int)piVar5,0x156);
        field_setter((int)piVar5,0x2e,uVar2);
        uVar2 = settings_getter((int)piVar5,0x159);
        field_setter((int)piVar5,0x31,uVar2);
        uVar1 = read_structured_field((int)piVar5,0,0,0);
        write_two_byte_field((int)piVar5,0,0,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,2,0);
        write_two_byte_field((int)piVar5,0,2,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,3,0);
        write_two_byte_field((int)piVar5,0,3,uVar1);
        uVar1 = read_structured_field((int)piVar5,0,1,0);
        write_two_byte_field((int)piVar5,0,1,uVar1);
      }
      cVar3 = settings_getter((int)piVar5,0xbb);
      if (cVar3 == '\0') {
        field_setter((int)piVar5,0x11,7);
        field_setter((int)piVar5,0x12,7);
      }
      if (*(char *)(param_1 + 4) != '\0') {
        field_setter((int)piVar5,0x51,2);
        field_setter((int)piVar5,0x5b,0);
      }
      cVar3 = settings_getter((int)piVar5,0x60);
      if (cVar3 != '\0') {
        field_setter((int)piVar5,0x5b,0);
      }
      iVar4 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
      iVar4 = call_two_helpers_in_sequence_104f1b02(*(uint32_t *)(iVar4 + 0x74));
      if (iVar4 == 10) {
        field_setter((int)piVar5,0x5b,0);
      }
      cVar3 = settings_getter((int)piVar5,0x51);
      if (cVar3 != '\0') {
        field_setter((int)piVar5,0x5b,0);
      }
      iVar4 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x10);
      if ((iVar4 != 1) ||
         (iVar4 = (((vtbl_entry*)(*param_2))[2].fn)
                            ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x14), iVar4 == 0)) {
        field_setter((int)piVar5,0x60,0);
      }
      iVar4 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0xf);
      if (iVar4 == 1) {
        iVar4 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x12)
        ;
        param_2[0x140] = iVar4;
        iVar4 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x13)
        ;
        param_2[0x141] = iVar4 + 1;
      }
      if ((param_3 == 2) || (param_3 == 3)) {
        field_setter((int)piVar5,0x51,0);
        field_setter((int)piVar5,0x5b,0);
        field_setter((int)piVar5,0x60,0);
      }
      if (param_3 == 4) {
        field_setter((int)piVar5,0x51,0);
        field_setter((int)piVar5,0x5b,0);
      }
      if (param_3 != 6) {
        return;
      }
      field_setter((int)piVar5,0x51,2);
      field_setter((int)piVar5,0x52,0);
      field_setter((int)piVar5,0x5b,0);
      iVar4 = 0x60;
      uVar2 = 0;
    }
  }
  field_setter((int)piVar5,iVar4,uVar2);
  return;
}

/* @k10d copy_settings_to_destination_buffer @ 0x10523e7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10523ec2) overlaps instruction at (ram,0x10523ec0)
    */

void copy_settings_to_destination_buffer(uint32_t param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  uint16_t uVar4;
  void *pvVar5;
  
  iVar1 = camera_settings_mgr_get_instance();
  pvVar5 = *(void **)(iVar1 + 8);
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(pvVar5));
  ImgProcSubsysMgr *mgr = img_proc_subsys_mgr_get_instance();
  uVar2 = check_object_property_43((int)mgr->members[28]);
  param_2 = param_2 + 0x164;
  if (uVar2 == 0) {
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0xd);
    field_setter(param_2,0xd,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0xe);
    field_setter(param_2,0xe,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0xf);
    field_setter(param_2,0xf,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x10);
    field_setter(param_2,0x10,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x11);
    field_setter(param_2,0x11,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x12);
    field_setter(param_2,0x12,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x13);
    field_setter(param_2,0x13,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x14);
    field_setter(param_2,0x14,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x15);
    field_setter(param_2,0x15,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x16);
    field_setter(param_2,0x16,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x17);
    field_setter(param_2,0x17,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x18);
    field_setter(param_2,0x18,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x19);
    field_setter(param_2,0x19,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x1a);
    field_setter(param_2,0x1a,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x1b);
    field_setter(param_2,0x1b,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x1c);
    field_setter(param_2,0x1c,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x1d);
    field_setter(param_2,0x1d,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x1e);
    field_setter(param_2,0x1e,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x1f);
    field_setter(param_2,0x1f,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x20);
    field_setter(param_2,0x20,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x21);
    field_setter(param_2,0x21,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x22);
    field_setter(param_2,0x22,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x23);
    field_setter(param_2,0x23,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x24);
    field_setter(param_2,0x24,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x25);
    field_setter(param_2,0x25,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x26);
    field_setter(param_2,0x26,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x27);
    field_setter(param_2,0x27,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x28);
    field_setter(param_2,0x28,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x29);
    field_setter(param_2,0x29,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x2a);
    field_setter(param_2,0x2a,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x2c);
    field_setter(param_2,0x2c,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x2d);
    field_setter(param_2,0x2d,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x2f);
    field_setter(param_2,0x2f,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x30);
    field_setter(param_2,0x30,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x2b);
    field_setter(param_2,0x2b,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x2e);
    field_setter(param_2,0x2e,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x31);
    field_setter(param_2,0x31,(char)uVar3);
    uVar4 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar5),0,0);
    write_two_byte_field(param_2,0,0,uVar4);
    uVar4 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar5),0,2);
    write_two_byte_field(param_2,0,2,uVar4);
    uVar4 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar5),0,3);
    write_two_byte_field(param_2,0,3,uVar4);
    uVar4 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar5),0,1);
  }
  else {
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x135);
    field_setter(param_2,0xd,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x136);
    field_setter(param_2,0xe,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x137);
    field_setter(param_2,0xf,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x138);
    field_setter(param_2,0x10,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x139);
    field_setter(param_2,0x11,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x13a);
    field_setter(param_2,0x12,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x13b);
    field_setter(param_2,0x13,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x13c);
    field_setter(param_2,0x14,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x13d);
    field_setter(param_2,0x15,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x13e);
    field_setter(param_2,0x16,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x13f);
    field_setter(param_2,0x17,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x140);
    field_setter(param_2,0x18,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x141);
    field_setter(param_2,0x19,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x142);
    field_setter(param_2,0x1a,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x143);
    field_setter(param_2,0x1b,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x144);
    field_setter(param_2,0x1c,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x145);
    field_setter(param_2,0x1d,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x146);
    field_setter(param_2,0x1e,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x147);
    field_setter(param_2,0x1f,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x148);
    field_setter(param_2,0x20,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x149);
    field_setter(param_2,0x21,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x14a);
    field_setter(param_2,0x22,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x14b);
    field_setter(param_2,0x23,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x14c);
    field_setter(param_2,0x24,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x14d);
    field_setter(param_2,0x25,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x14e);
    field_setter(param_2,0x26,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x14f);
    field_setter(param_2,0x27,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x150);
    field_setter(param_2,0x28,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x151);
    field_setter(param_2,0x29,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x152);
    field_setter(param_2,0x2a,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x154);
    field_setter(param_2,0x2c,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x155);
    field_setter(param_2,0x2d,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x157);
    field_setter(param_2,0x2f,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x158);
    field_setter(param_2,0x30,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x153);
    field_setter(param_2,0x2b,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x156);
    field_setter(param_2,0x2e,(char)uVar3);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),0x159);
    field_setter(param_2,0x31,(char)uVar3);
    uVar4 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)(pvVar5),0,0,0);
    write_two_byte_field(param_2,0,0,uVar4);
    uVar4 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)(pvVar5),0,2,0);
    write_two_byte_field(param_2,0,2,uVar4);
    uVar4 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)(pvVar5),0,3,0);
    write_two_byte_field(param_2,0,3,uVar4);
    uVar4 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)(pvVar5),0,1,0);
  }
  write_two_byte_field(param_2,0,1,uVar4);
  return;
}

/* @k10d apply_setting_pair_to_target @ 0x10524786
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Stores a flag in a struct, refreshes settings, and passes two setting values to a
 *   helper.
 * summary:
 *   Writes param_2 to offset 4 and 0 to offset 5 of the object pointed to by param_1. If
 *   param_3 is 0, it refreshes the settings working copy, reads two specific settings (IDs
 *   0x51/0x54 or 0x161/0x164 depending on a condition from check_object_property_43), and
 *   calls dispatch_event_with_timeout_104b8bd0 with the first setting value (or 2 if the
 *   flag is 0) and the second setting value. If param_3 is non-zero, it sets offset 5 to 1.
 * @end */

__attribute__((noinline, noipa)) void apply_setting_pair_to_target(int param_1,uint8_t param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  void *pvVar5;
  uint32_t uVar6;
  
  *(uint8_t *)(param_1 + 4) = param_2;
  *(uint8_t *)(param_1 + 5) = 0;
  if (param_3 == 0) {
    ImgProcSubsysMgr *mgr = img_proc_subsys_mgr_get_instance();
  uVar2 = check_object_property_43((int)mgr->members[28]);
    iVar1 = camera_settings_mgr_get_instance();
    pvVar5 = *(void **)(iVar1 + 8);
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(pvVar5));
    if (uVar2 == 0) {
      iVar1 = 0x51;
    }
    else {
      iVar1 = 0x161;
    }
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),iVar1);
    if (uVar2 == 0) {
      iVar1 = 0x54;
    }
    else {
      iVar1 = 0x164;
    }
    uVar4 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),iVar1);
    uVar6 = 2;
    if (*(char *)(param_1 + 4) == '\0') {
      uVar6 = uVar3;
    }
    iVar1 = cpucom_cam_ctrl_mgr_instance();
    cpucom_cam_ctrl_disp2f_var_b((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)),uVar6,uVar4,0);
  }
  else {
    *(uint8_t *)(param_1 + 5) = 1;
  }
  return;
}

/* @k10d FUN_1052482c @ 0x1052482c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 281_test_mode_telemetry (address-natural: after apply_setting_pair_to_target 0x10524786)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t read_byte_at_offset_4(int param_1)

{
  return *(uint8_t *)(param_1 + 4);
}

/* @k10d update_setting_pair_from_working_copy @ 0x10524832
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy and writes two related setting values to a target
 *   object.
 * summary:
 *   The function first clears a byte at offset 5 of the input parameter. It retrieves a
 *   settings object via camera_settings_mgr_get_instance and calls
 *   settings_refresh_working_copy to synchronize the working copy. It then uses
 *   get_or_create_singleton_object_104fb12e and check_object_property_43 to determine a
 *   mode flag (uVar2), which selects between two pairs of setting IDs (0x51/0x54 or
 *   0x161/0x164). It reads these two settings using setting_get. Finally, it calls
 *   dispatch_event_with_timeout_104b8bd0 with a value derived from the first setting (or a
 *   constant 2 if a flag at param_1+4 is zero) and the second setting value.
 * @end */

void update_setting_pair_from_working_copy(int param_1)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  void *pvVar5;
  uint32_t uVar6;
  
  *(uint8_t *)(param_1 + 5) = 0;
  ImgProcSubsysMgr *mgr = img_proc_subsys_mgr_get_instance();
  uVar2 = check_object_property_43((int)mgr->members[28]);
  iVar1 = camera_settings_mgr_get_instance();
  pvVar5 = *(void **)(iVar1 + 8);
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(pvVar5));
  if (uVar2 == 0) {
    iVar1 = 0x51;
  }
  else {
    iVar1 = 0x161;
  }
  uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),iVar1);
  if (uVar2 == 0) {
    iVar1 = 0x54;
  }
  else {
    iVar1 = 0x164;
  }
  uVar4 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar5),iVar1);
  uVar6 = 2;
  if (*(char *)(param_1 + 4) == '\0') {
    uVar6 = uVar3;
  }
  iVar1 = cpucom_cam_ctrl_mgr_instance();
  cpucom_cam_ctrl_disp2f_var_b((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)),uVar6,uVar4,0);
  return;
}

/* @k10d call_virtual_slot_two_with_arg_nine @ 0x105248c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * @end */

bool call_virtual_slot_two_with_arg_nine(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_2 + 0x114);
  iVar1 = (((vtbl_entry*)(iVar1))[3].fn)(param_2 + 0x114 + (int)((vtbl_entry*)(iVar1))[3].adj,9);
  return iVar1 != 0;
}

/* @k10d emit_state_values_to_stream @ 0x105248f2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Iterates through sub-objects in a state structure and emits their values to a target
 *   object via helper functions.
 * summary:
 *   The function checks a flag at param_2+0x40 and, if set, iterates through multiple sub-
 *   objects within param_3 (at offsets 0x1c, 0x30, 0x7c, 0xb0, 0xc4, 0xd8, 0x11c, 0x140,
 *   etc.). It calls virtual methods on these sub-objects to extract values and passes them
 *   to parse_and_store_buffered_records and copy_stream_bytes_into_struct. It also calls
 *   specific getter functions (cpucom_batt_get_kind, etc.) on a sub-object at
 *   param_3+0x4b0. The pattern suggests serializing or transmitting a large state structure
 *   to a destination object.
 * @end */

void emit_state_values_to_stream(uint32_t param_1,int param_2,int param_3)

{
  void *pvVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iStack_4c;
  int iStack_48;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  
  if (*(char *)(param_2 + 0x40) != '\0') {
    append_bytes_to_ring_buffer(param_2,0x105d8c30/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8c44/*ROM*/,0);
    piVar3 = (int *)(param_3 + 0x1c);
    pvVar1 = (void *)(uintptr_t)cpucom_ae_get_tvd((CpucomAeInfo *)(piVar3));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8c4c/*ROM*/,0);
    pvVar1 = (void *)(uintptr_t)cpucom_ae_get_avd((CpucomAeInfo *)(piVar3));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8c54/*ROM*/,0);
    pvVar1 = (void *)(uintptr_t)cpucom_ae_get_svd((CpucomAeInfo *)(piVar3));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8c5c/*ROM*/,0);
    pvVar1 = (void *)(uintptr_t)cpucom_ae_get_xvd((CpucomAeInfo *)(piVar3));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8c64/*ROM*/,0);
    pvVar1 = (void *)(uintptr_t)cpucom_ae_get_aeb_xvd((CpucomAeInfo *)(piVar3));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8c74/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,4);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8c80/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8c94/*ROM*/,0);
    piVar3 = (int *)(param_3 + 0xec);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8ca4/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,3);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8cb8/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,8);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8cc8/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,9);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8cd4/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,10)
    ;
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8cec/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0xb);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8cf8/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0xc);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8d0c/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0xd);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8d1c/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,0xe);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8d30/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8d48/*ROM*/,0);
    piVar3 = (int *)(param_3 + 0x30);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,1);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8d58/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,8);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8d64/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,10)
    ;
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8d6c/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0xc);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8d74/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,0x14);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8d7c/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8d94/*ROM*/,0);
    piVar3 = (int *)(param_3 + 0x7c);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8da0/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,6);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8da8/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,9);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8db4/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0xb);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8dbc/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0x12);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8dcc/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0x13);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8ddc/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0x14);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8dec/*ROM*/,0);
    iVar4 = 0;
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                               ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,0x15);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8dfc/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8e14/*ROM*/,0);
    append_newline_to_buffer(param_2,0);
    iStack_14 = 1;
    do {
      piVar3 = (int *)(param_3 + 0xb0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 1);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 2);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iVar4 + 3);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      iVar4 = iVar4 + 4;
      iStack_14 = iStack_14 + -1;
    } while (-1 < iStack_14);
    append_newline_to_buffer(param_2,0);
    iVar5 = 8;
    iVar4 = 1;
    do {
      piVar3 = (int *)(param_3 + 0xb0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar5);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar5 + 1);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar5 + 2);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iVar5 + 3);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      iVar4 = iVar4 + -1;
      iVar5 = iVar5 + 4;
    } while (-1 < iVar4);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8e28/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8e4c/*ROM*/,0);
    append_newline_to_buffer(param_2,0);
    iVar4 = 0;
    iStack_2c = 1;
    do {
      piVar3 = (int *)(param_3 + 0xc4);
      uVar2 = (((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4);
      copy_stream_bytes_into_struct(param_2,(void*)(uVar2),0,0);
      uVar2 = (((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 1)
      ;
      copy_stream_bytes_into_struct(param_2,(void*)(uVar2),0,0);
      uVar2 = (((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 2)
      ;
      copy_stream_bytes_into_struct(param_2,(void*)(uVar2),0,0);
      uVar2 = (((vtbl_entry*)(*piVar3))[2].fn)((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iVar4 + 3)
      ;
      copy_stream_bytes_into_struct(param_2,(void*)(uVar2),0,0);
      iVar4 = iVar4 + 4;
      iStack_2c = iStack_2c + -1;
    } while (-1 < iStack_2c);
    append_newline_to_buffer(param_2,0);
    iStack_48 = 8;
    iStack_28 = 1;
    do {
      piVar3 = (int *)(param_3 + 0xc4);
      uVar2 = (((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iStack_48)
      ;
      copy_stream_bytes_into_struct(param_2,(void*)(uVar2),0,0);
      uVar2 = (((vtbl_entry*)(*piVar3))[2].fn)
                        ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iStack_48 + 1);
      copy_stream_bytes_into_struct(param_2,(void*)(uVar2),0,0);
      uVar2 = (((vtbl_entry*)(*piVar3))[2].fn)
                        ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iStack_48 + 2);
      copy_stream_bytes_into_struct(param_2,(void*)(uVar2),0,0);
      uVar2 = (((vtbl_entry*)(*piVar3))[2].fn)
                        ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iStack_48 + 3);
      copy_stream_bytes_into_struct(param_2,(void*)(uVar2),0,0);
      iStack_48 = iStack_48 + 4;
      iStack_28 = iStack_28 + -1;
    } while (-1 < iStack_28);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8e60/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8e84/*ROM*/,0);
    append_newline_to_buffer(param_2,0);
    iVar4 = 0;
    iStack_24 = 1;
    do {
      piVar3 = (int *)(param_3 + 0xd8);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 1);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 2);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iVar4 + 3);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      iVar4 = iVar4 + 4;
      iStack_24 = iStack_24 + -1;
    } while (-1 < iStack_24);
    append_newline_to_buffer(param_2,0);
    iVar4 = 8;
    iStack_20 = 1;
    do {
      piVar3 = (int *)(param_3 + 0xd8);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 1);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 2);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iVar4 + 3);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      iVar4 = iVar4 + 4;
      iStack_20 = iStack_20 + -1;
    } while (-1 < iStack_20);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8e98/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8eb4/*ROM*/,0);
    append_newline_to_buffer(param_2,0);
    iVar4 = 0;
    iStack_30 = 1;
    do {
      piVar3 = (int *)(param_3 + 0x140);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 1);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 2);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iVar4 + 3);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      iVar4 = iVar4 + 4;
      iStack_30 = iStack_30 + -1;
    } while (-1 < iStack_30);
    append_newline_to_buffer(param_2,0);
    iVar4 = 8;
    iStack_34 = 1;
    do {
      piVar3 = (int *)(param_3 + 0x140);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 1);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 2);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iVar4 + 3);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      iVar4 = iVar4 + 4;
      iStack_34 = iStack_34 + -1;
    } while (-1 < iStack_34);
    append_newline_to_buffer(param_2,0);
    iVar4 = 0x10;
    iStack_38 = 1;
    do {
      piVar3 = (int *)(param_3 + 0x140);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 1);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 2);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iVar4 + 3);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      iVar4 = iVar4 + 4;
      iStack_38 = iStack_38 + -1;
    } while (-1 < iStack_38);
    append_newline_to_buffer(param_2,0);
    iStack_4c = 0x18;
    iStack_3c = 1;
    do {
      piVar3 = (int *)(param_3 + 0x140);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iStack_4c);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iStack_4c + 1);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iStack_4c + 2);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iStack_4c + 3);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      iStack_4c = iStack_4c + 4;
      iStack_3c = iStack_3c + -1;
    } while (-1 < iStack_3c);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8ec0/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8ed8/*ROM*/,0);
    append_newline_to_buffer(param_2,0);
    iVar4 = 0;
    iStack_1c = 1;
    do {
      piVar3 = (int *)(param_3 + 0x11c);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 1);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 2);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iVar4 + 3);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      iVar4 = iVar4 + 4;
      iStack_1c = iStack_1c + -1;
    } while (-1 < iStack_1c);
    append_newline_to_buffer(param_2,0);
    iVar4 = 8;
    iStack_18 = 1;
    do {
      piVar3 = (int *)(param_3 + 0x11c);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 1);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,iVar4 + 2);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)
                                 ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,iVar4 + 3);
      parse_and_store_buffered_records(param_2,pvVar1,1,0);
      iVar4 = iVar4 + 4;
      iStack_18 = iStack_18 + -1;
    } while (-1 < iStack_18);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8eec/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8f04/*ROM*/,0);
    iVar4 = param_3 + 0x4b0;
    pvVar1 = (void *)(uintptr_t)cpucom_batt_get_kind((CpucomBattInfo *)(uintptr_t)((void*)(iVar4)));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8f0c/*ROM*/,0);
    pvVar1 = (void *)(uintptr_t)cpucom_batt_get_body_level((CpucomBattInfo *)(uintptr_t)((void*)(iVar4)));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8f20/*ROM*/,0);
    pvVar1 = (void *)(uintptr_t)cpucom_batt_get_grip_level((CpucomBattInfo *)(uintptr_t)((void*)(iVar4)));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8f34/*ROM*/,0);
    pvVar1 = (void *)(uintptr_t)cpucom_batt_get_body_noload_ad((CpucomBattInfo *)(uintptr_t)((void*)(iVar4)));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8f48/*ROM*/,0);
    pvVar1 = (void *)(uintptr_t)cpucom_batt_get_body_load_ad((CpucomBattInfo *)(uintptr_t)((void*)(iVar4)));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8f5c/*ROM*/,0);
    pvVar1 = (void *)(uintptr_t)cpucom_batt_get_grip_noload_ad((CpucomBattInfo *)(uintptr_t)((void*)(iVar4)));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8f70/*ROM*/,0);
    pvVar1 = (void *)(uintptr_t)cpucom_batt_get_grip_load_ad((CpucomBattInfo *)(uintptr_t)((void*)(iVar4)));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8f84/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8fa0/*ROM*/,0);
    pvVar1 = (void *)cpucom_release_count_get_value((CpucomReleaseCount *)(uintptr_t)((int *)(param_3 + 0x10c)));
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8fac/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8fc4/*ROM*/,0);
    iVar4 = *(int *)(param_3 + 0x9c);
    pvVar1 = (void *)(((vtbl_entry*)(iVar4))[2].fn)(param_3 + 0x9c + (int)((vtbl_entry*)(iVar4))[2].adj,0);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8fd0/*ROM*/,0);
    append_bytes_to_ring_buffer(param_2,0x105d8fe0/*ROM*/,0);
    piVar3 = (int *)(param_3 + 0x4bc);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d8fec/*ROM*/,0);
    pvVar1 = (void *)(((vtbl_entry*)(*piVar3))[2].fn)((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,8);
    parse_and_store_buffered_records(param_2,pvVar1,1,0);
    append_newline_to_buffer(param_2,0);
  }
  return;
}

/* @k10d send_data_blocks_via_channel @ 0x10525d56
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Iterates over a buffer in 0x10-byte chunks, sending each chunk via a channel interface
 *   with periodic header writes.
 * summary:
 *   The function calculates the number of 0x10-byte blocks from param_4 and loops through
 *   them. For each block, it calls parse_two_string_lists_into_array to transmit data from
 *   param_5 and param_3, followed by append_newline_to_buffer. Every 64 iterations, it
 *   calls append_bytes_to_ring_buffer three times with fixed addresses (0x105d8ffc,
 *   0x105d9058, 0x105d90b4), likely to send headers or control packets. The specific
 *   subsystem (e.g., CF card, lens, or PRIME) is not identifiable from the unnamed callees.
 * @end */

/* WARNING: Instruction at (ram,0x10525d78) overlaps instruction at (ram,0x10525d76)
    */

void send_data_blocks_via_channel(uint32_t param_1,int param_2,int param_3,int param_4,void *param_5)

{
  uint uVar1;
  int iStack_2c;
  
  iStack_2c = (int)(((uint)(param_4 >> 3) >> 0x1c) + param_4) >> 4;
  if (0 < iStack_2c) {
    uVar1 = 0;
    iStack_2c = iStack_2c + -3;
    if (2 < iStack_2c) {
      do {
        if (uVar1 == (uint)(((int)uVar1 >> 6) * 0x40)) {
          append_bytes_to_ring_buffer(param_2,0x105d8ffc/*ROM*/,3);
          append_bytes_to_ring_buffer(param_2,0x105d9058/*ROM*/,3);
          append_bytes_to_ring_buffer(param_2,0x105d90b4/*ROM*/,3);
          uVar1 = 0;
        }
        parse_two_string_lists_into_array(param_2,param_5,param_3,(void *)3);
        append_newline_to_buffer(param_2,3);
        uVar1 = uVar1 + 1 & 0xffff;
        if (uVar1 == (uint)(((int)uVar1 >> 6) * 0x40)) {
          append_bytes_to_ring_buffer(param_2,0x105d8ffc/*ROM*/,3);
          append_bytes_to_ring_buffer(param_2,0x105d9058/*ROM*/,3);
          append_bytes_to_ring_buffer(param_2,0x105d90b4/*ROM*/,3);
          uVar1 = 0;
        }
        parse_two_string_lists_into_array((int)(param_2),(char *)((int)param_5 + 0x10),(int)(param_3 + 0x10),(void *)3);
        append_newline_to_buffer(param_2,3);
        uVar1 = uVar1 + 1 & 0xffff;
        if (uVar1 == (uint)(((int)uVar1 >> 6) * 0x40)) {
          append_bytes_to_ring_buffer(param_2,0x105d8ffc/*ROM*/,3);
          append_bytes_to_ring_buffer(param_2,0x105d9058/*ROM*/,3);
          append_bytes_to_ring_buffer(param_2,0x105d90b4/*ROM*/,3);
          uVar1 = 0;
        }
        parse_two_string_lists_into_array((int)(param_2),(char *)((int)param_5 + 0x20),(int)(param_3 + 0x20),(void *)3);
        append_newline_to_buffer(param_2,3);
        param_3 = param_3 + 0x30;
        uVar1 = uVar1 + 1 & 0xffff;
        param_5 = (void *)((int)param_5 + 0x30);
        iStack_2c = iStack_2c + -3;
      } while (-1 < iStack_2c);
    }
    for (iStack_2c = iStack_2c + 2; -1 < iStack_2c; iStack_2c = iStack_2c + -1) {
      if (uVar1 == (uint)(((int)uVar1 >> 6) * 0x40)) {
        append_bytes_to_ring_buffer(param_2,0x105d8ffc/*ROM*/,3);
        append_bytes_to_ring_buffer(param_2,0x105d9058/*ROM*/,3);
        append_bytes_to_ring_buffer(param_2,0x105d90b4/*ROM*/,3);
        uVar1 = 0;
      }
      parse_two_string_lists_into_array(param_2,param_5,param_3,(void *)3);
      append_newline_to_buffer(param_2,3);
      param_3 = param_3 + 0x10;
      param_5 = (void *)((int)param_5 + 0x10);
      uVar1 = uVar1 + 1 & 0xffff;
    }
  }
  return;
}

