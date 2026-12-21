/* MediaDriveMgr.h - Unit 200 Batch 2 Phase A
 * Auto-generated from 11 .c files.
 * Do not edit manually.
 */

#ifndef __UNIT200_MEDIADRIVEMGR__
#define __UNIT200_MEDIADRIVEMGR__

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

cls_105b55d4 * media_drive_mgr_new(cls_105b55d4 *param_1,int param_2);
void media_drive_mgr_delete(int param_1,uint param_2);
void media_drive_mgr_dispatch_cmd1(int *param_1,int param_2,uint32_t param_3);
void media_drive_mgr_dispatch_cmd2(int *param_1,int param_2,uint32_t param_3);
void media_drive_mgr_dispatch_cmd34(int *param_1,int param_2,uint32_t param_3);
uint32_t media_drive_mgr_check_slots_ready(int param_1,int param_2);
uint32_t media_drive_mgr_check_all_ready(int param_1,int param_2);
uint32_t media_drive_mgr_acquire_drive(int param_1,int param_2);
uint32_t media_drive_mgr_query_slot(int param_1,int param_2,uint32_t param_3,uint32_t param_4);
uint32_t media_drive_mgr_get_slot_info(int param_1,int param_2,uint32_t *param_3,uint32_t *param_4,uint32_t *param_5);
void media_drive_mgr_send_cmd(int *param_1,int param_2,uint32_t param_3);

#endif /* __UNIT200_MEDIADRIVEMGR__ */