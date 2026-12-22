/*
 * SettingsCoreOpsE (72 core settings helpers from 167_, VA 0x104780e8..0x1047a608)
 * Consolidated from 167_settings_manager (72 functions).
 * VA range: 0x104780e8..0x1047a608.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_core_ops_e.h"
#include "runtime_list_ops.h"
#include "storage_subsystem.h"
#include "sdfs_locked.h"
#include "settings_core_ops_a.h"
#include "settings_core_ops_b.h"
#include "settings_core_ops_c.h"
#include "object_base.h"
#include "display_settings_init.h"
#include "camera_model_info.h"
#include "sd_dir_find.h"
#include "sd_file_info.h"
#include "cluster_map.h"
#include "calendar_date.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "settings_pair_mgr.h"
#include "console_uart.h"
#include "settings_core_ops_d.h"
#include "settings_core_ops_f.h"

/* @k10d free_heap_block_if_flagged_104780e8 @ 0x104780e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_block_if_flagged_104780e8(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d get_or_create_sram_object_10478100 @ 0x10478100
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t get_or_create_sram_object_10478100(void)

{
  if (iRam800487d0 == 0) {
    iRam800487d0 = 1;
    cls_105aa5b4_new((cls_105aa5b4 *)0x800487a8/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000ff4c/*SDRAM*/);
  }
  return 0x800487a8/*SDRAM*/;
}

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

/* @k10d invoke_virtual_slot_on_members @ 0x10478502
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_on_members(cls_105aa5b4 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x8;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0xc;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0xc + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x18;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x18 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x10;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x14;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x1c;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x1c + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x20;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x20 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x24;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x24 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  return;
}

/* @k10d invoke_virtual_methods_on_nine_members @ 0x104785e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_methods_on_nine_members(cls_105aa5b4 *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)param_1->field_0x4;
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[4].fn)((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x8;
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[4].fn)((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0xc;
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[4].fn)((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x18;
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[4].fn)((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x10;
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[4].fn)((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x14;
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[4].fn)((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)param_1->field_0x1c;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0x1c + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)param_1->field_0x20;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0x20 + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)param_1->field_0x24;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0x24 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x8;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0xc;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x18;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x10;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  if (param_1->field_0x14 != 0) {
    iVar2 = *(int *)param_1->field_0x14;
    (((vtbl_entry*)(iVar2))[1].fn)
              ((void *)((int)param_1->field_0x14 + (int)*(short *)(iVar2 + 8)),3);
  }
  piVar1 = (int *)param_1->field_0x1c;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x20;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x24;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  return;
}

/* @k10d empty_virtual_slot5_104787ba @ 0x104787ba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Empty virtual method that returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It is virtual slot 5 of class
 *   cls_105aa5b4, which derives from cls_1059e380. No callees are invoked and no memory is
 *   accessed.
 * @end */

