/* ---------------------------------------------------------------------------
 * fat16_bpb.h — Fat16Bpb (vtable 0x105aaf78, 0x08 bytes, 13 functions)
 *
 * FAT16 BIOS Parameter Block / boot-sector serializer (Unit 171).
 * --------------------------------------------------------------------------- */
#ifndef FAT16_BPB_H
#define FAT16_BPB_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

typedef struct Fat16Bpb {
  uint8_t *buf;     /* +0x00: 512-byte boot-sector buffer */
  uint32_t vtable;  /* +0x04: 0x105aaf78 */
} Fat16Bpb;

_Static_assert(offsetof(Fat16Bpb, buf)    == 0x00, "Fat16Bpb.buf");
_Static_assert(offsetof(Fat16Bpb, vtable) == 0x04, "Fat16Bpb.vtable");
_Static_assert(sizeof(Fat16Bpb)           == 0x08, "Fat16Bpb size");

void fat_bpb_set_media(Fat16Bpb *self,uint8_t param_2);
void fat_bpb_set_fatsz16(Fat16Bpb *self,uint32_t param_2);
void fat_bpb_set_sec_per_trk(Fat16Bpb *self,uint32_t param_2);
void fat_bpb_set_num_heads(Fat16Bpb *self,uint32_t param_2);
void fat_bpb_set_hidden_sec(Fat16Bpb *self,uint32_t param_2);
Fat16Bpb *fat16_bpb_new(Fat16Bpb *self, uint8_t *sector_buf);
void fat16_bpb_delete(Fat16Bpb *self, uint flags);
void fat16_bpb_init_defaults(Fat16Bpb *self);
void fat16_bpb_set_drv_num(Fat16Bpb *self,uint8_t param_2);
void fat16_bpb_set_boot_sig(Fat16Bpb *self,uint8_t param_2);
void fat16_bpb_set_vol_id(Fat16Bpb *self,uint32_t param_2);
void fat16_bpb_set_vol_label(Fat16Bpb *self,int param_2);
void fat16_bpb_set_fs_type(Fat16Bpb *self,uint32_t param_2);

#endif /* FAT16_BPB_H */
