#ifndef K10D_SCSI_START_STOP_CMD_H
#define K10D_SCSI_START_STOP_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7748 * scsi_start_stop_cmd_new(cls_105b7770 *param_1);
void scsi_start_stop_cmd_delete(cls_105b7770 *param_1,uint param_2);
uint32_t scsi_start_stop_cmd_exec(cls_105b7770 *param_1,uint32_t param_2,uint32_t param_3,int *param_4);
bool scsi_start_stop_cmd_set_power_cond(void *param_1,uint param_2,int *param_3);
bool scsi_start_stop_cmd_set_loej_start(void *param_1,uint param_2,int *param_3);

#endif /* K10D_SCSI_START_STOP_CMD_H */