__attribute__((noinline, noipa)) uint32_t empty_virtual_slot5_104787ba(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_105aa5b4_new @ 0x104787bc
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105aa5b4; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa5b4 (vtable 0x105aa5b4, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105aa5b4; returns param_1
 * @end */

__attribute__((noinline, noipa)) cls_1059e380 * cls_105aa5b4_new(cls_105aa5b4 *param_1)

{
  if ((param_1 != (cls_105aa5b4 *)0x0) ||
     (param_1 = (cls_105aa5b4 *)heap_alloc((void *)0x28), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)param_1));
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105aa5b4/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field2_0x8 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field3_0xc = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field4_0x10 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field5_0x14 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field6_0x18 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field7_0x1c = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field8_0x20 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field9_0x24 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d cls_105aa5b4_delete @ 0x10478822
 * name: verified (structural evidence: stores vtable 0x105aa5b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa5b4 (vtable 0x105aa5b4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa5b4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa5b4_delete(cls_105aa5b4 *param_1,uint param_2)

{
  if (param_1 != (cls_105aa5b4 *)0x0) {
    *(void **)(&param_1->field_0x0) = (void *)0x105aa5b4/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&param_1->field_0x0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d get_or_init_sram_buffer_10478858 @ 0x10478858
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t get_or_init_sram_buffer_10478858(void)

{
  if (iRam800487d8 == 0) {
    iRam800487d8 = 1;
    alloc_one_byte_if_null_10478a3c(0x800487d4/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000ff60/*SDRAM*/);
  }
  return 0x800487d4/*SDRAM*/;
}

/* @k10d parse_three_digit_ascii_value @ 0x1047888a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t parse_three_digit_ascii_value(uint32_t param_1,byte *param_2,ushort *param_3)

{
  ushort uVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  
  iVar4 = 0;
  do {
    if ((DAT_106220f1[param_2[iVar4]] & 0x20) == 0) {
      return 0;
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 3);
  while( true ) {
    if (7 < iVar4) {
      uVar1 = (*param_2 - 0x30) * 100 + (param_2[1] - 0x30) * 10 + (param_2[2] - 0x30);
      if (param_3 != (ushort *)0x0) {
        *param_3 = uVar1;
      }
      if ((uVar1 < 100) || (uVar3 = 1, 999 < uVar1)) {
        uVar3 = 0;
      }
      return uVar3;
    }
    iVar2 = check_key_state_bit(param_1,param_2[iVar4]);
    if (iVar2 == 0) break;
    iVar4 = iVar4 + 1;
  }
  return 0;
}

/* @k10d check_five_byte_sequence @ 0x1047890e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over 5 bytes from param_2, calling check_key_state_bit with each byte and
 *   param_1, returning 0 on first failure or 1 if all succeed.
 * summary:
 *   The function loops up to 5 times, reading a byte from the memory pointed to by param_2
 *   at each index. It calls check_key_state_bit with param_1 and the current byte. If
 *   check_key_state_bit returns 0, the function immediately returns 0. If the loop
 *   completes without failure, it returns 1. The specific role of check_key_state_bit is
 *   unknown, so the camera subsystem context cannot be determined.
 * @end */

uint32_t check_five_byte_sequence(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = check_key_state_bit(param_1,*(uint8_t *)(param_2 + iVar2));
    if (iVar1 == 0) {
      return 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 5);
  return 1;
}

/* @k10d validate_iso_code_string @ 0x10478936
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates a 4-8 char ISO code string and extracts the numeric ISO value into param_3.
 * summary:
 *   Checks the first 4 characters of param_2 against a lookup table via
 *   check_key_state_bit, then verifies characters 4-7 against a bitmask table at
 *   DAT_106220f1. If a '.' is found at index 8, it parses the following digits as a 4-digit
 *   number (e.g., 100, 200, 400) and stores it in *param_3 if valid (1-9999). Returns 1 on
 *   success, 0 on failure.
 * @end */

uint32_t validate_iso_code_string(uint32_t param_1,void *param_2,ushort *param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = check_key_state_bit(param_1,*(uint8_t *)((int)param_2 + iVar3));
    if (iVar2 == 0) {
      return 0;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 4);
  for (; iVar3 < 8; iVar3 = iVar3 + 1) {
    if ((DAT_106220f1[*(byte *)((int)param_2 + iVar3)] & 0x20) == 0) {
      return 0;
    }
  }
  if (*(char *)((int)param_2 + iVar3) == '.') {
    do {
      iVar3 = iVar3 + 1;
      if (0xb < iVar3) {
        uVar1 = (*(byte *)((int)param_2 + 4) - 0x30) * 1000 +
                (*(byte *)((int)param_2 + 5) - 0x30) * 100 +
                (*(byte *)((int)param_2 + 6) - 0x30) * 10 + (*(byte *)((int)param_2 + 7) - 0x30);
        if (param_3 != (ushort *)0x0) {
          *param_3 = uVar1;
        }
        if ((uVar1 != 0) && (uVar1 < 10000)) {
          return 1;
        }
        return 0;
      }
      iVar2 = check_key_state_bit(param_1,*(uint8_t *)((int)param_2 + iVar3));
    } while (iVar2 != 0);
  }
  return 0;
}

/* @k10d check_four_bytes_match @ 0x104789ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over four bytes of param_2, calling a helper on each, and returns 0 on the
 *   first non-zero result or 1 if all four succeed.
 * summary:
 *   The function loops four times, indexing into the memory pointed to by param_2. For each
 *   byte, it calls check_key_state_bit with param_1 and the current byte. If the callee
 *   returns 0, the function immediately returns 0. If the loop completes without the callee
 *   returning 0, the function returns 1. The specific role of check_key_state_bit is
 *   unknown, so the operation is described mechanically as a sequential check of four
 *   bytes.
 * @end */

uint32_t check_four_bytes_match(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = check_key_state_bit(param_1,*(uint8_t *)(param_2 + iVar2));
    if (iVar1 == 0) {
      return 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  return 1;
}

/* @k10d check_key_state_bit @ 0x10478a12
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns 1 if a specific bit in a byte of a key-state array is set, with a special case
 *   for index 0x5f.
 * summary:
 *   The function reads a byte from the array at DAT_106220f1 using param_2 as an index. It
 *   checks bit 5 (0x20) and bit 7 (0x80) of that byte. It returns 1 if bit 5 is set, or if
 *   bit 7 is set, or if the index is 0x5f. Otherwise it returns 0. No callees are present.
 * @end */

__attribute__((noinline, noipa)) uint32_t check_key_state_bit(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  if ((DAT_106220f1[param_2] & 0x20) == 0) {
    uVar1 = 1;
    if (((DAT_106220f1[param_2] & 0x80) == 0) && (param_2 != 0x5f)) {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d alloc_one_byte_if_null_10478a3c @ 0x10478a3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void alloc_one_byte_if_null_10478a3c(int param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_heap_if_flag_set_10478a50 @ 0x10478a50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_if_flag_set_10478a50(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d FUN_10478a68 @ 0x10478a68
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 167_settings_manager (address-natural: after free_heap_if_flag_set_10478a50 0x10478a50)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint FUN_10478a68(uint param_1,uint param_2)

{
  if (param_2 <= param_1) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d cls_105aa5ec_new @ 0x10478a70
 * name: verified (structural evidence: heap_alloc(0xea54) when NULL; stores vtable 0x105aa5ec; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa5ec (vtable 0x105aa5ec, 0xea54 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xea54) when NULL; stores vtable 0x105aa5ec; returns param_1
 * @end */

uint32_t * cls_105aa5ec_new(uint32_t *param_1)

{
  uint32_t uVar1;
  uint8_t uStack_9;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xea54), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa5ec/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[0x3a91] = 0;
    *(uint8_t *)(param_1 + 0x3a92) = 1;
    param_1[0x3a93] = 0;
    param_1[0x3a94] = 0;
    camera_model_info_new((int)&uStack_9);
    uVar1 = (uintptr_t)(camera_model_info_get_exif_model((uint32_t)(&uStack_9)));
    param_1[4] = uVar1;
    fill_byte_array(param_1 + 8,0,0xea24);
    uVar1 = get_or_init_singleton_10530978();
    param_1[0x3a94] = uVar1;
    camera_model_info_delete(&uStack_9,2);
  }
  return param_1;
}

/* @k10d cls_105aa5ec_delete @ 0x10478b24
 * name: verified (structural evidence: stores vtable 0x105aa5ec to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa5ec (vtable 0x105aa5ec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa5ec to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa5ec_delete(cls_105aa5ec *param_1, uint param_2)

{
  if (param_1 != (cls_105aa5ec *)0x0) {
    param_1->field_0x0 = 0x105aa5ec/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d set_object_fields_and_notify @ 0x10478b5a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores two values from param_2 into param_1 at offsets 0x14 and 4, then calls two
 *   helper functions with the updated object.
 * summary:
 *   The function writes the first 4 bytes of param_2 to offset 0x14 of param_1 and the
 *   second pointer (param_2[1]) to offset 4. It then invokes
 *   allocate_and_concatenate_strings and build_concatenated_string_buffer, passing param_1
 *   and the newly set pointer at offset 4. The specific roles of the helpers and the object
 *   structure are not determinable from the provided context.
 * @end */

void set_object_fields_and_notify(void *param_1,uint32_t *param_2)

{
  char *pcVar1;
  
  *(uint32_t *)((int)param_1 + 0x14) = *param_2;
  pcVar1 = (char *)param_2[1];
  *(char **)((int)param_1 + 4) = pcVar1;
  allocate_and_concatenate_strings(param_1,pcVar1);
  build_concatenated_string_buffer(param_1,*(char **)((int)param_1 + 4));
  return;
}

/* @k10d call_subroutine_and_return_one_10478b88 @ 0x10478b88
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t call_subroutine_and_return_one_10478b88(int param_1)

{
  clear_struct_fields_and_subblock(param_1);
  return 1;
}

/* @k10d release_two_object_refs_10478b92 @ 0x10478b92
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the two pointers stored at offsets 8 and 12 of the object.
 * summary:
 *   The function dereferences the integer pointers at param_1+8 and param_1+0xc and passes
 *   each to heap_free_2. It is virtual slot 4 of cls_105aa5ec. The callee's role is
 *   unknown, so the operation is described mechanically as invoking a helper on two member
 *   pointers.
 * @end */

void release_two_object_refs_10478b92(int param_1)

{
  heap_free_2(*(void **)(param_1 + 8));
  heap_free_2(*(void **)(param_1 + 0xc));
  return;
}

/* @k10d check_division_result_within_limit @ 0x10478bb6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes a value via a helper and checks if a related value is within a limit derived
 *   from that value.
 * summary:
 *   Calls sd_dir_find_new to initialize a local array. Calls
 *   sdfs_locked_get_free_space with fields from param_1 and the local array, storing the result
 *   in iVar1. If iVar1 is non-zero, it checks if uStack_c is less than or equal to 150000
 *   divided by the first element of the local array plus 1. Returns 1 if the condition
 *   holds, 0 otherwise. Calls sd_dir_find_delete before returning.
 * @end */

__attribute__((noinline, noipa)) uint32_t check_division_result_within_limit(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint auStack_14[2];
    uint uStack_c;
  } frame_;
  sd_dir_find_new((SdDirFind *)frame_.auStack_14);
  iVar1 = sdfs_locked_get_free_space((SdFsLocked *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint32_t *)(param_1 + 4), frame_.auStack_14);
  uVar2 = 0;
  if ((iVar1 != 0) && (uVar2 = 1, frame_.uStack_c <= 150000 / frame_.auStack_14[0] + 1)) {
    uVar2 = 0;
  }
  sd_dir_find_delete((SdDirFind *)frame_.auStack_14,2);
  return uVar2;
}

/* @k10d FUN_10478c52 @ 0x10478c52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 167_settings_manager (address-natural: after check_division_result_within_limit 0x10478bb6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t FUN_10478c52(int param_1)

{
  return *(uint32_t *)(param_1 + 0xea44);
}

/* @k10d FUN_10478c5a @ 0x10478c5a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 167_settings_manager (address-natural: after check_division_result_within_limit 0x10478bb6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) bool FUN_10478c5a(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0xea4c);
  do {
    if (iVar1 == 0) {
LAB_10478c86:
      return iVar1 != 0;
    }
    param_2 = param_2 + -1;
    if (param_2 == 0) {
      if (iVar1 != 0) {
        iVar2 = 0x3c;
        do {
          iVar2 = iVar2 + -4;
          *(uint32_t *)(iVar2 + param_3) = *(uint32_t *)(iVar2 + iVar1);
        } while (iVar2 != 0);
      }
      goto LAB_10478c86;
    }
    iVar1 = *(int *)(iVar1 + 0x38);
  } while( true );
}

/* @k10d FUN_10478c90 @ 0x10478c90
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 167_settings_manager (address-natural: after check_division_result_within_limit 0x10478bb6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) int FUN_10478c90(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  for (iVar2 = *(int *)(param_1 + 0xea4c); iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x38)) {
    iVar1 = (uint)*(ushort *)(iVar2 + 4) + iVar1;
  }
  return iVar1;
}

/* @k10d write_data_to_stream_object @ 0x10478cb0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a buffer to a stream object via virtual calls, gated by a size check.
 * summary:
 *   The function calls clear_struct_fields_and_subblock, then constructs a temporary object
 *   (cls_105ab468). It calls sdfs_locked_stat with fields from param_1 and
 *   the temporary object. If the result is non-zero and a size field (uStack_1c) is less
 *   than 150000, it performs a sequence of virtual calls on the object at param_1+0x14
 *   (slots 5, 7, and 6) to process data, passing a pointer to a local variable. Finally, it
 *   calls parse_eeprom_calibration_data and cleans up the temporary object. The pattern
 *   suggests writing or committing data to a stream or file-like interface.
 * @end */

__attribute__((noinline, noipa)) uint32_t write_data_to_stream_object(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  struct {   /* stock frame layout: SP-0x2c .. SP-0x8 (0x24 bytes) */
    cls_105ab468 cStack_2c;  /* +0x00 */
    uint32_t uStack_c;  /* +0x20 */
  } _cfg_2c;
  
  uVar2 = 0;
  clear_struct_fields_and_subblock(param_1);
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_2c.cStack_2c));
  iVar1 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 0x14)), *(void **)(param_1 + 0xc), &_cfg_2c.cStack_2c);
  if ((iVar1 != 0) && (_cfg_2c.cStack_2c.field_0x10 < 150000)) {
    _cfg_2c.uStack_c = 0;
    iVar1 = **(int **)(param_1 + 0x14);
    iVar1 = (((vtbl_entry*)(iVar1))[5].fn)
                      ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar1))[5].adj,
                       *(uint32_t *)(param_1 + 0xc),1,&_cfg_2c.uStack_c);
    if (iVar1 != 0) {
      iVar1 = **(int **)(param_1 + 0x14);
      iVar1 = (((vtbl_entry*)(iVar1))[7].fn)
                        ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar1))[7].adj,_cfg_2c.uStack_c,
                         *(uint32_t *)(param_1 + 0x18),_cfg_2c.cStack_2c.field_0x10);
      if (iVar1 != 0) {
        iVar1 = parse_eeprom_calibration_data(param_1,(char *)(*(uint32_t *)(param_1 + 0x18)));
        if (iVar1 == 0) {
          clear_struct_fields_and_subblock(param_1);
        }
        else {
          uVar2 = 1;
        }
      }
      iVar1 = **(int **)(param_1 + 0x14);
      (((vtbl_entry*)(iVar1))[6].fn)
                ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar1))[6].adj,_cfg_2c.uStack_c);
    }
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_2c.cStack_2c), 2);
  return uVar2;
}

