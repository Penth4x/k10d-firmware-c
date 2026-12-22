#ifndef K10D_FATFS_DIRENT_OPS_H
#define K10D_FATFS_DIRENT_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsDirentOps (15 FAT32 0x20-byte dir-entry record scanners + 0xe5 padding helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/. VA range 0x10539656..0x1053aba0.
 */

uint32_t forward_lens_update_request(void *param_1,int param_2,void *param_3);
int validate_and_dispatch_lens_write(void *param_1,uint param_2,uint32_t *param_3,uint32_t *param_4);
int write_block_with_offset_check(void *param_1,uint param_2,int param_3,int *param_4,uint32_t *param_5,uint *param_6);
int process_0x20_byte_records(void *param_1,uint param_2,uint *param_3);
int iterate_32byte_records(void *param_1,int param_2,uint32_t param_3);
int process_32_byte_record_stream_10539d34(void *param_1,int param_2,uint param_3,int *param_4,void *param_5);
int process_32_byte_record_stream_10539f70(void *param_1,uint param_2,uint *param_3);
int iterate_0x20_byte_records(void *param_1,uint param_2);
int scan_record_array_for_marker(void *param_1,uint32_t *param_2,void *param_3);
int build_lens_fw_update_packet(void *param_1,int *param_2,void *param_3);
uint32_t validate_block_sequence(void *param_1,uint param_2,uint *param_3);
void build_lens_update_packet_1053a8a4(int param_1,void *param_2);
void swap_lens_info_fields(void *param_1,uint param_2,void *param_3);
void extract_lens_fw_header_fields(int param_1,int param_2,void *param_3);
int init_buffer_with_0xe5_padding(void *param_1,void *param_2);

#endif /* K10D_FATFS_DIRENT_OPS_H */