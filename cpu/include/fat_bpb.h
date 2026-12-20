/* ---------------------------------------------------------------------------
 * fat_bpb.h — FatBpb (vtable 0x105aaf60, 0x08 bytes: FAT boot-sector base), 11 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_BPB_H
#define FAT_BPB_H

#include "frv_intrinsics.h"
#include "structs.h"

void fat_bpb_new(cls_105aaf60 *param_1,void *param_2);
void fat_bpb_delete(int param_1,uint param_2);
void fat_bpb_init_defaults(cls_105aaf60 *param_1);
void fat_bpb_set_jmp_boot(int *param_1,int param_2);
void fat_bpb_set_oem_name(int *param_1,int param_2);
void fat_bpb_set_bytes_per_sec(int *param_1,uint32_t param_2);
void fat_bpb_set_sec_per_clus(int *param_1,uint8_t param_2);
void fat_bpb_set_rsvd_sec_cnt(int *param_1,uint32_t param_2);
void fat_bpb_set_num_fats(int *param_1,uint8_t param_2);
void fat_bpb_set_root_ent_cnt(int *param_1,uint32_t param_2);
void fat_bpb_set_tot_sec(int *param_1,uint param_2);

#endif /* FAT_BPB_H */