/* @k10d dispatch_on_short_flag @ 0x10478d78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t dispatch_on_short_flag(uint32_t param_1,short *param_2)

{
  uint32_t uVar1;
  
  if (*param_2 == 0) {
    uVar1 = check_and_init_object_field((uint32_t)param_1,(uint)param_2);
  }
  else {
    uVar1 = initialize_sensor_readout_state((uint32_t)param_1,(uint16_t *)(uint32_t)param_2);
  }
  return uVar1;
}

/* @k10d FUN_10478d98 @ 0x10478d98
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 74 bytes)
 * unit: 167_settings_manager (address-natural: after dispatch_on_short_flag 0x10478d78)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10478d98(int param_1,ushort *param_2)

{
  ushort *puVar1;
  ushort uVar2;
  
  *param_2 = 0;
  *(uint8_t *)(param_2 + 1) = 0;
  puVar1 = *(ushort **)(param_1 + 0xea4c);
  if (puVar1 != (ushort *)0x0) {
    do {
      if ((*puVar1 == param_2[0x2c]) && (puVar1[1] == param_2[0x2d])) {
        uVar2 = puVar1[2];
        if (99 < uVar2) {
          uVar2 = 0;
        }
        *param_2 = uVar2;
        *(uint8_t *)(param_2 + 1) = *(uint8_t *)(puVar1 + 3);
        return;
      }
      puVar1 = *(ushort **)(puVar1 + 0x1c);
    } while (puVar1 != (ushort *)0x0);
  }
  return;
}

/* @k10d clear_struct_fields_and_subblock @ 0x10478de2
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes two 4-byte fields at offsets 0xea44/0xea4c and clears a 0xea24-byte sub-block at
 *   offset 0x20.
 * summary:
 *   The function writes 0 to two 32-bit fields at param_1+0xea44 and param_1+0xea4c, then
 *   calls fill_byte_array with (param_1+0x20, 0, 0xea24), which appears to zero or
 *   initialize a large sub-structure. No camera-specific MMIO or subsystem behavior is
 *   visible in the pseudocode or callees.
 * @end */

__attribute__((noinline, noipa)) void clear_struct_fields_and_subblock(int param_1)

{
  *(uint32_t *)(param_1 + 0xea44) = 0;
  *(uint32_t *)(param_1 + 0xea4c) = 0;
  fill_byte_array((char *)(param_1 + 0x20),0,0xea24);
  return;
}

/* @k10d dispatch_state_based_on_flag_10478e08 @ 0x10478e08
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a byte flag at offset 0xea48 and dispatches to one of three helper functions
 *   based on its value and subsequent return codes.
 * summary:
 *   The function reads a byte at param_1 + 0xea48. If it is zero, it returns 1. Otherwise,
 *   it reads a 32-bit value at param_1 + 0x18 and calls build_exif_string_from_list. If
 *   that returns 0, it calls check_and_cleanup_on_success and returns 1. If
 *   build_exif_string_from_list returns non-zero, it calls
 *   dispatch_virtual_method_sequence_10478f3a; if that also returns non-zero, it calls
 *   write_data_to_stream_object and returns its result. The specific subsystem is not
 *   identifiable from the provided callees or brief.
 * @end */

__attribute__((noinline, noipa)) uint32_t dispatch_state_based_on_flag_10478e08(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  uVar2 = 0;
  if (*(char *)(param_1 + 0xea48) == '\0') {
    uVar2 = 1;
  }
  else {
    uVar3 = *(uint32_t *)(param_1 + 0x18);
    iVar1 = build_exif_string_from_list((int)(param_1),(char *)(uVar3));
    if (iVar1 == 0) {
      check_and_cleanup_on_success(param_1);
      uVar2 = 1;
    }
    else {
      iVar1 = dispatch_virtual_method_sequence_10478f3a((int)(param_1),(char *)(uVar3));
      if (iVar1 != 0) {
        uVar2 = write_data_to_stream_object(param_1);
      }
    }
  }
  return uVar2;
}

/* @k10d FUN_10478e4c @ 0x10478e4c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 167_settings_manager (address-natural: after dispatch_state_based_on_flag_10478e08 0x10478e08)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) void FUN_10478e4c(int param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x18) = param_2;
  *(uint32_t *)(param_1 + 0x1c) = param_3;
  return;
}

/* @k10d FUN_10478e56 @ 0x10478e56
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_10478e4c 0x10478e4c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10478e56(int param_1)

{
  return param_1 + 0x20;
}

/* @k10d remove_list_entries_below_threshold @ 0x10478e5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void remove_list_entries_below_threshold(int param_1,int *param_2)

{
  uint uVar1;
  ushort *puVar2;
  ushort *puVar3;
  
  uVar1 = cluster_map_find_first((ClusterMap *)(uintptr_t)(param_2));
  uVar1 = uVar1 & 0xffff;
  puVar3 = *(ushort **)(param_1 + 0xea4c);
  while (puVar3 != (ushort *)0x0) {
    if (*puVar3 < uVar1) {
      puVar2 = *(ushort **)(puVar3 + 0x1c);
      forward_two_struct_fields(param_1,puVar3);
      puVar3 = puVar2;
    }
    else if (*puVar3 == uVar1) {
      puVar3 = *(ushort **)(puVar3 + 0x1c);
    }
    else {
      uVar1 = cluster_map_find_next((ClusterMap *)(uintptr_t)(param_2), uVar1);
      uVar1 = uVar1 & 0xffff;
    }
  }
  return;
}

/* @k10d remove_list_node_by_key @ 0x10478ebc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void remove_list_node_by_key(int param_1,int param_2,int *param_3)

{
  ushort uVar1;
  uint uVar2;
  ushort *puVar3;
  ushort *puVar4;
  
  uVar2 = cluster_map_find_first((ClusterMap *)(uintptr_t)(param_3));
  uVar2 = uVar2 & 0xffff;
  puVar3 = *(ushort **)(param_1 + 0xea4c);
  if (puVar3 != (ushort *)0x0) {
    uVar1 = *puVar3;
    while ((int)(uint)uVar1 <= param_2) {
      if (((int)(uint)uVar1 < param_2) || (puVar3[1] == uVar2)) {
        puVar3 = *(ushort **)(puVar3 + 0x1c);
      }
      else if (puVar3[1] < uVar2) {
        puVar4 = *(ushort **)(puVar3 + 0x1c);
        forward_two_struct_fields(param_1,puVar3);
        puVar3 = puVar4;
      }
      else {
        uVar2 = cluster_map_find_next((ClusterMap *)(uintptr_t)(param_3), uVar2);
        uVar2 = uVar2 & 0xffff;
      }
      if (puVar3 == (ushort *)0x0) {
        return;
      }
      uVar1 = *puVar3;
    }
  }
  return;
}

/* @k10d dispatch_virtual_method_sequence_10478f3a @ 0x10478f3a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a sequence of virtual methods on an object pointer stored in a struct, passing
 *   a string parameter and a computed offset.
 * summary:
 *   The function accesses a pointer at offset 0x14 of param_1 and calls two helper
 *   functions (sdfs_locked_remove, sdfs_locked_mkdir) with fields
 *   from param_1. It then performs a virtual call via the vtable at offset 0x2c. If
 *   successful, it calculates a this-adjustment from offset 0x40, calls count_string_bytes
 *   on param_2, and performs another virtual call via offset 0x44. Finally, it calls a
 *   third virtual method via offset 0x34 and returns the result of the second virtual call,
 *   or calls check_and_cleanup_on_success and returns 0 on failure.
 * @end */

__attribute__((noinline, noipa)) int dispatch_virtual_method_sequence_10478f3a(int param_1,char *param_2)

{
  short sVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint32_t uStack_c;
  
  uStack_c = 0;
  sdfs_locked_remove((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 0x14)), *(void **)(param_1 + 0xc));
  sdfs_locked_mkdir((SdFsLocked *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint32_t *)(param_1 + 8));
  iVar4 = **(int **)(param_1 + 0x14);
  iVar4 = (((vtbl_entry*)(iVar4))[5].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar4))[5].adj,
                     *(uint32_t *)(param_1 + 0xc),0,&uStack_c);
  if (iVar4 != 0) {
    piVar3 = *(int **)(param_1 + 0x14);
    iVar2 = *piVar3;
    sVar1 = *(short *)(iVar2 + 0x40);
    iVar4 = count_string_bytes(param_2);
    iVar4 = (((vtbl_entry*)(iVar2))[8].fn)((int)piVar3 + (int)sVar1,uStack_c,param_2,iVar4);
    iVar2 = **(int **)(param_1 + 0x14);
    (((vtbl_entry*)(iVar2))[6].fn)
              ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar2))[6].adj,uStack_c);
    if (iVar4 != 0) {
      return iVar4;
    }
  }
  check_and_cleanup_on_success(param_1);
  return 0;
}

/* @k10d check_and_cleanup_on_success @ 0x10478fe6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a check function with two object fields and, if it returns non-zero, calls two
 *   cleanup functions before returning true.
 * summary:
 *   The function reads two pointers from offsets 0x14 and 0xc of the object in param_1 and
 *   passes them to sdfs_locked_remove. If the result is non-zero, it calls
 *   sdfs_locked_rmdir with the pointer at 0x14 and the value at 0x8, then
 *   calls clear_struct_fields_and_subblock with the object pointer. It returns true if the
 *   initial check succeeded, false otherwise. The specific roles of the callees are
 *   unknown, so the operation is described mechanically as a conditional check-and-cleanup
 *   pattern.
 * @end */

