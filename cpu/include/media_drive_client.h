/* MediaDriveClient.h - Unit 200 Batch 2 Phase A
 * Auto-generated from 10 .c files.
 * Do not edit manually.
 */

#ifndef __UNIT200_MEDIADRIVECLIENT__
#define __UNIT200_MEDIADRIVECLIENT__

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

uint32_t * media_drive_client_new(cls_105b55bc *_self_p1,uint32_t param_2);
void media_drive_client_delete(cls_105b55bc *param_1,uint param_2);
uint32_t media_drive_client_signal_event(cls_105b55bc *param_1,int param_2,int *param_3);
int media_drive_client_send_cmd(void *param_1,uint32_t param_2);
uint32_t media_drive_client_wait_dispatch(int param_1);
uint8_t media_drive_client_dispatch_event(int param_1);
uint32_t media_drive_client_call_locked(int param_1, uint32_t param_x1, uint32_t param_x2);
char media_drive_client_query_locked(int param_1,uint32_t *param_2,uint32_t *param_3,uint32_t *param_4);
uint32_t media_drive_client_handle_event(void *param_1,int param_2);
uint32_t media_drive_client_set_twai_flag(void *param_1,int param_2);

#endif /* __UNIT200_MEDIADRIVECLIENT__ */