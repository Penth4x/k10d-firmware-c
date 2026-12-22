#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "event_settings_mgr_242.h"
#include "module_settings_mgr_243.h"
#include "settings_ctx_mgr_109.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "fat_geom_req.h"
#include "mode_ctrl_subsys_mgr.h"
#include "cpucom_cam_cmd_handler.h"
#include "media_root_mgr.h"
#include "settings_dispatcher_mgr.h"
#include "settings_dispatcher.h"
#include "osd_blitter.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_batt_channel.h"
#include "cpucom_batt_info.h"
#include "cpucom_diag_handlers.h"
#include "core_descriptor_ops.h"

/* @k10d cls_1059ebd0_delete @ 0x1042e0dc
 * name: verified (structural evidence: stores vtable 0x1059ebd0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059ebd0 (vtable 0x1059ebd0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059ebd0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059ebd0_delete(cls_1059ebd0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059ebd0 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_1059ebd0/*ROM*/;
    release_virtual_members(param_1);
    object_base_delete((ObjectBase *)(void *)((void *)&param_1->field_0x0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1059ebd0_new @ 0x1042e072
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x1059ebd0; returns param_1)
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059ebd0 (vtable 0x1059ebd0, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x1059ebd0; returns param_1
 * @end */

cls_1059e380 * cls_1059ebd0_new(cls_1059ebd0 *param_1)

{
  if ((param_1 != (cls_1059ebd0 *)0x0) ||
     (param_1 = (cls_1059ebd0 *)heap_alloc((void *)0x38), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)param_1));
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)(&DAT_1059ebd0/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field2_0x8 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field3_0xc = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field4_0x10 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field5_0x14 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field6_0x18 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field7_0x1c = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field8_0x20 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field9_0x24 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field10_0x28 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field11_0x2c = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field12_0x30 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field13_0x34 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d cls_1059ec78_delete @ 0x1042e18a
 * name: verified (structural evidence: stores vtable 0x1059ec78 to *this; heap_free(this) under (param_2 & 1))
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059ec78 (vtable 0x1059ec78): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059ec78 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059ec78_delete(cls_1059ec78 *param_1, uint param_2)

{
  if (param_1 != (cls_1059ec78 *)0x0) {
    param_1->field_0x0 = 0x1059ec78/*ROM*/;
    param_1->field_0x8 = 0x1059ecb0/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x2c)), 2);
    fat_geom_req_delete((FatGeomReq *)(uintptr_t)(((char *)param_1 + 0x14)), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1059ec78_new @ 0x1042e116
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x1059ec78; returns param_1)
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059ec78 (vtable 0x1059ec78, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x1059ec78; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x1042e130) overlaps instruction at (ram,0x1042e12e)
    */

uint32_t * cls_1059ec78_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x38), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,0xff,9);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 2));
    *param_1 = 0x1059ec78/*ROM*/;
    param_1[2] = 0x1059ecb0/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    fat_geom_req_new((FatGeomReq *)(uintptr_t)(param_1 + 5));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 0xb))));
    param_1[0xd] = 0;
  }
  return param_1;
}

/* @k10d empty_stub_1042e070 @ 0x1042e070
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 109_settings_context_manager (address-natural: after release_virtual_members 0x1042de66)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042e070(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1042e244 @ 0x1042e244
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 109_settings_context_manager (address-natural: after return_1_stub_1042e240 0x1042e240)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042e244(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d free_object_if_flag_set_1042d8fe @ 0x1042d8fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1042d8fe(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x1059e9a4/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_composite_object_members_1042d952 @ 0x1042d952
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes 12 sub-objects within a composite structure and registers
 *   them with a central manager.
 * summary:
 *   The function allocates 12 distinct heap objects of varying sizes (0x10 to 0x7c bytes),
 *   initializes each via specific constructors, and stores their pointers in the parameter
 *   structure at offsets 0x04 through 0x34. It then calls a common registration function
 *   (0x1046c236) for each object with unique ID pairs, and finally links several sub-object
 *   pointers into the largest object (0x7c bytes) before initializing it.
 * @end */

uint32_t init_composite_object_members_1042d952(int param_1)

