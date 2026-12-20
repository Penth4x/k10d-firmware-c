/* ---------------------------------------------------------------------------
 * fat_bpb.h — FatBpb (vtable 0x105aaf60, 0x08 bytes: FAT boot-sector base), 16 functions (Units 170-171 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_BPB_H
#define FAT_BPB_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct FatBpb {
  uint8_t *buf;     /* +0x00: 512-byte boot-sector buffer */
  uint32_t vtable;  /* +0x04: 0x105aaf60 */
} FatBpb;

_Static_assert(offsetof(FatBpb, buf)    == 0x00, "FatBpb.buf");
_Static_assert(offsetof(FatBpb, vtable) == 0x04, "FatBpb.vtable");
_Static_assert(sizeof(FatBpb)           == 0x08, "FatBpb size");

void fat_bpb_new(FatBpb *self, uint8_t *sector_buf);
void fat_bpb_delete(FatBpb *self, uint flags);
void fat_bpb_init_defaults(FatBpb *self);
void fat_bpb_set_jmp_boot(FatBpb *self,int src);
void fat_bpb_set_oem_name(FatBpb *self,int src);
void fat_bpb_set_bytes_per_sec(FatBpb *self,uint32_t param_2);
void fat_bpb_set_sec_per_clus(FatBpb *self,uint8_t param_2);
void fat_bpb_set_rsvd_sec_cnt(FatBpb *self,uint32_t param_2);
void fat_bpb_set_num_fats(FatBpb *self,uint8_t param_2);
void fat_bpb_set_root_ent_cnt(FatBpb *self,uint32_t param_2);
void fat_bpb_set_tot_sec(FatBpb *self,uint param_2);
void fat_bpb_set_media(FatBpb *self,uint8_t param_2);
void fat_bpb_set_fatsz16(FatBpb *self,uint32_t param_2);
void fat_bpb_set_sec_per_trk(FatBpb *self,uint32_t param_2);
void fat_bpb_set_num_heads(FatBpb *self,uint32_t param_2);
void fat_bpb_set_hidden_sec(FatBpb *self,uint32_t param_2);

#endif /* FAT_BPB_H */
