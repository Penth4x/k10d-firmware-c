/* ---------------------------------------------------------------------------
 * sdfs_driver.h — SdFsDriver (vtable 0x105aafd8, 0x14 bytes, 59 functions)
 *
 * Unlocked SD/FAT filesystem driver + FATFS OS hooks + SdFsIface base
 * (Units 171-173; wrapped by SdFsLocked in Unit 175).
 * --------------------------------------------------------------------------- */
#ifndef SDFS_DRIVER_H
#define SDFS_DRIVER_H

#include "structs.h"

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "sd_file_info.h"

typedef struct SdFsDriver {
  uint32_t vtable;       /* +0x00: 0x105aafd8 (base_1059e4e0) */
  int      last_err;     /* +0x04: last FATFS error code */
  void    *drive_table;  /* +0x08: allocated drive slot table */
  void    *read_cb;      /* +0x0c: sdfs_driver_read_sectors */
  void    *write_cb;     /* +0x10: sdfs_driver_write_sectors */
} SdFsDriver;

_Static_assert(offsetof(SdFsDriver, vtable)      == 0x00, "SdFsDriver.vtable");
_Static_assert(offsetof(SdFsDriver, last_err)    == 0x04, "SdFsDriver.last_err");
_Static_assert(offsetof(SdFsDriver, drive_table) == 0x08, "SdFsDriver.drive_table");
_Static_assert(offsetof(SdFsDriver, read_cb)     == 0x0c, "SdFsDriver.read_cb");
_Static_assert(offsetof(SdFsDriver, write_cb)    == 0x10, "SdFsDriver.write_cb");
_Static_assert(sizeof(SdFsDriver)                == 0x14, "SdFsDriver size");

void fatfs_get_rtc_timestamp(uint32_t param_x0);
void fatfs_get_tick_count(uint32_t *param_1);
uint32_t fatfs_pool_alloc(void *alloc_size);
void fatfs_pool_free(void *block_ptr);
SdFsDriver *sdfs_driver_new(SdFsDriver *self);
void sdfs_driver_delete(SdFsDriver *self, uint flags);
uint32_t sdfs_driver_init(SdFsDriver *self,int *param_2);
bool sdfs_driver_start(void);
void sdfs_driver_shutdown(SdFsDriver *self);
bool sdfs_driver_mount(SdFsDriver *self, uint8_t *entry_key);
uint32_t sdfs_driver_unmount(SdFsDriver *self,uint8_t *param_2);
bool sdfs_driver_open(SdFsDriver *self,uint32_t param_2,uint32_t param_3,int *param_4);
bool sdfs_driver_close(SdFsDriver *self,uint32_t param_2);
bool sdfs_driver_read(SdFsDriver *self,uint32_t param_2,uint32_t param_3,int param_4,int param_5);
bool sdfs_driver_write(SdFsDriver *self,uint32_t param_2,uint32_t param_3,uint32_t param_4);
bool sdfs_driver_seek(SdFsDriver *self,uint32_t param_2,uint32_t param_3,uint16_t param_4);
bool sdfs_driver_remove(SdFsDriver *self,char *param_2);
uint32_t sdfs_driver_mkdir(SdFsDriver *self,uint32_t param_2);
bool sdfs_driver_rmdir(SdFsDriver *self,uint32_t param_2);
bool sdfs_driver_rename(SdFsDriver *self,uint32_t param_2,uint32_t param_3);
bool sdfs_driver_get_attr(SdFsDriver *self,void *param_2,uint *param_3);
bool sdfs_driver_set_attr(SdFsDriver *self,char *param_2,uint param_3);
int sdfs_driver_move(SdFsDriver *self,char *param_2,char *param_3);
bool sdfs_driver_copy(SdFsDriver *self,void *param_2,void *param_3);
bool sdfs_driver_stat(SdFsDriver *self,void *param_2,void *param_3);
bool sdfs_driver_fstat(SdFsDriver *self,uint32_t param_2,void *param_3);
bool sdfs_driver_get_free_space(SdFsDriver *self,uint32_t param_2,void *param_3,void *param_4,uint *param_5);
bool sdfs_driver_format_drive(SdFsDriver *self,void *param_2,char *param_3);
bool sdfs_driver_is_write_protected(SdFsDriver *self, uint32_t drive_idx);
bool sdfs_driver_is_mounted(SdFsDriver *self, uint32_t key_out);
int sdfs_driver_get_drive_offset(SdFsDriver *self,int param_2);
uint32_t sdfs_driver_get_last_error(SdFsDriver *self);
bool sdfs_driver_opendir(SdFsDriver *self,void *param_2,uint32_t *param_3);
bool sdfs_driver_readdir(SdFsDriver *self,uint32_t param_2,void *param_3);
bool sdfs_driver_closedir(SdFsDriver *self,uint32_t param_2);
bool sdfs_driver_open_entry(SdFsDriver *self,uint32_t param_2,uint32_t param_3,int *param_4);
void sdfs_driver_read_rtc_packed(uint *param_1);
uint32_t sdfs_driver_read_sectors(void *param_1,int param_2,uint32_t param_3,uint32_t param_4);
uint32_t sdfs_driver_write_sectors(int param_1,int param_2,uint32_t param_3,uint32_t param_4);
bool sdfs_driver_raw_init_fs(SdFsDriver *self);
bool sdfs_driver_raw_mount_vol(SdFsDriver *self,uint32_t param_2,uint32_t param_3);
bool sdfs_driver_raw_unmount_vol(SdFsDriver *self,uint32_t param_2);
bool sdfs_driver_raw_flush_vol(SdFsDriver *self,void *param_2);
bool sdfs_driver_raw_set_cwd(SdFsDriver *self,void *param_2,uint32_t param_3);
bool sdfs_driver_raw_get_cwd(SdFsDriver *self,uint32_t param_2,uint32_t param_3);
bool sdfs_driver_raw_stat_path(SdFsDriver *self,char *param_2,void *param_3);
bool sdfs_driver_raw_stat_handle(SdFsDriver *self,uint32_t param_2,void *param_3);
uint32_t sdfs_driver_raw_ioctl(SdFsDriver *self,uint32_t param_2,int param_3);
bool sdfs_driver_raw_sync_handle(SdFsDriver *self,uint32_t param_2);
bool sdfs_driver_raw_truncate(SdFsDriver *self,uint32_t param_2,uint32_t param_3,uint32_t param_4);
bool sdfs_driver_mount_drive_slot(SdFsDriver *self, void *entry_key);
uint32_t sdfs_driver_map_open_mode(SdFsDriver *self,int param_2);
uint32_t sdfs_driver_map_error(SdFsDriver *self,int param_2);
int sdfs_driver_lookup_drive_slot(SdFsDriver *self, uint8_t *key);
void sdfs_drive_table_new(uint32_t *param_1);
void sdfs_drive_table_delete(void *param_1,uint param_2);
void sdfs_iface_new(cls_105ab430 *param_1);
void sdfs_iface_delete(uint32_t *param_1,uint param_2);
int sdfs_clamp_max(int param_1,int param_2);

#endif /* SDFS_DRIVER_H */