{
  void *pv_alloc_;
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  
  iVar1 = (uint32_t)(uintptr_t)settings_disp_mgr_get_instance();
  uVar4 = *(uint32_t *)(iVar1 + 4);
  pv_alloc_ = heap_alloc((void *)0x18);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cls_1059e680_new((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 8) = iVar1;
  initialize_object_from_globals(iVar1,0);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x23), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 8))));
  pv_alloc_ = heap_alloc((void *)0x10);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cpucom_cam_cmd_handler_new((CpucomCamCmdHandler *)(iVar1));
  }
  *(int *)(param_1 + 0xc) = iVar1;
  cpucom_cam_cmd_handler_init((CpucomCamCmdHandler *)iVar1,0);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x1d), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0xc))));
  pv_alloc_ = heap_alloc((void *)0x34);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cls_1059e9b4_new((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 0x10) = iVar1;
  populate_struct_from_three_sources(iVar1,0);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x10), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x10))));
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x11), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x10))));
  pv_alloc_ = heap_alloc((void *)0x14);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cls_1059e728_new((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 0x14) = iVar1;
  copy_three_fields_from_source_1042a8ba(iVar1,0);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x16), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))));
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x17), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))));
  pv_alloc_ = heap_alloc((void *)0x14);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cls_1059e7c8_new((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 0x18) = iVar1;
  copy_three_fields_from_source_1042b4aa(iVar1,0);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x14), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x18))));
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x15), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x18))));
  pv_alloc_ = heap_alloc((void *)0x20);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cls_1059e5b8_new((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 0x1c) = iVar1;
  copy_state_fields_from_source(iVar1,0);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x1a), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x1c))));
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x1b), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x1c))));
  pv_alloc_ = heap_alloc((void *)0x14);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cpucom_cam_diag_new((CpucomCamDiagHandler *)(uintptr_t)(iVar1));
  }
  *(int *)(param_1 + 0x20) = iVar1;
  cpucom_cam_diag_init((CpucomCamDiagHandler *)(uintptr_t)(iVar1), 0U);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x13), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x20))));
  pv_alloc_ = heap_alloc((void *)0x10);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cpucom_delegate_diag_new((CpucomDelegateDiagHandler *)(uintptr_t)(iVar1));
  }
  *(int *)(param_1 + 0x24) = iVar1;
  iVar2 = media_root_mgr_get_instance();
  *(uint32_t *)(iVar1 + 8) = *(uint32_t *)(iVar2 + 0x10);
  cpucom_delegate_diag_init((CpucomDelegateDiagHandler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)), 0U);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(4), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x24))));
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(5), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x24))));
  pv_alloc_ = heap_alloc((void *)0x38);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cls_1059ec78_new((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 0x28) = iVar1;
  initialize_object_fields_1042e1f4(iVar1,0);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(9), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x28))));
  pv_alloc_ = heap_alloc((void *)0x10);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cls_105bb69c_new((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 0x2c) = iVar1;
  iVar2 = (int)(uintptr_t)mode_ctrl_subsys_mgr_get_instance();
  if (*(int *)(iVar2 + 8) == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)(iVar2 + 8) + 0xc;
  }
  *(int *)(iVar1 + 8) = iVar2;
  copy_word_from_global_104df702(*(uint32_t *)(param_1 + 0x2c),0);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(2), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x2c))));
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(3), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x2c))));
  pv_alloc_ = heap_alloc((void *)0x18);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cls_105b9e6c_new((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 0x30) = iVar1;
  populate_struct_from_three_getters(iVar1,0);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x18), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x30))));
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x19), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x30))));
  pv_alloc_ = heap_alloc((void *)0x20);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cls_105b9bd0_new((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 0x34) = iVar1;
  initialize_status_struct(iVar1,0);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x20), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x34))));
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0x21), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x34))));
  pv_alloc_ = heap_alloc((void *)0x7c);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    cpucom_sysinfo_diag_new((CpucomSysInfoDiagHandler *)(uintptr_t)(iVar1));
  }
  *(int *)(param_1 + 4) = iVar1;
  *(uint32_t *)(iVar1 + 0x4c) = *(uint32_t *)(param_1 + 0x14);
  *(uint32_t *)(*(int *)(param_1 + 4) + 0x50) = *(uint32_t *)(param_1 + 0x18);
  *(uint32_t *)(*(int *)(param_1 + 4) + 0x54) = *(uint32_t *)(param_1 + 0x1c);
  *(uint32_t *)(*(int *)(param_1 + 4) + 0x5c) = *(uint32_t *)(param_1 + 0x10);
  *(uint32_t *)(*(int *)(param_1 + 4) + 0x58) = *(uint32_t *)(param_1 + 0x30);
  uVar3 = cpucom_sysinfo_diag_init((CpucomSysInfoDiagHandler *)(uintptr_t)(*(uint32_t *)(param_1 + 4)), 0U);
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(0), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 4))));
  settings_dispatcher_register_slot((SettingsDispatcher *)(uintptr_t)((int)(uVar4)), (int)(1), (void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 4))));
  return uVar3;
}

