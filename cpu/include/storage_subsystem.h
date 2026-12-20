/* ---------------------------------------------------------------------------
 * storage_subsystem.h — StorageSubsystem (vtable 0x105ab50c, 0x18 bytes, singleton 0x104816ee: owns SdFsLocked, FormatService, DriveMountTable, UsbHostChannel), 7 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef STORAGE_SUBSYSTEM_H
#define STORAGE_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t storage_subsystem_get_instance(void);
uint32_t storage_subsystem_init(void *param_1);
void storage_subsystem_start(cls_105ab50c *param_1);
void storage_subsystem_stop(cls_105ab50c *param_1);
uint32_t storage_subsystem_diag(uint32_t param_1);
cls_1059e380 * storage_subsystem_new(cls_105ab50c *param_1);
void storage_subsystem_delete(cls_105ab50c *param_1,uint param_2);

#endif /* STORAGE_SUBSYSTEM_H */
