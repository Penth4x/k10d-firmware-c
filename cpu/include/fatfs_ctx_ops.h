#ifndef K10D_FATFS_CTX_OPS_H
#define K10D_FATFS_CTX_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsCtxOps (7 FATFS/lens-update context management helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/. VA range 0x105381ba..0x10538732.
 */

int try_primary_then_fallback_loader(void *param_1);
uint32_t alloc_lens_fw_update_ctx(void *param_1);
uint32_t free_lens_update_lists(void *param_1);
int process_unhandled_list_entries(void *param_1);
int allocate_and_link_event_node_105382e4(int param_1,ushort param_2,int *param_3,void *param_4);
uint32_t FUN_105385ea(int param_1,int param_2,int *param_3,int *param_4);
int decrement_lens_update_step(uint16_t param_1,int *param_2);

#endif /* K10D_FATFS_CTX_OPS_H */