/* @k10d initialize_object_fields_1042e1f4 @ 0x1042e1f4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Populates specific fields of a structure with values retrieved from four unknown global
 *   state functions.
 * summary:
 *   The function writes the value at offset 4 of the return values from
 *   osd_blitter_get_sensor and media_root_mgr_get_instance into offsets 0xc and 0x10 of the
 *   input structure. It calls wait_flg_obj with the address of offset 0x2c and a zero
 *   argument, then writes the value at offset 8 of cpucom_channel_mgr_get_instance's
 *   return value to offset 0x34. It always returns 1. The specific roles of the callees and
 *   the structure are unknown.
 * @end */

uint32_t initialize_object_fields_1042e1f4(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = osd_blitter_get_sensor();
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 4);
  iVar1 = media_root_mgr_get_instance();
  *(uint32_t *)(param_1 + 0x10) = *(uint32_t *)(iVar1 + 4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)(param_1 + 0x2c)), 0);
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 0x34) = *(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d initialize_singleton_object_1042d920 @ 0x1042d920
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Lazily initializes a global object at 0x8001e220 on first call and returns its pointer.
 * summary:
 *   Checks the flag at 0x8001e258; if zero, sets it to 1, calls cls_1059ebd0_new to
 *   construct an object at 0x8001e220, and calls prepend_to_singly_linked_list with
 *   0x8000fc54. Returns the pointer 0x8001e220. The specific subsystem role is not
 *   determinable from the provided callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t initialize_singleton_object_1042d920(void)

{
  if (_DAT_8001e258/*SDRAM*/ == 0) {
    _DAT_8001e258/*SDRAM*/ = 1;
    cls_1059ebd0_new((cls_1059ebd0 *)0x8001e220/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000fc54/*SDRAM*/);
  }
  return 0x8001e220/*SDRAM*/;
}

/* @k10d read_two_values_from_object_1042d8a4 @ 0x1042d8a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * @end */

uint32_t read_two_values_from_object_1042d8a4(int param_1,int *param_2)

{
  int iVar1;
  cls_105a5d5c acStack_14 [3];
  
  cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_14));
  cpucom_batt_get_info((CpucomBattChannel *)(uintptr_t)(*(int *)(param_1 + 0x1c)),acStack_14);
  iVar1 = cpucom_batt_info_get_field((CpucomBattInfo *)(uintptr_t)(acStack_14),8);
  *param_2 = iVar1;
  iVar1 = cpucom_batt_info_get_field((CpucomBattInfo *)(uintptr_t)(acStack_14),9);
  param_2[1] = iVar1;
  cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  return 2;
}

/* @k10d release_ten_pointers @ 0x1042dd92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * @end */

uint32_t release_ten_pointers(cls_1059ebd0 *param_1)

{
  if (param_1->field_0x4 != 0) {
    cpucom_sysinfo_diag_start((CpucomSysInfoDiagHandler *)(uintptr_t)(param_1->field_0x4), 0U);
  }
  if (param_1->field_0x8 != 0) {
    return_1_stub_1042a3c0((uint32_t)(param_1->field_0x8), (uint32_t)(0));
  }
  if (param_1->field_0xc != 0) {
    cpucom_cam_cmd_handler_start((CpucomCamCmdHandler *)(param_1->field_0xc), (uint32_t)(0));
  }
  if (param_1->field_0x10 != 0) {
    return_1_stub_1042bc22((uint32_t)(param_1->field_0x10), (uint32_t)(0));
  }
  if (param_1->field_0x14 != 0) {
    return_1_stub_1042a8e8((uint32_t)(param_1->field_0x14), (uint32_t)(0));
  }
  if (param_1->field_0x18 != 0) {
    return_1_stub_1042b4d8((uint32_t)(param_1->field_0x18), (uint32_t)(0));
  }
  if (param_1->field_0x1c != 0) {
    return_1_stub_10429c74((uint32_t)(param_1->field_0x1c), (uint32_t)(0));
  }
  if (param_1->field_0x20 != 0) {
    cpucom_cam_diag_start((CpucomCamDiagHandler *)(uintptr_t)(param_1->field_0x20), 0U);
  }
  if (param_1->field_0x24 != 0) {
    cpucom_delegate_diag_start((CpucomDelegateDiagHandler *)(uintptr_t)(param_1->field_0x24), 0U);
  }
  if (param_1->field_0x28 != 0) {
    return_1_stub_1042e240((uint32_t)(param_1->field_0x28), (uint32_t)(0));
  }
  if (param_1->field_0x2c != 0) {
    return_1_stub_104df720((uint32_t)(param_1->field_0x2c), (uint32_t)(0));
  }
  return 1;
}