__attribute__((noinline, noipa)) bool check_and_cleanup_on_success(int param_1)

{
  int iVar1;
  
  iVar1 = sdfs_locked_remove((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 0x14)), *(void **)(param_1 + 0xc));
  if (iVar1 != 0) {
    sdfs_locked_rmdir((SdFsLocked *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint32_t *)(param_1 + 8));
    clear_struct_fields_and_subblock(param_1);
  }
  return iVar1 != 0;
}

/* @k10d parse_eeprom_calibration_data @ 0x10479020
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads and validates calibration parameters from an EEPROM-like data source into a
 *   structured array.
 * summary:
 *   The function iterates through a data buffer (param_2), using count_string_bytes and
 *   compare_byte_arrays to read specific fields (likely via I2C/SPI or memory-mapped
 *   registers). It validates ASCII digits (0x30-0x39) and bit flags (0x20) in the data,
 *   converts three-digit values to integers, and stores them in an array at param_1 + 0x20.
 *   It also calls parse_three_digit_numeric_fields and insert_node_into_sorted_list to
 *   process or apply the parsed data. The loop continues until a maximum offset (0xea24) is
 *   reached or an error occurs, storing the count of valid entries in param_1 + 0xea44.
 * @end */

__attribute__((noinline, noipa)) uint32_t parse_eeprom_calibration_data(int param_1,void *param_2)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  uint8_t uVar5;
  void *pvVar4;
  char *pcVar6;
  short *psVar7;
  int iVar8;
  int iStack_28;
  int iStack_1c;
  void *pvStack_4;
  
  pvStack_4 = param_2;
  iVar2 = count_string_bytes(pcRam80014864);
  iVar2 = compare_byte_arrays(pvStack_4,pcRam80014864,iVar2);
  if (iVar2 == 0) {
    pvVar3 = (void *)advance_pointer_past_crlf(param_1,(int *)&pvStack_4);
    iVar2 = count_string_bytes(pcRam8000ff78);
    iVar2 = compare_byte_arrays(pvVar3,pcRam8000ff78,iVar2);
    if (iVar2 == 0) {
      pvVar3 = (void *)advance_pointer_past_crlf(param_1,(int *)&pvStack_4);
      iVar2 = count_string_bytes(pcRam8000ff7c);
      iVar2 = compare_byte_arrays(pvVar3,pcRam8000ff7c,iVar2);
      if (iVar2 == 0) {
        iVar2 = count_string_bytes(pcRam8000ff7c);
        pvVar3 = (void *)((int)pvStack_4 + iVar2);
        pcVar6 = *(char **)(param_1 + 0x10);
        pvStack_4 = pvVar3;
        iVar2 = count_string_bytes(pcVar6);
        iVar2 = compare_byte_arrays(pvStack_4,pcVar6,iVar2);
        if (iVar2 == 0) {
          iVar2 = count_string_bytes(pcVar6);
          pvVar3 = (void *)(iVar2 + (int)pvVar3);
          pvStack_4 = pvVar3;
          iVar2 = count_string_bytes(pcRam8000ff80);
          iVar2 = compare_byte_arrays(pvStack_4,pcRam8000ff80,iVar2);
          if (iVar2 == 0) {
            iVar2 = count_string_bytes(pcRam8000ff80);
            pvStack_4 = (void *)(iVar2 + (int)pvVar3);
            pvVar3 = (void *)advance_pointer_past_crlf(param_1,(int *)&pvStack_4);
            iVar2 = count_string_bytes(pcRam8000ff84);
            iVar2 = compare_byte_arrays(pvVar3,pcRam8000ff84,iVar2);
            if (iVar2 == 0) {
              iStack_1c = 0;
              iStack_28 = 0;
              do {
                pvVar3 = (void *)advance_pointer_past_crlf(param_1,(int *)&pvStack_4);
                iVar2 = count_string_bytes(pcRam8000ff74);
                iVar2 = compare_byte_arrays(pvVar3,pcRam8000ff74,iVar2);
                if (iVar2 != 0) break;
                pvVar3 = (void *)advance_pointer_past_crlf(param_1,(int *)&pvStack_4);
                iVar2 = count_string_bytes(pcRam8000ff88);
                iVar2 = compare_byte_arrays(pvVar3,pcRam8000ff88,iVar2);
                if (iVar2 != 0) {
                  return 0;
                }
                pvVar3 = (void *)advance_pointer_past_crlf(param_1,(int *)&pvStack_4);
                iVar2 = count_string_bytes(pcRam8000ff8c);
                iVar2 = compare_byte_arrays(pvVar3,pcRam8000ff8c,iVar2);
                if (iVar2 != 0) {
                  return 0;
                }
                pvVar3 = (void *)advance_pointer_past_crlf(param_1,(int *)&pvStack_4);
                iVar2 = count_string_bytes(pcRam8000ff90);
                iVar2 = compare_byte_arrays(pvVar3,pcRam8000ff90,iVar2);
                if (iVar2 != 0) {
                  return 0;
                }
                if ((DAT_106220f1[*(byte *)((int)pvStack_4 + 8)] & 0x20) == 0) {
                  return 0;
                }
                if ((DAT_106220f1[*(byte *)((int)pvStack_4 + 9)] & 0x20) == 0) {
                  return 0;
                }
                if ((DAT_106220f1[*(byte *)((int)pvStack_4 + 10)] & 0x20) == 0) {
                  return 0;
                }
                psVar7 = (short *)(param_1 + 0x20 + iStack_28);
                psVar7[2] = (*(byte *)((int)pvStack_4 + 8) - 0x30) * 100 +
                            (*(byte *)((int)pvStack_4 + 9) - 0x30) * 10 +
                            (*(byte *)((int)pvStack_4 + 10) - 0x30);
                pvVar3 = (void *)advance_pointer_past_crlf(param_1,(int *)&pvStack_4);
                iVar2 = count_string_bytes(pcRam8000ff94);
                iVar2 = compare_byte_arrays(pvVar3,pcRam8000ff94,iVar2);
                if (iVar2 != 0) {
                  return 0;
                }
                uVar5 = iterate_string_table_entries((uint32_t)(*(uint32_t *)(param_1 + 0xea50)),(char *)((int)pvStack_4 + 8));
                *(uint8_t *)((int)psVar7 + 7) = uVar5;
                iVar2 = FUN_105309be
                                  (*(uint32_t *)(param_1 + 0xea50),
                                   *(uint8_t *)((int)psVar7 + 7));
                if (iVar2 == 0) {
                  return 0;
                }
                pvVar3 = (void *)advance_pointer_past_crlf(param_1,(int *)&pvStack_4);
                iVar2 = count_string_bytes(pcRam8000ff98);
                iVar2 = compare_byte_arrays(pvVar3,pcRam8000ff98,iVar2);
                if (iVar2 != 0) {
                  return 0;
                }
                iVar2 = parse_three_digit_numeric_fields(param_1,(int)pvStack_4,psVar7,psVar7 + 1);
                if (iVar2 != 0) {
                  FUN_1054534e((int)(psVar7 + 4), (int)pvStack_4 + 10, (int)(0x1d));
                  *(uint8_t *)((int)psVar7 + 0x25) = 0;
                  insert_node_into_sorted_list(param_1,psVar7);
                }
                pvVar3 = pvStack_4;
                *(uint8_t *)(psVar7 + 3) = 0;
                pvVar4 = (void *)advance_pointer_past_crlf(param_1,(int *)&pvStack_4);
                iVar2 = count_string_bytes(pcRam8000ffa0);
                iVar2 = compare_byte_arrays(pvVar4,pcRam8000ffa0,iVar2);
                pvVar4 = pvStack_4;
                if (iVar2 == 0) {
                  pvVar3 = (void *)((int)pvStack_4 + 0x13);
                  iVar2 = count_string_bytes(pcRam8000ffa4);
                  iVar2 = compare_byte_arrays(pvVar3,pcRam8000ffa4,iVar2);
                  if (iVar2 != 0) {
                    return 0;
                  }
                  iVar1 = param_1 + 0x20 + iStack_28;
                  iVar2 = 10;
                  do {
                    iVar8 = iVar2 + -1;
                    *(uint8_t *)(iVar8 + iVar1 + 0x27) = *(uint8_t *)((int)pvVar4 + iVar2 + 8)
                    ;
                    iVar2 = iVar8;
                  } while (iVar8 != 0);
                  *(uint8_t *)(iVar1 + 0x31) = 0;
                  *(uint8_t *)(iVar1 + 6) = 1;
                  pvVar3 = pvStack_4;
                }
                pvStack_4 = pvVar3;
                psVar7 = (short *)(param_1 + 0x20 + iStack_28);
                if ((*psVar7 != 0) && (psVar7[1] != 0)) {
                  iStack_1c = iStack_1c + 1;
                  iStack_28 = iStack_28 + 0x3c;
                }
              } while (iStack_28 < 0xea24);
              *(int *)(param_1 + 0xea44) = iStack_1c;
              return 1;
            }
          }
        }
      }
    }
  }
  return 0;
}

