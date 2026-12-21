#ifndef K10D_SCSI_WRITE10_CMD_H
#define K10D_SCSI_WRITE10_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7748 * scsi_write10_cmd_new(cls_105b77e8 *param_1);
void scsi_write10_cmd_delete(cls_105b77e8 *param_1,uint param_2);
void scsi_write10_cmd_exec(cls_105b77e8 *param_1,int param_2,uint param_3,int param_4);
uint32_t scsi_write10_cmd_continue(cls_105b77e8 *param_1);
uint32_t scsi_write10_cmd_write_chunk(void *param_1,uint32_t param_2,int param_3,uint32_t param_4,int *param_5);
void scsi_write10_cmd_reset(void *param_1);

#endif /* K10D_SCSI_WRITE10_CMD_H */