/* @k10d release_virtual_members @ 0x1042de66
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Iterates through 11 object pointers in the struct, calls their virtual slot 2 with
 *   argument 3, and nulls the pointers.
 * summary:
 *   This function acts as a cleanup routine for a structure containing 11 pointers (offsets
 *   0x4 to 0x2c). For each non-null pointer, it calls a function at a specific address
 *   (likely a lock or state-change helper) and then invokes virtual method slot 2 (offset
 *   0xc) on the pointed-to object with an argument of 3. Finally, it sets the pointer in
 *   the struct to null. It is called by the deleting destructor of cls_1059ebd0.
 * @end */

void release_virtual_members(cls_1059ebd0 *param_1)

{
  int *piVar1;
  
  if (param_1->field_0x4 != 0) {
    cpucom_sysinfo_diag_stop((CpucomSysInfoDiagHandler *)0);
    piVar1 = (int *)param_1->field_0x4;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x4 = (uintptr_t)((void *)0x0);
  if (param_1->field_0x8 != 0) {
    empty_stub_1042a3c4((uint32_t)(0));
    piVar1 = (int *)param_1->field_0x8;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x8 = (uintptr_t)((void *)0x0);
  if (param_1->field_0xc != 0) {
    cpucom_cam_cmd_handler_stop((CpucomCamCmdHandler *)(0));
    piVar1 = (int *)param_1->field_0xc;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0xc = (uintptr_t)((void *)0x0);
  if (param_1->field_0x10 != 0) {
    empty_stub_1042bc26((uint32_t)(0));
    piVar1 = (int *)param_1->field_0x10;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x10 = (uintptr_t)((void *)0x0);
  if (param_1->field_0x14 != 0) {
    empty_stub_1042a8ec((uint32_t)(0));
    piVar1 = (int *)param_1->field_0x14;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x14 = (uintptr_t)((void *)0x0);
  if (param_1->field_0x18 != 0) {
    empty_stub_1042b4dc((uint32_t)(0));
    piVar1 = (int *)param_1->field_0x18;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x18 = (uintptr_t)((void *)0x0);
  if (param_1->field_0x1c != 0) {
    empty_stub_10429c78((uint32_t)(0));
    piVar1 = (int *)param_1->field_0x1c;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x1c = (uintptr_t)((void *)0x0);
  if (param_1->field_0x20 != 0) {
    cpucom_cam_diag_stop((CpucomCamDiagHandler *)0);
    piVar1 = (int *)param_1->field_0x20;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x20 = (uintptr_t)((void *)0x0);
  if (param_1->field_0x24 != 0) {
    cpucom_delegate_diag_stop((CpucomDelegateDiagHandler *)0);
    piVar1 = (int *)param_1->field_0x24;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x24 = (uintptr_t)((void *)0x0);
  if (param_1->field_0x28 != 0) {
    empty_stub_1042e244((uint32_t)(0));
    piVar1 = (int *)param_1->field_0x28;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x28 = (uintptr_t)((void *)0x0);
  if (param_1->field_0x2c != 0) {
    empty_stub_104df724((uint32_t)(0));
    piVar1 = (int *)param_1->field_0x2c;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x2c = (uintptr_t)((void *)0x0);
  return;
}

/* @k10d return_1_stub_1042e240 @ 0x1042e240
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 109_settings_context_manager (address-natural: after initialize_object_fields_1042e1f4 0x1042e1f4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1042e240(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}