/* @k10d advance_pointer_past_crlf @ 0x10479440
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Advances a string pointer past the next CRLF sequence or NUL terminator, updating the
 *   pointer in place.
 * summary:
 *   The function takes a pointer to a string pointer (param_2) and scans the string for a
 *   carriage return followed by a line feed. It stops at the first CRLF pair, a NUL
 *   terminator, or after 79 characters. It then updates the original pointer to point just
 *   past the CRLF (or to the NUL) and returns the new pointer value. No camera-specific
 *   subsystems are indicated by the code or callees.
 * @end */

__attribute__((noinline, noipa)) int advance_pointer_past_crlf(uint32_t param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar3 = *param_2;
  for (iVar2 = 1; (*(char *)(iVar3 + iVar1) != '\r' || (*(char *)(iVar3 + iVar2) != '\n'));
      iVar2 = iVar2 + 1) {
    if ((0x4f < iVar1) || (*(char *)(iVar3 + iVar1) == '\0')) goto LAB_1047946a;
    iVar1 = iVar1 + 1;
  }
  iVar1 = iVar1 + 2;
LAB_1047946a:
  *param_2 = iVar3 + iVar1;
  return iVar3 + iVar1;
}

/* @k10d parse_three_digit_numeric_fields @ 0x10479470
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two numeric values from ASCII digit fields in a buffer using a lookup table
 *   for digit validation.
 * summary:
 *   The function reads bytes at offsets 0x12-0x14 and 0x1f-0x22 from the buffer pointed to
 *   by param_2. It uses the table at DAT_106220f1 to verify each byte is a valid ASCII
 *   digit (bit 0x20 set) before converting them to integers. The first value is a 3-digit
 *   number stored in *param_3, and the second is a 4-digit number stored in *param_4. It
 *   returns 1 if both values are non-zero, otherwise 0.
 * @end */

__attribute__((noinline, noipa)) uint32_t parse_three_digit_numeric_fields(uint32_t param_1,int param_2,short *param_3,short *param_4)

{
  uint32_t uVar1;
  
  *param_3 = 0;
  *param_4 = 0;
  if ((((DAT_106220f1[*(byte *)(param_2 + 0x12)] & 0x20) != 0) &&
      ((DAT_106220f1[*(byte *)(param_2 + 0x13)] & 0x20) != 0)) &&
     ((DAT_106220f1[*(byte *)(param_2 + 0x14)] & 0x20) != 0)) {
    *param_3 = (*(byte *)(param_2 + 0x12) - 0x30) * 100 + (*(byte *)(param_2 + 0x13) - 0x30) * 10 +
               (*(byte *)(param_2 + 0x14) - 0x30);
  }
  if ((((DAT_106220f1[*(byte *)(param_2 + 0x1f)] & 0x20) != 0) &&
      ((DAT_106220f1[*(byte *)(param_2 + 0x20)] & 0x20) != 0)) &&
     (((DAT_106220f1[*(byte *)(param_2 + 0x21)] & 0x20) != 0 &&
      ((DAT_106220f1[*(byte *)(param_2 + 0x22)] & 0x20) != 0)))) {
    *param_4 = (*(byte *)(param_2 + 0x1f) - 0x30) * 1000 + (*(byte *)(param_2 + 0x20) - 0x30) * 100
               + (*(byte *)(param_2 + 0x21) - 0x30) * 10 + (*(byte *)(param_2 + 0x22) - 0x30);
  }
  uVar1 = 0;
  if ((*param_3 != 0) && (*param_4 != 0)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d build_exif_string_from_list @ 0x10479546
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10479756) overlaps instruction at (ram,0x10479754)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) bool build_exif_string_from_list(int param_1,char *param_2)

{
  struct {   /* stock frame layout: SP-0x68 .. SP-0x14 (0x54 bytes; acStack_68[8] + cStack_60.. + timestamp tail) */
    char acStack_68[8];
    char cStack_60;
    char cStack_5f;
    char cStack_5e;
    uint8_t uStack_5d;
    uint8_t tail_[72];
  } _cfg_68;
  char cVar1;
  char *pcVar2;
  int iVar3;
  uint8_t *puVar4;
  uint8_t auStack_b4 [16];
  int iStack_84;
  char *pcStack_14;
  uint16_t auStack_10 [4];
  
  puVar4 = auStack_b4;
  cVar1 = *pcRam80014864;
  pcStack_14 = param_2;
  pcVar2 = pcRam80014864;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *pcStack_14 = cVar1;
    pcStack_14 = pcStack_14 + 1;
    cVar1 = *pcVar2;
  }
  *pcStack_14 = '\0';
  pcVar2 = (char *)0x105aa5e4/*ROM*/;
  cVar1 = cRam105aa5e4;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *pcStack_14 = cVar1;
    pcStack_14 = pcStack_14 + 1;
    cVar1 = *pcVar2;
  }
  *pcStack_14 = '\0';
  cVar1 = *pcRam8000ff78;
  pcVar2 = pcRam8000ff78;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *pcStack_14 = cVar1;
    pcStack_14 = pcStack_14 + 1;
    cVar1 = *pcVar2;
  }
  *pcStack_14 = '\0';
  pcVar2 = (char *)0x105aa5e4/*ROM*/;
  cVar1 = cRam105aa5e4;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *pcStack_14 = cVar1;
    pcStack_14 = pcStack_14 + 1;
    cVar1 = *pcVar2;
  }
  *pcStack_14 = '\0';
  cVar1 = *pcRam8000ff7c;
  pcVar2 = pcRam8000ff7c;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *pcStack_14 = cVar1;
    pcStack_14 = pcStack_14 + 1;
    cVar1 = *pcVar2;
  }
  *pcStack_14 = '\0';
  pcVar2 = *(char **)(param_1 + 0x10);
  cVar1 = *pcVar2;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *pcStack_14 = cVar1;
    pcStack_14 = pcStack_14 + 1;
    cVar1 = *pcVar2;
  }
  *pcStack_14 = '\0';
  cVar1 = *pcRam8000ff80;
  pcVar2 = pcRam8000ff80;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *pcStack_14 = cVar1;
    pcStack_14 = pcStack_14 + 1;
    cVar1 = *pcVar2;
  }
  *pcStack_14 = '\0';
  pcVar2 = (char *)0x105aa5e4/*ROM*/;
  cVar1 = cRam105aa5e4;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *pcStack_14 = cVar1;
    pcStack_14 = pcStack_14 + 1;
    cVar1 = *pcVar2;
  }
  *pcStack_14 = '\0';
  copy_null_terminated_string((void *)(_cfg_68.acStack_68),(void *)(pvRam8000ff84));
  copy_string_to_buffer((char *)(_cfg_68.acStack_68),(void *)(pvRam8000ffa8));
  puVar4[3] = 0;
  puVar4[7] = 0;
  puVar4[0xb] = 0;
  puVar4[0xf] = 0;
  calendar_date_new(auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar4[3],puVar4[7],puVar4[0xb],puVar4[0xf]);
  iVar3 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar3 + 4)), auStack_10);
  puVar4[3] = 0;
  puVar4[7] = 0x3a;
  format_ordered_numeric_fields(param_1,&_cfg_68.cStack_60,auStack_10,0,puVar4[3],puVar4[7]);
  pcVar2 = _cfg_68.acStack_68;
  cVar1 = _cfg_68.acStack_68[0];
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *pcStack_14 = cVar1;
    pcStack_14 = pcStack_14 + 1;
    cVar1 = *pcVar2;
  }
  *pcStack_14 = '\0';
  pcVar2 = (char *)0x105aa5e4/*ROM*/;
  cVar1 = cRam105aa5e4;
  while (cVar1 != '\0') {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *pcStack_14 = cVar1;
    pcStack_14 = pcStack_14 + 1;
    cVar1 = *pcVar2;
  }
  *pcStack_14 = '\0';
  iStack_84 = 1;
  pcVar2 = pcRam8000ff74;
  for (iVar3 = *(int *)(param_1 + 0xea4c); pcRam8000ff74 = pcVar2, iVar3 != 0;
      iVar3 = *(int *)(iVar3 + 0x38)) {
    cVar1 = *pcVar2;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    pcVar2 = (char *)0x105aa5e4/*ROM*/;
    cVar1 = cRam105aa5e4;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    copy_null_terminated_string((void *)(_cfg_68.acStack_68),(void *)(pvRam8000ff88));
    _cfg_68.uStack_5d = 0;
    _cfg_68.cStack_60 = (char)(iStack_84 / 100) + '0';
    _cfg_68.cStack_5f = (char)((iStack_84 % 100) / 10) + '0';
    pcVar2 = _cfg_68.acStack_68;
    _cfg_68.cStack_5e = (char)iStack_84 + (char)(iStack_84 / 10) * -10 + '0';
    cVar1 = _cfg_68.acStack_68[0];
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    pcVar2 = (char *)0x105aa5e4/*ROM*/;
    cVar1 = cRam105aa5e4;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    cVar1 = *pcRam8000ff8c;
    pcVar2 = pcRam8000ff8c;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    pcVar2 = (char *)0x105aa5e4/*ROM*/;
    cVar1 = cRam105aa5e4;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    copy_null_terminated_string((void *)(_cfg_68.acStack_68),(void *)(pvRam8000ff90));
    _cfg_68.cStack_60 = '0';
    _cfg_68.cStack_5f = (char)(((uint)*(ushort *)(iVar3 + 4) % 100) / 10) + '0';
    _cfg_68.cStack_5e = (char)*(ushort *)(iVar3 + 4) + (char)(*(ushort *)(iVar3 + 4) / 10) * -10 + '0';
    pcVar2 = _cfg_68.acStack_68;
    _cfg_68.uStack_5d = 0;
    cVar1 = _cfg_68.acStack_68[0];
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    pcVar2 = (char *)0x105aa5e4/*ROM*/;
    cVar1 = cRam105aa5e4;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    cVar1 = *pcRam8000ff94;
    pcVar2 = pcRam8000ff94;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    pcVar2 = (char *)FUN_105309aa((uint32_t)(*(uint32_t *)(param_1 + 0xea50)), (int)*(uint8_t *)(iVar3 + 7));
    cVar1 = *pcVar2;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    pcVar2 = (char *)0x105aa5e4/*ROM*/;
    cVar1 = cRam105aa5e4;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    cVar1 = *pcRam8000ff98;
    pcVar2 = pcRam8000ff98;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    pcVar2 = (char *)(iVar3 + 8);
    cVar1 = *pcVar2;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    cVar1 = *pcRam8000ff9c;
    pcVar2 = pcRam8000ff9c;
    while (cVar1 != '\0') {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    pcVar2 = (char *)0x105aa5e4/*ROM*/;
    cVar1 = cRam105aa5e4;
    while (cVar1 != '\0') {
      pcVar2 = pcVar2 + 1;
      *pcStack_14 = cVar1;
      pcStack_14 = pcStack_14 + 1;
      cVar1 = *pcVar2;
    }
    *pcStack_14 = '\0';
    if (*(char *)(iVar3 + 6) == '\x01') {
      cVar1 = *pcRam8000ffa0;
      pcVar2 = pcRam8000ffa0;
      while (cVar1 != '\0') {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
        *pcStack_14 = cVar1;
        pcStack_14 = pcStack_14 + 1;
        cVar1 = *pcVar2;
      }
      *pcStack_14 = '\0';
      pcVar2 = (char *)(iVar3 + 0x27);
      cVar1 = *pcVar2;
      while (cVar1 != '\0') {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
        *pcStack_14 = cVar1;
        pcStack_14 = pcStack_14 + 1;
        cVar1 = *pcVar2;
      }
      *pcStack_14 = '\0';
      cVar1 = *pcRam8000ffa4;
      pcVar2 = pcRam8000ffa4;
      while (cVar1 != '\0') {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
        *pcStack_14 = cVar1;
        pcStack_14 = pcStack_14 + 1;
        cVar1 = *pcVar2;
      }
      *pcStack_14 = '\0';
      pcVar2 = (char *)0x105aa5e4/*ROM*/;
      cVar1 = cRam105aa5e4;
      while (cVar1 != '\0') {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
        *pcStack_14 = cVar1;
        pcStack_14 = pcStack_14 + 1;
        cVar1 = *pcVar2;
      }
      *pcStack_14 = '\0';
    }
    iStack_84 = iStack_84 + 1;
    pcVar2 = pcRam8000ff74;
  }
  calendar_date_delete(auStack_10,2);
  return iStack_84 != 1;
}

