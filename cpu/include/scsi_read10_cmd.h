#ifndef K10D_SCSI_READ10_CMD_H
#define K10D_SCSI_READ10_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7748 * scsi_read10_cmd_new(cls_105b7670 *param_1);
void scsi_read10_cmd_delete(cls_105b7670 *param_1,uint param_2);
void scsi_read10_cmd_exec(cls_105b7670 *param_1,uint32_t param_2,uint32_t param_3,int param_4);
uint32_t scsi_read10_cmd_continue(cls_105b7670 *param_1);
uint32_t scsi_read10_cmd_transfer_chunk(int param_1,int param_2,uint param_3);
void scsi_read10_cmd_reset(int param_1);

#endif /* K10D_SCSI_READ10_CMD_H */
