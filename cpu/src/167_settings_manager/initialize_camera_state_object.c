/* @k10d initialize_camera_state_object @ 0x10478132
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes member objects for a camera state class and configures their
 *   initial parameters.
 * summary:
 *   The function acts as a virtual method (slot 2) for class cls_105aa5b4. It allocates
 *   nine member objects (cls_105aa4f0, cls_105aa40c, cls_105aa498, cls_105aa34c,
 *   cls_105aa39c, cls_105aa3c4, cls_105aa324, cls_105aa374, cls_105aa568) and stores their
 *   pointers in the object's memory layout (offsets 0x04 to 0x24). It then calls virtual
 *   methods on these members to set initial values, including a specific value of 500 for
 *   one member. The specific camera subsystem (AE, AF, etc.) is not identifiable from the
 *   generic class names or the lack of specific hardware register access in this function.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "storage_subsystem.h"
#include "sdfs_locked.h"
#include "settings_core_ops_a.h"
#include "settings_core_ops_b.h"
#include "settings_core_ops_c.h"
#include "settings_core_ops_d.h"

uint32_t initialize_camera_state_object(void *param_1)

{
  struct {
    void * pvStack_4c;
    int iStack_48;
    int iStack_44;
    void * pvStack_40;
    int iStack_3c;
    int iStack_38;
    void * pvStack_34;
    int iStack_30;
    int iStack_2c;
    void * pvStack_28;
    int iStack_24;
    int iStack_20;
    int iStack_1c;
    int iStack_18;
    int iStack_14;
    int iStack_10;
    int iStack_c;
  } _cfg_4c;
  struct {
    void * pvStack_84;
    void * pvStack_80;
    int iStack_7c;
    int iStack_78;
    void * pvStack_74;
    int iStack_70;
    int iStack_6c;
    int iStack_68;
    void * pvStack_64;
    int iStack_60;
    void * pvStack_5c;
    int iStack_58;
    int iStack_54;
    int iStack_50;
  
  uint8_t tail_[4];
} _cfg_84;
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  uint32_t uVar7;
  int *piVar8;
  void *pvVar9;
  iVar5 = storage_subsystem_get_instance();
  pvVar9 = *(void **)(iVar5 + 0xc);
  storage_subsystem_get_instance();
  piVar6 = (int *)get_or_create_ram_object();
  (((vtbl_entry*)(*piVar6))[2].fn)((int)piVar6 + (int)((vtbl_entry*)(*piVar6))[2].adj,0);
  piVar6 = (int *)get_or_create_singleton_10475f06();
  (((vtbl_entry*)(*piVar6))[2].fn)((int)piVar6 + (int)((vtbl_entry*)(*piVar6))[2].adj,0);
  uVar7 = (uint32_t)(cls_105aa4f0_new(0));
  *(uint32_t *)((int)param_1 + 4) = uVar7;
  uVar7 = (uint32_t)(cls_105aa40c_new(0));
  *(uint32_t *)((int)param_1 + 8) = uVar7;
  uVar7 = (uint32_t)(cls_105aa498_new(0));
  *(uint32_t *)((int)param_1 + 0xc) = uVar7;
  piVar6 = (int *)((int)param_1 + 0x10);
  iVar5 = (uint32_t)(cls_105aa34c_new(0));
  *piVar6 = iVar5;
  piVar1 = (int *)((int)param_1 + 0x14);
  iVar5 = (uint32_t)(cls_105aa39c_new(0));
  *piVar1 = iVar5;
  piVar2 = (int *)((int)param_1 + 0x18);
  iVar5 = (uint32_t)(cls_105aa3c4_new(0));
  *piVar2 = iVar5;
  piVar3 = (int *)((int)param_1 + 0x1c);
  iVar5 = (uint32_t)(cls_105aa324_new(0));
  *piVar3 = iVar5;
  piVar4 = (int *)((int)param_1 + 0x20);
  iVar5 = (uint32_t)(cls_105aa374_new(0));
  *piVar4 = iVar5;
  iVar5 = (uint32_t)(cls_105aa568_new(0));
  *(int *)((int)param_1 + 0x24) = iVar5;
  alloc_zeroed_word_10476ee6((void*)(&_cfg_84.pvStack_84));
  piVar8 = *(int **)((int)param_1 + 4);
  iVar5 = *piVar8;
  _cfg_84.pvStack_84 = pvVar9;
  (((vtbl_entry*)(iVar5))[2].fn)((int)piVar8 + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_84.pvStack_84);
  free_if_flag_set_10476f02(&_cfg_84.pvStack_84,2);
  alloc_two_word_pair_1047562e((void*)(&_cfg_84.pvStack_80));
  _cfg_84.pvStack_80 = pvVar9;
  _cfg_84.iStack_7c = sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(pvVar9), 0);
  piVar8 = *(int **)((int)param_1 + 8);
  iVar5 = *piVar8;
  (((vtbl_entry*)(iVar5))[2].fn)((int)piVar8 + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_84.pvStack_80);
  free_if_heap_flag_set_1047564e(&_cfg_84.pvStack_80,2);
  alloc_and_zero_16_bytes_104769e6(&_cfg_84.iStack_78);
  _cfg_84.iStack_6c = *(int *)((int)param_1 + 4);
  _cfg_84.iStack_70 = *(int *)((int)param_1 + 8);
  piVar8 = (int *)((int)param_1 + 0xc);
  _cfg_84.pvStack_74 = pvVar9;
  _cfg_84.iStack_78 = sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(pvVar9), 0);
  iVar5 = *(int *)*piVar8;
  (((vtbl_entry*)(iVar5))[2].fn)(*piVar8 + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_84.iStack_78);
  *(uint16_t *)(*piVar8 + 0x14) = 500;
  free_if_heap_flag_set_10476a0e(&_cfg_84.iStack_78,2);
  alloc_and_zero_struct_104750ba(&_cfg_84.iStack_68);
  _cfg_84.iStack_60 = *piVar8;
  _cfg_84.pvStack_64 = pvVar9;
  _cfg_84.iStack_68 = sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(pvVar9), 0);
  iVar5 = *(int *)*piVar2;
  (((vtbl_entry*)(iVar5))[2].fn)(*piVar2 + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_84.iStack_68);
  free_heap_if_flag_set_104750de(&_cfg_84.iStack_68,2);
  alloc_and_zero_small_block((void*)(&_cfg_84.pvStack_5c));
  _cfg_84.iStack_58 = *piVar8;
  _cfg_84.pvStack_5c = pvVar9;
  _cfg_84.iStack_50 = sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(pvVar9), 0);
  iVar5 = *(int *)*piVar1;
  (((vtbl_entry*)(iVar5))[2].fn)(*piVar1 + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_84.pvStack_5c);
  free_heap_block_if_flagged_10474d1e(&_cfg_84.pvStack_5c,2);
  alloc_and_zero_small_struct_104744d8((void*)(&_cfg_4c.pvStack_4c));
  _cfg_4c.iStack_48 = *piVar8;
  _cfg_4c.pvStack_4c = pvVar9;
  _cfg_4c.iStack_44 = sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(pvVar9), 0);
  iVar5 = *(int *)*piVar6;
  (((vtbl_entry*)(iVar5))[2].fn)(*piVar6 + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_4c.pvStack_4c);
  free_if_flag_set_104744fc(&_cfg_4c.pvStack_4c,2);
  alloc_and_zero_small_struct_10473bc6((void*)(&_cfg_4c.pvStack_40));
  _cfg_4c.iStack_3c = *piVar8;
  _cfg_4c.pvStack_40 = pvVar9;
  _cfg_4c.iStack_38 = sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(pvVar9), 0);
  iVar5 = *(int *)*piVar3;
  (((vtbl_entry*)(iVar5))[2].fn)(*piVar3 + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_4c.pvStack_40);
  free_if_flag_set_10473bea(&_cfg_4c.pvStack_40,2);
  alloc_and_zero_small_struct_10474764((void*)(&_cfg_4c.pvStack_34));
  _cfg_4c.iStack_30 = *piVar8;
  _cfg_4c.pvStack_34 = pvVar9;
  _cfg_4c.iStack_2c = sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(pvVar9), 0);
  iVar5 = *(int *)*piVar4;
  (((vtbl_entry*)(iVar5))[2].fn)(*piVar4 + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_4c.pvStack_34);
  free_if_flag_set_10474788(&_cfg_4c.pvStack_34,2);
  init_zeroed_heap_struct((void*)(&_cfg_4c.pvStack_28));
  _cfg_4c.iStack_24 = *piVar8;
  _cfg_4c.iStack_20 = *piVar2;
  _cfg_4c.iStack_1c = *piVar1;
  _cfg_4c.iStack_18 = *piVar6;
  _cfg_4c.iStack_14 = *piVar3;
  _cfg_4c.iStack_10 = *piVar4;
  _cfg_4c.pvStack_28 = pvVar9;
  _cfg_4c.iStack_c = sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(pvVar9), 0);
  piVar6 = *(int **)((int)param_1 + 0x24);
  iVar5 = *piVar6;
  uVar7 = (((vtbl_entry*)(iVar5))[2].fn)((int)piVar6 + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_4c.pvStack_28);
  free_heap_block_if_flagged_104780e8(&_cfg_4c.pvStack_28,2);
  return uVar7;
}