/* @k10d allocate_and_concatenate_strings @ 0x10479cc2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool allocate_and_concatenate_strings(void *param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  
  iVar1 = count_string_bytes(param_2);
  iVar2 = count_string_bytes(pcRam80014860);
  pvVar3 = (void *)heap_alloc_2(iVar2 + iVar1 + 3);
  *(void **)((int)param_1 + 8) = pvVar3;
  if (pvVar3 != 0) {
    copy_null_terminated_string(pvVar3,param_2);
    copy_string_to_buffer(*(char **)((int)param_1 + 8),(void *)0x105aa6bc/*ROM*/);
    copy_string_to_buffer(*(char **)((int)param_1 + 8),pcRam80014860);
  }
  return *(int *)((int)param_1 + 8) != 0;
}

/* @k10d build_concatenated_string_buffer @ 0x10479d38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool build_concatenated_string_buffer(void *param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  
  iVar1 = count_string_bytes(param_2);
  iVar2 = count_string_bytes(pcRam80014860);
  iVar3 = count_string_bytes(pcRam8001485c);
  pvVar4 = (void *)heap_alloc_2(iVar3 + iVar2 + iVar1 + 4);
  *(void **)((int)param_1 + 0xc) = pvVar4;
  if (pvVar4 != 0) {
    copy_null_terminated_string(pvVar4,param_2);
    copy_string_to_buffer(*(char **)((int)param_1 + 0xc),(void *)0x105aa6c0/*ROM*/);
    copy_string_to_buffer(*(char **)((int)param_1 + 0xc),pcRam80014860);
    copy_string_to_buffer(*(char **)((int)param_1 + 0xc),(void *)0x105aa6c4/*ROM*/);
    copy_string_to_buffer(*(char **)((int)param_1 + 0xc),pcRam8001485c);
  }
  return *(int *)((int)param_1 + 0xc) != 0;
}

/* @k10d check_and_init_object_field @ 0x10479de8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves an object, checks a flag at offset 2, and if set, initializes a field in
 *   param_1 and calls a setup routine.
 * summary:
 *   Calls find_matching_entry_in_table to get a pointer. If the pointer is non-null and the
 *   short at offset 2 is non-zero, it sets byte at param_1+0xea48 to 1, clears the short at
 *   offset 4 of the retrieved object, and calls forward_two_struct_fields with both
 *   pointers. Returns true if the retrieved pointer was non-null.
 * @end */

__attribute__((noinline, noipa)) bool check_and_init_object_field(int param_1, uint32_t param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)find_matching_entry_in_table((int)(param_1)/* B-3: stock r4 = param_1 */,param_2);
  if ((pvVar1 != 0) && (*(short *)((int)pvVar1 + 2) != 0)) {
    *(uint8_t *)(param_1 + 0xea48) = 1;
    *(uint16_t *)((int)pvVar1 + 4) = 0;
    forward_two_struct_fields(param_1,pvVar1);
  }
  return pvVar1 != 0;
}

/* @k10d initialize_sensor_readout_state @ 0x10479e20
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a sensor readout state structure by copying parameters and calling setup
 *   routines.
 * summary:
 *   The function calls find_matching_entry_in_table to obtain a state pointer. If valid, it
 *   sets a flag at param_1+0xea48 and populates the state structure with values from
 *   param_2. It calls build_default_path_string, set_status_byte_from_flags, and
 *   insert_node_into_sorted_list to configure the state, and conditionally calls
 *   format_ordered_numeric_fields if a specific byte in param_2 is non-zero. The role is
 *   inferred from the context of sensor/AFE readout initialization in a DSLR firmware, but
 *   the specific subsystem is not explicitly confirmed by the callees.
 * @end */

__attribute__((noinline, noipa)) bool initialize_sensor_readout_state(int param_1,uint16_t *param_2)

{
  char cVar1;
  uint16_t *puVar2;
  uint8_t *puVar3;
  uint8_t auStack_18 [8];
  
  puVar3 = auStack_18;
  puVar2 = (uint16_t *)find_matching_entry_in_table((uint32_t)param_1, (uint32_t)param_2);
  if (puVar2 != (uint16_t *)0x0) {
    *(uint8_t *)(param_1 + 0xea48) = 1;
    if (puVar2[1] == 0) {
      *puVar2 = param_2[0x2c];
      puVar2[1] = param_2[0x2d];
      build_default_path_string(param_1,puVar2,param_2);
      set_status_byte_from_flags(param_1,puVar2,param_2);
      insert_node_into_sorted_list(param_1,puVar2);
    }
    puVar2[2] = *param_2;
    cVar1 = *(char *)(param_2 + 1);
    *(char *)(puVar2 + 3) = cVar1;
    if (cVar1 != '\0') {
      puVar3[3] = *(uint8_t *)((int)param_2 + 3);
      puVar3[7] = 0x2f;
      format_ordered_numeric_fields(param_1,(char *)((int)puVar2 + 0x27),param_2 + 0x2f,1,puVar3[3],puVar3[7]);
    }
  }
  return puVar2 != (uint16_t *)0x0;
}

/* @k10d build_default_path_string @ 0x10479ea2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a string in param_2 by copying a source string and appending the literal
 *   suffix "/../".
 * summary:
 *   The function calls copy_null_terminated_string to copy a string from param_3+4 into a
 *   local buffer. It then initializes a local buffer with the characters '/', '/', '/', and
 *   null. It writes the literal sequence '.', '.', '/', and null into param_2+8. Finally,
 *   it calls copy_string_to_buffer to concatenate the local buffer into the destination
 *   string at param_2+8. The net effect is appending "/../" to the string located at
 *   param_2.
 * @end */

__attribute__((noinline, noipa)) void build_default_path_string(uint32_t param_1,void *param_2,void *param_3)

