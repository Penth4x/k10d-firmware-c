#ifndef K10D_SDFS_NODE_POOL_H
#define K10D_SDFS_NODE_POOL_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SdfsNodePool (10 flat FATFS/SDFS open-file & transfer linked-list pool funcs).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/ (0x10538b86..0x105390ea).
 * Pillar 2 FATFS core. Already uses sdfs_driver.h.
 */

uint32_t sdfs_node_pool_alloc_and_link(int param_1, int *param_2, uint *param_3);
int      sdfs_node_pool_get_offset(uint32_t param_1, int *param_2);
int      sdfs_node_pool_remove(uint32_t param_1);
int      sdfs_node_pool_process_transfer(void *param_1);
void     sdfs_node_pool_free_pending(void *param_1);
void     sdfs_node_pool_replace_id(void *param_1, int param_2, uint32_t param_3);
void     sdfs_node_pool_release_ctx(void *param_1);
uint32_t sdfs_node_pool_has_entry(void *param_1);
uint32_t sdfs_node_pool_find_slot(int param_1, short *param_2);
uint32_t sdfs_node_pool_has_id(int param_1, int *param_2);

#endif /* K10D_SDFS_NODE_POOL_H */
