/* ---------------------------------------------------------------------------
 * fat_formatter.h — FatFormatter (vtable 0x105aaf18 @+0x30, 0x34 bytes: MBR/BPB/FSInfo/FAT volume formatter), 21 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_FORMATTER_H
#define FAT_FORMATTER_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct FatFormatter {
  void *   request;  /* +0x00 */
  void *   device;  /* +0x04 */
  uint32_t codec;  /* +0x08 */
  uint32_t reserved_0c;  /* +0x0c */
  uint16_t sec_per_trk;  /* +0x10 */
  uint16_t num_heads;  /* +0x12 */
  uint32_t hidden_sec;  /* +0x14 */
  uint32_t total_sec;  /* +0x18 */
  uint8_t  sec_per_clus;  /* +0x1c */
  uint8_t  part_type;  /* +0x1d */
  uint16_t rsvd_sec_cnt;  /* +0x1e */
  uint8_t  num_fats;  /* +0x20 */
  uint8_t  _pad_21[1];
  uint16_t root_ent_cnt;  /* +0x22 */
  uint32_t fatsz;  /* +0x24 */
  uint16_t fat_bits;  /* +0x28 */
  uint8_t  _pad_2a[2];
  uint32_t total_steps;  /* +0x2c */
  uint32_t vtable;  /* +0x30 */
} FatFormatter;
_Static_assert(offsetof(FatFormatter, request) == 0x00, "FatFormatter.request");
_Static_assert(offsetof(FatFormatter, device) == 0x04, "FatFormatter.device");
_Static_assert(offsetof(FatFormatter, codec) == 0x08, "FatFormatter.codec");
_Static_assert(offsetof(FatFormatter, reserved_0c) == 0x0c, "FatFormatter.reserved_0c");
_Static_assert(offsetof(FatFormatter, sec_per_trk) == 0x10, "FatFormatter.sec_per_trk");
_Static_assert(offsetof(FatFormatter, num_heads) == 0x12, "FatFormatter.num_heads");
_Static_assert(offsetof(FatFormatter, hidden_sec) == 0x14, "FatFormatter.hidden_sec");
_Static_assert(offsetof(FatFormatter, total_sec) == 0x18, "FatFormatter.total_sec");
_Static_assert(offsetof(FatFormatter, sec_per_clus) == 0x1c, "FatFormatter.sec_per_clus");
_Static_assert(offsetof(FatFormatter, part_type) == 0x1d, "FatFormatter.part_type");
_Static_assert(offsetof(FatFormatter, rsvd_sec_cnt) == 0x1e, "FatFormatter.rsvd_sec_cnt");
_Static_assert(offsetof(FatFormatter, num_fats) == 0x20, "FatFormatter.num_fats");
_Static_assert(offsetof(FatFormatter, root_ent_cnt) == 0x22, "FatFormatter.root_ent_cnt");
_Static_assert(offsetof(FatFormatter, fatsz) == 0x24, "FatFormatter.fatsz");
_Static_assert(offsetof(FatFormatter, fat_bits) == 0x28, "FatFormatter.fat_bits");
_Static_assert(offsetof(FatFormatter, total_steps) == 0x2c, "FatFormatter.total_steps");
_Static_assert(offsetof(FatFormatter, vtable) == 0x30, "FatFormatter.vtable");
_Static_assert(sizeof(FatFormatter) == 0x34, "FatFormatter size");

FatFormatter * fat_formatter_new(FatFormatter *self);
void fat_formatter_delete(FatFormatter *self,uint param_2);
int fat_formatter_format(FatFormatter *self,uint32_t *param_2);
bool fat_formatter_zero_sectors(FatFormatter *self,int param_2,uint param_3);
uint32_t fat_formatter_write_sectors(FatFormatter *self,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void fat_formatter_reset_geometry(FatFormatter *self);
uint32_t fat_formatter_write_mbr(FatFormatter *self,uint32_t param_2);
void fat_formatter_write_boot_sector(FatFormatter *self, uint32_t param_2);
uint32_t fat_formatter_write_fat16_boot(FatFormatter *self,uint32_t param_2);
uint32_t fat_formatter_write_fat32_boot(FatFormatter *self,uint32_t param_2);
uint32_t fat_formatter_write_fsinfo(FatFormatter *self,uint8_t *param_2);
void fat_formatter_clear_root_dir(FatFormatter *self);
uint32_t fat_formatter_write_fats(FatFormatter *self,uint8_t *param_2);
void fat_formatter_compute_total_steps(FatFormatter *self);
uint32_t fat_formatter_steps_mbr(void);
uint32_t fat_formatter_steps_boot(FatFormatter *self);
uint32_t fat_formatter_steps_fsinfo(FatFormatter *self);
uint8_t fat_formatter_root_dir_sectors(FatFormatter *self);
int fat_formatter_steps_fats(FatFormatter *self);
void fat_formatter_progress_begin(FatFormatter *self);
void fat_formatter_progress_step(FatFormatter *self,uint32_t param_2);

#endif /* FAT_FORMATTER_H */
