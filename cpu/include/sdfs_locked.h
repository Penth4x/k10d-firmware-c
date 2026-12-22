/* ---------------------------------------------------------------------------
 * sdfs_locked.h — SdFsLocked (vtable 0x105ab47c, 0x14 bytes, 32 methods)
 *
 * Mutex-locked SD/FAT filesystem facade wrapping SdFsDriver (cls_105ab430)
 * with an embedded kernel mutex (cls_105a2be0) at +0x0c (Unit 175).
 * --------------------------------------------------------------------------- */
#ifndef SDFS_LOCKED_H
#define SDFS_LOCKED_H

#include "structs.h"

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "sd_file_info.h"
#include "sdfs_driver.h"

typedef struct SdFsLocked {
  uint32_t vtable;     /* +0x00: &DAT_105ab47c (base_1059e4e0) */
  uint32_t fs_vtable;  /* +0x04: 0x105ab4cc (embedded cls_105ab430 iface) */
  SdFsDriver *fs_driver;  /* +0x08: underlying SdFsDriver instance */
  uint32_t mutex[2];   /* +0x0c..+0x13: embedded cls_105a2be0 lock */
} SdFsLocked;

_Static_assert(offsetof(SdFsLocked, vtable)    == 0x00, "SdFsLocked.vtable");
_Static_assert(offsetof(SdFsLocked, fs_vtable) == 0x04, "SdFsLocked.fs_vtable");
_Static_assert(offsetof(SdFsLocked, fs_driver) == 0x08, "SdFsLocked.fs_driver");
_Static_assert(offsetof(SdFsLocked, mutex)     == 0x0c, "SdFsLocked.mutex");
_Static_assert(sizeof(SdFsLocked)              == 0x14, "SdFsLocked size");

SdFsLocked *sdfs_locked_new(SdFsLocked *self);
void sdfs_locked_delete(SdFsLocked *self, uint flags);
bool sdfs_locked_init_mutex(SdFsLocked *self);
uint32_t sdfs_locked_stub_true(void);
uint32_t sdfs_locked_stub_noop(uint32_t param_1);
uint32_t sdfs_locked_open(SdFsLocked *self,uint32_t param_2,uint32_t param_3,int *param_4);
uint32_t sdfs_locked_close(SdFsLocked *self,uint32_t param_2);
bool sdfs_locked_read(SdFsLocked *self,uint32_t param_2,uint32_t param_3,uint32_t param_4);
uint32_t sdfs_locked_write(SdFsLocked *self,uint32_t param_2,uint32_t param_3,uint32_t param_4);
uint32_t sdfs_locked_seek(SdFsLocked *self,uint32_t param_2,uint32_t param_3,uint32_t param_4);
uint32_t sdfs_locked_remove(SdFsLocked *self,void *param_2);
uint32_t sdfs_locked_mkdir(SdFsLocked *self,uint32_t param_2);
uint32_t sdfs_locked_rmdir(SdFsLocked *self,uint32_t param_2);
int sdfs_locked_get_attr(SdFsLocked *self,void *param_2,uint8_t *param_3);
uint32_t sdfs_locked_set_attr(SdFsLocked *self,void *param_2,uint32_t param_3);
uint32_t sdfs_locked_rename(SdFsLocked *self,uint32_t param_2,uint32_t param_3);
bool sdfs_locked_copy(SdFsLocked *self,void *param_2,void *param_3);
int sdfs_locked_move(SdFsLocked *self,char *param_2,char *param_3);
uint sdfs_locked_stat(SdFsLocked *self,void *param_2,void *param_3);
uint32_t sdfs_locked_fstat(SdFsLocked *self,uint32_t param_2,void *param_3);
bool sdfs_locked_get_free_space(SdFsLocked *self,uint32_t param_2,uint32_t *param_3);
uint32_t sdfs_locked_get_last_error(SdFsLocked *self);
uint32_t sdfs_locked_find_first(SdFsLocked *self,void *param_2,char *param_3,uint32_t param_4,uint32_t param_5);
uint32_t sdfs_locked_find_next(SdFsLocked *self,void *param_2);
void sdfs_locked_find_close(SdFsLocked *self,void *param_2);
uint32_t sdfs_locked_find_file_info(SdFsLocked *self,void *param_2,char *param_3,void *param_4,int param_5);
uint32_t sdfs_locked_mount(SdFsLocked *self, void *drive_name);
uint32_t sdfs_locked_unmount(SdFsLocked *self,void *param_2);
uint32_t sdfs_locked_is_mounted(SdFsLocked *self, void *drive_name);
uint32_t sdfs_locked_is_write_protected(SdFsLocked *self,uint32_t param_2);
int sdfs_locked_get_drive_offset(SdFsLocked *self, int index);
int sdfs_locked_match_dir_entry(SdFsLocked *self, int *param_2);

void sdfs_locked_find_close_unlocked(SdFsLocked *self, void *find_ctx);
uint32_t sdfs_locked_find_open_unlocked(SdFsLocked *self, void *dir_path, char *pattern, uint32_t param_4, uint32_t *find_ctx);

#endif /* SDFS_LOCKED_H */
