#ifndef K10D_FATFS_FILE_OPS_H
#define K10D_FATFS_FILE_OPS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsFileOps (12 flat C FATFS file operation helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/.
 * VA range: 0x1053f278..0x1053fcb4.
 */

int fatfs_process_lens_update_entry(char *param_1);
int fatfs_validate_and_copy_lens_object_fields(uint32_t param_1,int param_2);
int fatfs_read_byte_via_helper(char *param_1,uint8_t *param_2);
int fatfs_init_context_and_dispatch_callback(void *param_1,uint8_t *param_2,int param_3);
int fatfs_lens_fw_update_step_1053f500(void *param_1);
int fatfs_init_context_and_dispatch(void *param_1,uint32_t *param_2,int *param_3,int param_4);
int fatfs_get_lens_info_string(void *param_1,char *param_2);
int fatfs_process_buffer_state_transition_1053f676(char *name_str, void *payload_src, int record_word);
int fatfs_validate_lens_fw_update_offset(uint32_t param_1,uint param_2,ushort param_3,int *param_4);
int fatfs_run_lens_update_sequence_1053f8de(uint32_t param_1,uint32_t param_x1);
int fatfs_send_lens_command_block(void *param_1,int param_2,int param_3,uint param_4,uint *param_5);
int fatfs_run_lens_update_sequence_1053fcb4(uint32_t param_1,uint param_2,uint param_3);

#endif /* K10D_FATFS_FILE_OPS_H */