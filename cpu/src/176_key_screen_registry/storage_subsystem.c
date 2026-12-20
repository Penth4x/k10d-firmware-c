/* ---------------------------------------------------------------------------
 * storage_subsystem.c — StorageSubsystem (vtable 0x105ab50c, 0x18 bytes, singleton 0x104816ee: owns SdFsLocked, FormatService, DriveMountTable, UsbHostChannel), 7 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "drive_mount_table.h"
#include "format_service.h"
#include "usb_host_channel.h"
#include "sdfs_driver.h"
#include "sdfs_locked.h"
#include "rtc_clock_mgr.h"
#include "storage_subsystem.h"

/* @k10d storage_subsystem_get_instance @ 0x104816ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t storage_subsystem_get_instance(void)

{
  if (iRam80048854 == 0) {
    iRam80048854 = 1;
    storage_subsystem_new((cls_105ab50c *)0x8004883c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010040/*SDRAM*/);
  }
  return 0x8004883c/*SDRAM*/;
}

/* @k10d storage_subsystem_init @ 0x10481720
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t storage_subsystem_init(void *param_1)

{
  struct {
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_18;
  int *piVar1;
  void *pvVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  uint32_t uVar7;
  char cVar8;
  char acStack_1a [2];
  piVar1 = (int *)drive_mount_table_new(0,1);
  *(int **)((int)param_1 + 4) = piVar1;
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  if (0 < iRam105ab504) {
    cVar8 = 'C';
    iVar5 = 0;
    do {
      pvVar2 = (void *)get_or_init_sram_buffer_104277bc();
      iVar3 = read_table_entry_field(pvVar2,*(int *)(iVar5 + 0x105ab504/*ROM*/));
      acStack_1a[1] = 0;
      acStack_1a[0] = cVar8;
      drive_mount_table_register(*(void **)((int)param_1 + 4),iVar3,acStack_1a);
      if (*(int *)((int)param_1 + 4) == 0) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)((int)param_1 + 4) + 4;
      }
      cVar8 = cVar8 + '\x01';
      (((vtbl_entry*)(*(int *)(iVar3 + 8)))[3].fn)
                (iVar3 + 8 + (int)((vtbl_entry*)(*(int *)(iVar3 + 8)))[3].adj,iVar6,0);
      piVar1 = (int *)(iVar5 + 0x105ab508/*ROM*/);
      iVar5 = iVar5 + 4;
    } while (0 < *piVar1);
  }
  uVar4 = (uint32_t)(sdfs_driver_new((SdFsDriver *)(uintptr_t)(0)));
  *(uint32_t *)((int)param_1 + 8) = uVar4;
  iVar5 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  uVar7 = *(uint32_t *)(iVar5 + 4);
  pvVar2 = (void *)get_or_init_sram_buffer_104277bc();
  uVar4 = read_table_entry_field(pvVar2,0xcd);
  sdfs_drive_table_new(&_cfg_18.uStack_18);
  _cfg_18.uStack_18 = *(uint32_t *)((int)param_1 + 4);
  iVar5 = **(int **)((int)param_1 + 8);
  _cfg_18.uStack_14 = uVar7;
  _cfg_18.uStack_10 = uVar4;
  (((vtbl_entry*)(iVar5))[2].fn)
            ((int)*(int **)((int)param_1 + 8) + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_18.uStack_18);
  iVar5 = (uint32_t)(sdfs_locked_new((SdFsLocked *)(uintptr_t)(0)));
  *(int *)((int)param_1 + 0xc) = iVar5;
  *(uint32_t *)(iVar5 + 8) = *(uint32_t *)((int)param_1 + 8);
  iVar5 = **(int **)((int)param_1 + 0xc);
  (((vtbl_entry*)(iVar5))[2].fn)((int)*(int **)((int)param_1 + 0xc) + (int)((vtbl_entry*)(iVar5))[2].adj,0);
  uVar4 = (uint32_t)(format_service_new(0));
  *(uint32_t *)((int)param_1 + 0x10) = uVar4;
  _cfg_18.uStack_c = *(uint32_t *)((int)param_1 + 4);
  iVar5 = **(int **)((int)param_1 + 0x10);
  (((vtbl_entry*)(iVar5))[2].fn)
            ((int)*(int **)((int)param_1 + 0x10) + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_18.uStack_c);
  piVar1 = (int *)usb_host_channel_new(0);
  *(int **)((int)param_1 + 0x14) = piVar1;
  uVar4 = (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  sdfs_drive_table_delete(&_cfg_18.uStack_18,2);
  return uVar4;
}

/* @k10d storage_subsystem_start @ 0x104818d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void storage_subsystem_start(cls_105ab50c *param_1)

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
  iVar1 = *(int *)param_1->field_0x10;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x14;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  return;
}

/* @k10d storage_subsystem_stop @ 0x10481952
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void storage_subsystem_stop(cls_105ab50c *param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *(int *)param_1->field_0x14;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)param_1->field_0x10;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0x10 + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)param_1->field_0xc;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0xc + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)param_1->field_0x8;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x14;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x10;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0xc;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x8;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  return;
}

/* @k10d storage_subsystem_diag @ 0x10481a44
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Empty virtual method that returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It is virtual slot 5 of class
 *   cls_105ab50c (object size 0x18, derives from cls_1059e380). No callees, no memory
 *   accesses, and no observable behavior are present in the pseudocode.
 * @end */
uint32_t storage_subsystem_diag(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d storage_subsystem_new @ 0x10481a46
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105ab50c; returns param_1)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab50c (vtable 0x105ab50c, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105ab50c; returns param_1
 * @end */
cls_1059e380 * storage_subsystem_new(cls_105ab50c *param_1)

{
  if ((param_1 != (cls_105ab50c *)0x0) ||
     (param_1 = (cls_105ab50c *)heap_alloc((void *)0x18), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)param_1);
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105ab50c/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field2_0x8 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field3_0xc = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field4_0x10 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field5_0x14 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d storage_subsystem_delete @ 0x10481a90
 * name: verified (structural evidence: stores vtable 0x105ab50c to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab50c (vtable 0x105ab50c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab50c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void storage_subsystem_delete(cls_105ab50c *param_1,uint param_2)

{
  if (param_1 != (cls_105ab50c *)0x0) {
    *(void **)(&param_1->field_0x0) = (void *)0x105ab50c/*ROM*/;
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