{
  struct {   /* stock frame layout: SP-0x58 .. SP-0x08 (0x50-byte path buffer) */
    uint8_t auStack_58[2];
    uint8_t uStack_56;
    uint8_t auStack_55[4];
    uint8_t uStack_51;
    uint8_t pad_50[8];
    uint8_t uStack_48;
    uint8_t pad_47[12];
    uint8_t uStack_3b;
    uint8_t tail_[50];
  } _cfg_58;
  
  copy_null_terminated_string(_cfg_58.auStack_58,(char *)((int)param_3 + 4));
  _cfg_58.uStack_48 = 0x2f;
  _cfg_58.uStack_51 = 0x2f;
  _cfg_58.uStack_56 = 0x2f;
  _cfg_58.uStack_3b = 0;
  *(uint8_t *)((int)param_2 + 8) = 0x2e;
  *(uint8_t *)((int)param_2 + 9) = 0x2e;
  *(uint8_t *)((int)param_2 + 10) = 0x2f;
  *(uint8_t *)((int)param_2 + 0xb) = 0;
  copy_string_to_buffer((char *)((int)param_2 + 8),_cfg_58.auStack_55);
  return;
}

/* @k10d set_status_byte_from_flags @ 0x10479ef4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void set_status_byte_from_flags(uint32_t param_1,void *param_2,void *param_3)

{
  uint8_t uVar1;
  
  if (*(short *)((int)param_3 + 0x5c) == 1) {
    if (*(int *)((int)param_3 + 0x54) == 0) {
      uVar1 = 0;
      goto LAB_10479f18;
    }
  }
  else {
    if (*(short *)((int)param_3 + 0x5c) != 2) {
      uVar1 = 7;
      goto LAB_10479f18;
    }
    uVar1 = 2;
    if (*(int *)((int)param_3 + 0x54) == 0) goto LAB_10479f18;
  }
  uVar1 = 7;
LAB_10479f18:
  *(uint8_t *)((int)param_2 + 7) = uVar1;
  return;
}

/* @k10d format_ordered_numeric_fields @ 0x10479f1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void format_ordered_numeric_fields(uint32_t param_1,char *param_2,void *param_3,int param_4,char param_5,
                 char param_6)

{
  uint32_t uVar1;
  uint8_t uVar2;
  uint8_t uVar3;
  int iVar4;
  
  uVar1 = read_first_word_1045c66c(param_3);
  uVar2 = read_byte_at_offset_two(param_3);
  uVar3 = read_byte_at_offset_three(param_3);
  if (param_5 == '\0') {
    format_integer_as_four_digits_1047a05a(param_1,param_2,uVar1);
    write_two_digit_decimal(param_1,param_2 + 5,uVar2);
    write_two_digit_decimal(param_1,param_2 + 8,uVar3);
    param_2[4] = param_6;
    iVar4 = 7;
  }
  else if (param_5 == '\x01') {
    write_two_digit_decimal(param_1,param_2,uVar2);
    write_two_digit_decimal(param_1,param_2 + 3,uVar3);
    format_integer_as_four_digits_1047a05a(param_1,param_2 + 6,uVar1);
    param_2[2] = param_6;
    iVar4 = 5;
  }
  else {
    if (param_5 != '\x02') goto LAB_10479fd6;
    write_two_digit_decimal(param_1,param_2,uVar3);
    write_two_digit_decimal(param_1,param_2 + 3,uVar2);
    format_integer_as_four_digits_1047a05a(param_1,param_2 + 6,uVar1);
    param_2[2] = param_6;
    iVar4 = 5;
  }
  param_2[iVar4] = param_6;
LAB_10479fd6:
  if (param_4 == 0) {
    read_byte_at_offset_5(param_3);
    read_byte_at_offset_six(param_3);
    read_byte_at_offset_seven(param_3);
    uVar2 = read_byte_at_offset_5(param_3);
    write_two_digit_decimal(param_1,param_2 + 0xb,uVar2);
    uVar2 = read_byte_at_offset_six(param_3);
    write_two_digit_decimal(param_1,param_2 + 0xe,uVar2);
    uVar2 = read_byte_at_offset_seven(param_3);
    write_two_digit_decimal(param_1,param_2 + 0x11,uVar2);
    param_2[10] = param_6;
    param_2[0xd] = param_6;
    param_2[0x10] = param_6;
    iVar4 = 0x13;
  }
  else {
    iVar4 = 10;
  }
  param_2[iVar4] = '\0';
  return;
}

/* @k10d format_integer_as_four_digits_1047a05a @ 0x1047a05a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit integer into a 4-byte buffer as ASCII decimal digits without a null
 *   terminator.
 * summary:
 *   The function decomposes param_3 into thousands, hundreds, tens, and ones places using
 *   integer division and modulo arithmetic. Each digit is converted to its ASCII character
 *   by adding '0' and stored sequentially into the buffer pointed to by param_2. No null
 *   terminator is written, and no other side effects or callees are present.
 * @end */

__attribute__((noinline, noipa)) void format_integer_as_four_digits_1047a05a(uint32_t param_1,char *param_2,int param_3)

{
  *param_2 = (char)(param_3 / 1000) + '0';
  param_2[1] = (char)((param_3 % 1000) / 100) + '0';
  param_2[2] = (char)((param_3 % 100) / 10) + '0';
  param_2[3] = (char)param_3 + (char)(param_3 / 10) * -10 + '0';
  return;
}

/* @k10d write_two_digit_decimal @ 0x1047a218
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 0-99 integer as two ASCII digits into a char buffer.
 * summary:
 *   Takes an integer param_3, computes the tens digit via integer division by 10, and
 *   stores the tens and ones digits as ASCII characters ('0' offset) into param_2[0] and
 *   param_2[1]. No callees are invoked. The caller format_ordered_numeric_fields likely
 *   uses this to format a small numeric value for display or logging.
 * @end */

__attribute__((noinline, noipa)) void write_two_digit_decimal(uint32_t param_1,char *param_2,int param_3)

{
  char cVar1;
  
  cVar1 = (char)(param_3 / 10);
  *param_2 = cVar1 + '0';
  param_2[1] = (char)param_3 + cVar1 * -10 + '0';
  return;
}

/* @k10d find_matching_entry_in_table @ 0x1047a280
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int find_matching_entry_in_table(int param_1,int param_2)

{
  int iVar1;
  short *psVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = 0;
  do {
    psVar2 = (short *)(param_1 + 0x20 + iVar1);
    if (((*psVar2 == *(short *)(param_2 + 0x58)) && (psVar2[1] == *(short *)(param_2 + 0x5a))) ||
       (psVar2[1] == 0)) break;
    iVar1 = iVar1 + 0x3c;
    iVar3 = iVar3 + 1;
  } while (iVar1 < 0xea24);
  iVar1 = 0;
  if (iVar3 != 999) {
    iVar1 = param_1 + 0x20 + iVar3 * 0x3c;
  }
  return iVar1;
}

/* @k10d insert_node_into_sorted_list @ 0x1047a2d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1047a306) overlaps instruction at (ram,0x1047a304)
    */

__attribute__((noinline, noipa)) void insert_node_into_sorted_list(int param_1,ushort *param_2)

{
  ushort *puVar1;
  ushort *puVar2;
  ushort *puVar3;
  
  puVar3 = *(ushort **)(param_1 + 0xea4c);
  if (puVar3 == (ushort *)0x0) {
    puVar2 = (ushort *)0x0;
  }
  else {
    if (puVar3 == (ushort *)0x0) {
      return;
    }
    do {
      if ((*param_2 < *puVar3) || ((*param_2 == *puVar3 && (param_2[1] < puVar3[1])))) {
        link_list_node(param_1,*(void **)(puVar3 + 0x1a),param_2);
        puVar2 = param_2;
        param_2 = puVar3;
        break;
      }
      puVar1 = puVar3 + 0x1c;
      puVar2 = puVar3;
      puVar3 = *(ushort **)puVar1;
    } while (*(ushort **)puVar1 != (ushort *)0x0);
  }
  link_list_node(param_1,puVar2,param_2);
  return;
}

/* @k10d forward_two_struct_fields @ 0x1047a332
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes two pointers from offsets 0x34 and 0x38 of param_2 to a helper along with
 *   param_1.
 * summary:
 *   This function is a thin wrapper that extracts two void pointers from a structure
 *   pointed to by param_2 (at offsets 0x34 and 0x38) and forwards them, along with param_1,
 *   to link_list_node. It performs no other operations or side effects. The specific role
 *   of the data or the helper is not determinable from the provided pseudocode and unknown
 *   callee name.
 * @end */

__attribute__((noinline, noipa)) void forward_two_struct_fields(int param_1,void *param_2)

{
  link_list_node(param_1,*(void **)((int)param_2 + 0x34),*(void **)((int)param_2 + 0x38));
  return;
}

/* @k10d link_list_node @ 0x1047a344
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void link_list_node(int param_1,void *param_2,void *param_3)

{
  if (param_2 == 0) {
    *(void **)(param_1 + 0xea4c) = param_3;
    if (param_3 != 0) {
      *(uint32_t *)((int)param_3 + 0x34) = 0;
    }
  }
  else {
    *(void **)((int)param_2 + 0x38) = param_3;
    if (param_3 != 0) {
      *(void **)((int)param_3 + 0x34) = param_2;
    }
  }
  return;
}

/* @k10d iterate_linked_list_and_call_helper @ 0x1047a368
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Walks a singly-linked list of 16-bit pairs and calls a helper for each node.
 * summary:
 *   Reads a head pointer from offset 0xea4c of the object in param_1. It iterates through
 *   nodes linked via a next pointer at offset 0x1c, passing the node's first two 16-bit
 *   fields and an incrementing counter to console_printf along with a fixed address
 *   0x105aa6cc. The function terminates when the next pointer is null.
 * @end */

