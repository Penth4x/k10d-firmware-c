/* ---------------------------------------------------------------------------
 * drive_mount_table.h — DriveMountTable (vtable 0x105ab5a8, 0x18 bytes: drive-letter 'A'..'Z' block device mount registry), 14 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef DRIVE_MOUNT_TABLE_H
#define DRIVE_MOUNT_TABLE_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "block_dev_base.h"

typedef struct DriveMountEntry {
  uint32_t dev;      /* +0x00: BlockDevBase * */
  uint8_t  letter;   /* +0x04: ASCII drive letter */
  uint8_t  pad_05;   /* +0x05 */
  uint8_t  present;  /* +0x06 */
  uint8_t  mounted;  /* +0x07 */
} DriveMountEntry;

typedef struct DriveMountTable {
  uint32_t         vtable;       /* +0x00: vtable pointer (0x105ab5a8) */
  uint32_t         obs_vtable;   /* +0x04: secondary vtable (0x105ab5d8, cls_1059e408) */
  uint32_t         obs_data;     /* +0x08: cls_1059e408 member */
  DriveMountEntry *entries;      /* +0x0c: heap array of capacity entries */
  BlockDevBase    *default_dev;  /* +0x10: fallback BlockDevBase */
  int              capacity;     /* +0x14: number of entries */
} DriveMountTable;

_Static_assert(sizeof(DriveMountEntry) == 8, "DriveMountEntry size");
_Static_assert(offsetof(DriveMountTable, entries) == 0x0c, "DriveMountTable.entries");
_Static_assert(offsetof(DriveMountTable, capacity) == 0x14, "DriveMountTable.capacity");
_Static_assert(sizeof(DriveMountTable) == 0x18, "DriveMountTable size");

uint drive_letter_toupper(uint ch);
DriveMountTable *drive_mount_table_new(DriveMountTable *self, int capacity);
void drive_mount_table_delete(DriveMountTable *self, uint flags);
uint32_t drive_mount_table_init(DriveMountTable *self);
uint32_t drive_mount_table_start(void);
void drive_mount_table_stop(DriveMountTable *self);
void drive_mount_table_notify(DriveMountTable *self, uint32_t event);
uint32_t drive_mount_table_register(DriveMountTable *self, uint32_t dev, uint8_t *letter);
uint32_t drive_mount_table_get_dev(DriveMountTable *self, uint8_t *key_out);
int drive_mount_table_find_slot(DriveMountTable *self, uint8_t *key_ptr);
uint32_t drive_mount_table_mount(DriveMountTable *self, uint8_t *key);
uint32_t drive_mount_table_unmount(DriveMountTable *self, uint8_t *entry_key);
uint8_t drive_mount_table_is_mounted(DriveMountTable *self, uint8_t *key);
uint32_t drive_mount_table_has_drive(DriveMountTable *self, uint8_t *key);

#endif /* DRIVE_MOUNT_TABLE_H */
