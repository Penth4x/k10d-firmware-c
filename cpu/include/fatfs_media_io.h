#ifndef K10D_FATFS_MEDIA_IO_H
#define K10D_FATFS_MEDIA_IO_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsMediaIo (14 FATFS media I/O helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/. VA range 0x1053df1a..0x1053e4f4.
 */

uint32_t write_data_via_virtual_interface(int param_1,uint32_t param_2,void *param_3,void *param_4,int param_5);
int write_buffer_via_virtual_method(void *obj, int dst_offset, uint remaining, void *src_buf, int *bytes_written);
int transfer_data_via_virtual_method(int param_1,int param_2,uint param_3,int param_4,int *param_5);
uint32_t write_two_buffer_blocks(int param_1,uint32_t param_2,uint32_t param_3,void *param_4,int param_5,int param_6);
uint32_t transmit_buffer_segment(int param_1,uint32_t param_2,void *param_3,void *param_4);
uint32_t write_two_buffers_via_vtable(int param_1,uint32_t param_2,uint32_t param_3,int param_4);
uint32_t write_via_virtual_interface(void *param_1,int param_2,uint param_3);
uint32_t send_two_channel_block(int param_1,int param_2,int param_3,int param_4);
uint32_t allocate_lens_fw_update_buffer(void);
void release_lens_update_buffer(void);
void iterate_lens_update_entries(void);
int init_lens_update_context_1053e40a(uint32_t *param_1,uint32_t param_2);
int allocate_lens_update_slot(int *param_1);
uint32_t find_and_activate_lens_fw_entry(void);

#endif /* K10D_FATFS_MEDIA_IO_H */