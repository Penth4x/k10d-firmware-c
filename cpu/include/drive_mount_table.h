/* ---------------------------------------------------------------------------
 * drive_mount_table.h — DriveMountTable (vtable 0x105ab5a8, 0x18 bytes: drive-letter 'A'..'Z' block device mount registry), 14 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef DRIVE_MOUNT_TABLE_H
#define DRIVE_MOUNT_TABLE_H

#include "frv_intrinsics.h"
#include "structs.h"

uint drive_letter_toupper(uint ch);
uint32_t * drive_mount_table_new(uint32_t *param_1,int param_2);
void drive_mount_table_delete(cls_105ab5a8 *param_1, uint param_2);
uint32_t drive_mount_table_init(void *param_1);
uint32_t drive_mount_table_start(void);
void drive_mount_table_stop(int param_1);
void drive_mount_table_notify(int param_1,uint32_t param_2);
uint32_t drive_mount_table_register(void *param_1,uint32_t param_2,uint8_t *param_3);
uint32_t drive_mount_table_get_dev(void *reg, uint8_t *key_out);
int drive_mount_table_find_slot(void *table, uint8_t *key_ptr);
uint32_t drive_mount_table_mount(void *param_1,uint8_t *param_2);
uint32_t drive_mount_table_unmount(void *registry, uint8_t *entry_key);
uint8_t drive_mount_table_is_mounted(void *registry, uint8_t *key);
uint32_t drive_mount_table_has_drive(int param_1,uint8_t *param_2);

#endif /* DRIVE_MOUNT_TABLE_H */