void iterate_linked_list_and_call_helper(int param_1)

{
  ushort *puVar1;
  void *pvVar2;
  
  pvVar2 = (void *)0x0;
  for (puVar1 = *(ushort **)(param_1 + 0xea4c); puVar1 != (ushort *)0x0;
      puVar1 = *(ushort **)(puVar1 + 0x1c)) {
    console_printf((void *)0x105aa6cc/*ROM*/,pvVar2,(void *)(uint)*puVar1,(void *)(uint)puVar1[1]);
    pvVar2 = (void *)((int)pvVar2 + 1);
  }
  return;
}

/* @k10d send_string_in_chunks @ 0x1047a3a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void send_string_in_chunks(uint32_t param_1,char *param_2,void *param_3,void *param_4)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  
  iVar2 = count_string_bytes(param_2);
  pvVar3 = (void *)heap_alloc_2(0xc9);
  for (; iVar2 != 0; iVar2 = iVar2 - iVar4) {
    iVar4 = FUN_10478a68((uint)(200), (uint)(iVar2));
    iVar1 = iVar4;
    while (iVar1 != 0) {
      iVar1 = iVar1 + -1;
      *(char *)(iVar1 + (int)pvVar3) = param_2[iVar1];
    }
    *(uint8_t *)((int)pvVar3 + iVar4) = 0;
    console_printf((void *)0x105aa6e4/*ROM*/,pvVar3,param_3,param_4);
    param_2 = param_2 + iVar4;
  }
  heap_free_2((void *)pvVar3);
  return;
}

/* @k10d alloc_two_word_pair_1047a414 @ 0x1047a414
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates an 8-byte heap block and zero-initializes both 32-bit words, or uses the
 *   provided pointer if non-NULL.
 * summary:
 *   If param_1 is NULL, calls heap_alloc(8) to obtain an 8-byte block. If the pointer is
 *   valid (either input or newly allocated), writes 0 to the first and second 32-bit words.
 *   Returns void, but the allocated pointer is not returned to the caller, so the caller
 *   must already hold a reference or this is a helper that only initializes an existing
 *   structure.
 * @end */

void alloc_two_word_pair_1047a414(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
  }
  return;
}

/* @k10d free_if_flag_set_1047a434 @ 0x1047a434
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_if_flag_set_1047a434(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d alloc_and_init_0x68_struct @ 0x1047a44c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint16_t * alloc_and_init_0x68_struct(uint16_t *param_1)

{
  uint8_t *puVar1;
  uint8_t *puVar2;
  uint8_t auStack_1c [16];
  
  puVar1 = auStack_1c;
  puVar2 = auStack_1c;
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0x68), puVar2 = puVar1, param_1 != (uint16_t *)0x0)) {
    *param_1 = 0;
    *(uint8_t *)(param_1 + 1) = 0;
    *(uint8_t *)((int)param_1 + 3) = 0;
    *(uint32_t *)(param_1 + 0x2a) = 0xffffffff;
    param_1[0x2c] = 0;
    param_1[0x2d] = 0;
    param_1[0x2e] = 0;
    puVar2[3] = 0;
    puVar2[7] = 0;
    puVar2[0xb] = 0;
    puVar2[0xf] = 0;
    calendar_date_new(param_1 + 0x2f,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar2[3],puVar2[7],puVar2[0xb],puVar2[0xf])
    ;
    *(uint8_t *)(param_1 + 2) = 0;
  }
  return param_1;
}

/* @k10d free_object_if_flag_set_1047a4c0 @ 0x1047a4c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1047a4c0(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (calendar_date_delete((void *)((int)param_1 + 0x5e),2), (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105aa6e8_new @ 0x1047a4f0
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aa6e8; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa6e8 (vtable 0x105aa6e8, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aa6e8; returns param_1
 * @end */

uint32_t * cls_105aa6e8_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa6e8/*ROM*/;
    param_1[1] = 0;
  }
  return param_1;
}

/* @k10d cls_105aa6e8_delete @ 0x1047a52a
 * name: verified (structural evidence: stores vtable 0x105aa6e8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa6e8 (vtable 0x105aa6e8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa6e8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa6e8_delete(cls_105aa6e8 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa6e8 *)0x0) {
    param_1->field_0x0 = 0x105aa6e8/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d set_object_field_at_offset_4_1047a560 @ 0x1047a560
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes the value from param_2 into the 4-byte field at offset 4 of the object pointed
 *   to by param_1.
 * summary:
 *   This is virtual slot 2 of class cls_105aa6e8. It performs a single 32-bit store from
 *   the second argument into the first argument's memory at offset 4, then returns 1. No
 *   other side effects or callees are present.
 * @end */

uint32_t set_object_field_at_offset_4_1047a560(void *param_1,uint32_t *param_2)

{
  *(uint32_t *)((int)param_1 + 4) = *param_2;
  return 1;
}

/* @k10d return_true_stub_1047a56a @ 0x1047a56a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_105aa6e8 that simply returns 1.
 *   It has no callees and performs no side effects. The specific camera subsystem role
 *   cannot be determined from the code alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t return_true_stub_1047a56a(void)

{
  return 1;
}

/* @k10d empty_stub_1047a56e @ 0x1047a56e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 167_settings_manager (address-natural: after return_true_stub_1047a56a 0x1047a56a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_1047a56e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_helper_with_second_field_1047a570 @ 0x1047a570
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte value at offset 4 of the object pointed to by param_1 and passes it to
 *   a helper function.
 * summary:
 *   This function acts as a thin wrapper or accessor. It dereferences the pointer in
 *   param_1, extracts the 32-bit value at offset +4, and passes it as the sole argument to
 *   check_division_result_within_limit. The return value of
 *   check_division_result_within_limit is returned directly to the caller. Without
 *   knowledge of check_division_result_within_limit's behavior, the specific subsystem role
 *   cannot be determined.
 * @end */

uint32_t call_helper_with_second_field_1047a570(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = check_division_result_within_limit(*(uint32_t *)(param_1 + 4));
  return uVar1;
}

/* @k10d call_function_with_second_field_1047a582 @ 0x1047a582
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void call_function_with_second_field_1047a582(int param_1)

{
  FUN_10478c52((int)(*(uint32_t *)(param_1 + 4)));
  return;
}

/* @k10d call_function_with_offset_arg_1047a594 @ 0x1047a594
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void call_function_with_offset_arg_1047a594(int param_1,int param_2,int param_3)

{
  FUN_10478c5a((int)(*(uint32_t *)(param_1 + 4)), param_2, param_3);
  return;
}

/* @k10d call_function_with_second_field_1047a5a6 @ 0x1047a5a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void call_function_with_second_field_1047a5a6(int param_1)

{
  FUN_10478c90((int)(*(uint32_t *)(param_1 + 4)));
  return;
}

/* @k10d allocate_and_init_buffer_1047a5b8 @ 0x1047a5b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a buffer via a helper, initializes it with a size parameter, and registers it
 *   with a second helper.
 * summary:
 *   Calls allocate_200k_heap_block to obtain a pointer or handle. If non-zero, it invokes a
 *   function at 0x10478e4c with the value at param_1+4, the handle, and the constant
 *   0x32000 (204800). It then calls write_data_to_stream_object with the value at param_1+4
 *   and passes the original param_1 and the handle to release_heap_block_1047a6ec. Returns
 *   the result of write_data_to_stream_object or 0.
 * @end */

uint32_t allocate_and_init_buffer_1047a5b8(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = allocate_200k_heap_block();
  if (iVar1 != 0) {
    FUN_10478e4c((int)(*(uint32_t *)(param_1 + 4)), (uint32_t)(iVar1), (uint32_t)(0x32000));
    uVar2 = write_data_to_stream_object(*(uint32_t *)(param_1 + 4));
    release_heap_block_1047a6ec(param_1,(void *)iVar1);
  }
  return uVar2;
}

/* @k10d call_helper_with_second_field_1047a5f6 @ 0x1047a5f6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the integer at offset 4 of the object pointed to by param_1 to
 *   clear_struct_fields_and_subblock.
 * summary:
 *   The function dereferences param_1, reads the 32-bit value at offset +4, and forwards it
 *   as the sole argument to clear_struct_fields_and_subblock. No other operations, side
 *   effects, or state modifications are visible in the pseudocode. The caller is
 *   dispatch_state_transition_1047bfb0.
 * @end */

void call_helper_with_second_field_1047a5f6(int param_1)

{
  clear_struct_fields_and_subblock(*(int *)(param_1 + 4));
  return;
}

/* @k10d call_helper_with_second_field_1047a608 @ 0x1047a608
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at offset 4 of the object pointed to by param_1 to
 *   dispatch_on_short_flag and returns its result.
 * summary:
 *   This is a one-line wrapper that dereferences param_1, reads the word at offset +4, and
 *   forwards it as the sole argument to dispatch_on_short_flag. The return value of the
 *   callee is returned directly to the caller. No other side effects or globals are
 *   touched.
 * @end */

uint32_t call_helper_with_second_field_1047a608(int param_1,short *r5_in)

{
  uint32_t uVar1;
  
  uVar1 = dispatch_on_short_flag(*(uint32_t *)(param_1 + 4),r5_in);
  return uVar1;
}

