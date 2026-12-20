/* ---------------------------------------------------------------------------
 * storage_subsystem.h — StorageSubsystem (vtable 0x105ab50c, 0x18 bytes, singleton 0x104816ee: owns SdFsLocked, FormatService, DriveMountTable, UsbHostChannel), 7 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef STORAGE_SUBSYSTEM_H
#define STORAGE_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "sdfs_driver.h"
#include "sdfs_locked.h"

typedef struct StorageSubsystem {
  uint32_t    vtable;       /* +0x00: vtable pointer (0x105ab50c) */
  void       *mount_table;  /* +0x04: owned DriveMountTable */
  SdFsDriver *fs_driver;    /* +0x08: owned SdFsDriver */
  SdFsLocked *fs_locked;    /* +0x0c: owned SdFsLocked */
  void       *format_svc;   /* +0x10: owned FormatService */
  void       *usb_channel;  /* +0x14: owned UsbHostChannel */
} StorageSubsystem;

_Static_assert(offsetof(StorageSubsystem, fs_locked) == 0x0c, "StorageSubsystem.fs_locked");
_Static_assert(offsetof(StorageSubsystem, usb_channel) == 0x14, "StorageSubsystem.usb_channel");
_Static_assert(sizeof(StorageSubsystem) == 0x18, "StorageSubsystem size");

uint32_t storage_subsystem_get_instance(void);
uint32_t storage_subsystem_init(StorageSubsystem *self);
void storage_subsystem_start(StorageSubsystem *self);
void storage_subsystem_stop(StorageSubsystem *self);
StorageSubsystem *storage_subsystem_diag(StorageSubsystem *self);
StorageSubsystem *storage_subsystem_new(StorageSubsystem *self);
void storage_subsystem_delete(StorageSubsystem *self, uint flags);

#endif /* STORAGE_SUBSYSTEM_H */
