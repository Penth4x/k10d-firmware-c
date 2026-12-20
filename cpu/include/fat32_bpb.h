/* ---------------------------------------------------------------------------
 * fat32_bpb.h — Fat32Bpb (vtable 0x105aaf90, 0x08 bytes, 13 functions)
 *
 * FAT32 BIOS Parameter Block / boot-sector serializer (Unit 171).
 * --------------------------------------------------------------------------- */
#ifndef FAT32_BPB_H
#define FAT32_BPB_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

typedef struct Fat32Bpb {
  uint8_t *buf;     /* +0x00: 512-byte boot-sector buffer */
  uint32_t vtable;  /* +0x04: 0x105aaf90 */
} Fat32Bpb;

_Static_assert(offsetof(Fat32Bpb, buf)    == 0x00, "Fat32Bpb.buf");
_Static_assert(offsetof(Fat32Bpb, vtable) == 0x04, "Fat32Bpb.vtable");
_Static_assert(sizeof(Fat32Bpb)           == 0x08, "Fat32Bpb size");

Fat32Bpb *fat32_bpb_new(Fat32Bpb *self, uint8_t *sector_buf);
void fat32_bpb_delete(Fat32Bpb *self, uint flags);
void fat32_bpb_init_defaults(Fat32Bpb *self);
void fat32_bpb_set_fatsz32(Fat32Bpb *self,uint32_t param_2);
void fat32_bpb_set_ext_flags(Fat32Bpb *self,uint32_t param_2);
void fat32_bpb_set_fs_ver(Fat32Bpb *self,uint8_t param_2,uint8_t param_3);
void fat32_bpb_set_root_clus(Fat32Bpb *self,uint32_t param_2);
void fat32_bpb_set_fsinfo_sec(Fat32Bpb *self,uint32_t param_2);
void fat32_bpb_set_bk_boot_sec(Fat32Bpb *self,uint32_t param_2);
void fat32_bpb_set_drv_num(Fat32Bpb *self,uint8_t param_2);
void fat32_bpb_set_boot_sig(Fat32Bpb *self,uint8_t param_2);
void fat32_bpb_set_vol_id(Fat32Bpb *self,uint32_t param_2);
void fat32_bpb_set_vol_label(Fat32Bpb *self,int param_2);

#endif /* FAT32_BPB_H */
