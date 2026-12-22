#ifndef K10D_FATFS_TABLE_OPS_H
#define K10D_FATFS_TABLE_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsTableOps (10 FATFS table/linked-list operation helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/. VA range 0x1053e552..0x1053ea6a.
 */

void reset_lens_update_context(uint32_t *param_1);
void free_lens_fw_update_context(uint32_t *param_1);
void free_linked_list_nodes(void *param_1);
uint32_t FUN_1053e5c4(int param_1,short *param_2);
uint32_t check_lens_fw_update_status(int param_1);
uint32_t FUN_1053e6ee(int param_1,int *param_2);
void iterate_flagged_table_entries(int param_1);
int insert_list_node_by_name(int param_1,int param_2,char *param_3);
int parse_and_link_header_records(void *param_1,char *param_2,int param_3,uint param_4,int *param_5,int *param_6);
uint32_t update_lens_fw_entry_value(void *param_1,int param_2,int param_3);

#endif /* K10D_FATFS_TABLE_OPS_H */