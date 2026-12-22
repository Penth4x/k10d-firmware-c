/* ---------------------------------------------------------------------------
 * storage_subsystem.c — StorageSubsystem (vtable 0x105ab50c, 0x18 bytes, singleton 0x104816ee: owns SdFsLocked, FormatService, DriveMountTable, UsbHostChannel), 7 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "drive_mount_table.h"
#include "format_service.h"
#include "usb_host_channel.h"
#include "sdfs_driver.h"
#include "sdfs_locked.h"
#include "rtc_clock_mgr.h"
#include "storage_subsystem.h"
#include "service_registry.h"

/* @k10d storage_subsystem_get_instance @ 0x104816ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t storage_subsystem_get_instance(void)

{
  if (iRam80048854 == 0) {
    iRam80048854 = 1;
    storage_subsystem_new((StorageSubsystem *)0x8004883c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010040/*SDRAM*/);
  }
  return 0x8004883c/*SDRAM*/;
}

/* @k10d storage_subsystem_init @ 0x10481720
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t storage_subsystem_init(StorageSubsystem *self)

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
  piVar1 = (int *)drive_mount_table_new((DriveMountTable *)0x0, 1);
  self->mount_table = (void *)piVar1;
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  if (0 < iRam105ab504) {
    cVar8 = 'C';
    iVar5 = 0;
    do {
      pvVar2 = (void *)service_registry_get_instance();
      iVar3 = service_registry_lookup(pvVar2,*(int *)(iVar5 + 0x105ab504/*ROM*/));
      acStack_1a[1] = 0;
      acStack_1a[0] = cVar8;
      drive_mount_table_register((DriveMountTable *)self->mount_table,iVar3,(uint8_t *)acStack_1a);
      if (self->mount_table == (void *)0x0) {
        iVar6 = 0;
      }
      else {
        iVar6 = (int)self->mount_table + 4;
      }
      cVar8 = cVar8 + '\x01';
      (((vtbl_entry*)(*(int *)(iVar3 + 8)))[3].fn)
                (iVar3 + 8 + (int)((vtbl_entry*)(*(int *)(iVar3 + 8)))[3].adj,iVar6,0);
      piVar1 = (int *)(iVar5 + 0x105ab508/*ROM*/);
      iVar5 = iVar5 + 4;
    } while (0 < *piVar1);
  }
  self->fs_driver = sdfs_driver_new((SdFsDriver *)0x0);
  iVar5 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  uVar7 = *(uint32_t *)(iVar5 + 4);
  pvVar2 = (void *)service_registry_get_instance();
  uVar4 = service_registry_lookup(pvVar2,0xcd);
  sdfs_drive_table_new(&_cfg_18.uStack_18);
  _cfg_18.uStack_18 = (uint32_t)(uintptr_t)self->mount_table;
  iVar5 = *(int *)self->fs_driver;
  _cfg_18.uStack_14 = uVar7;
  _cfg_18.uStack_10 = uVar4;
  (((vtbl_entry*)(iVar5))[2].fn)
            ((int)self->fs_driver + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_18.uStack_18);
  self->fs_locked = sdfs_locked_new((SdFsLocked *)0x0);
  self->fs_locked->fs_driver = self->fs_driver;
  iVar5 = *(int *)self->fs_locked;
  (((vtbl_entry*)(iVar5))[2].fn)((int)self->fs_locked + (int)((vtbl_entry*)(iVar5))[2].adj,0);
  self->format_svc = (void *)format_service_new((FormatService *)0x0);
  _cfg_18.uStack_c = (uint32_t)(uintptr_t)self->mount_table;
  iVar5 = *(int *)self->format_svc;
  (((vtbl_entry*)(iVar5))[2].fn)
            ((int)self->format_svc + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_18.uStack_c);
  piVar1 = (int *)usb_host_channel_new((UsbHostChannel *)0x0);
  self->usb_channel = (void *)piVar1;
  uVar4 = (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  sdfs_drive_table_delete(&_cfg_18.uStack_18,2);
  return uVar4;
}

/* @k10d storage_subsystem_start @ 0x104818d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void storage_subsystem_start(StorageSubsystem *self)

{
  int iVar1;
  
  iVar1 = *(int *)self->mount_table;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)self->mount_table + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)self->fs_driver;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)self->fs_driver + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)self->fs_locked;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)self->fs_locked + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)self->format_svc;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)self->format_svc + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)self->usb_channel;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)self->usb_channel + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  return;
}

/* @k10d storage_subsystem_stop @ 0x10481952
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void storage_subsystem_stop(StorageSubsystem *self)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *(int *)self->usb_channel;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)self->usb_channel + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)self->format_svc;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)self->format_svc + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)self->fs_locked;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)self->fs_locked + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)self->fs_driver;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)self->fs_driver + (int)((vtbl_entry*)(iVar2))[4].adj));
  iVar2 = *(int *)self->mount_table;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)self->mount_table + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)self->usb_channel;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)self->format_svc;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)self->fs_locked;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)self->fs_driver;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)self->mount_table;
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
StorageSubsystem *storage_subsystem_diag(StorageSubsystem *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return self;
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
StorageSubsystem *storage_subsystem_new(StorageSubsystem *self)

{
  if ((self != (StorageSubsystem *)0x0) ||
     (self = (StorageSubsystem *)heap_alloc((void *)sizeof(StorageSubsystem)), self != (StorageSubsystem *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = 0x105ab50c/*ROM*/;
    self->mount_table = (void *)0x0;
    self->fs_driver = (SdFsDriver *)0x0;
    self->fs_locked = (SdFsLocked *)0x0;
    self->format_svc = (void *)0x0;
    self->usb_channel = (void *)0x0;
  }
  return self;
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
void storage_subsystem_delete(StorageSubsystem *self, uint flags)

{
  if (self != (StorageSubsystem *)0x0) {
    self->vtable = 0x105ab50c/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
