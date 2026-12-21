#ifndef K10D_SCSI_READ_CAPACITY_CMD_H
#define K10D_SCSI_READ_CAPACITY_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7748 * scsi_read_capacity_cmd_new(cls_105b7648 *param_1);
void scsi_read_capacity_cmd_delete(cls_105b7648 *param_1,uint param_2);
uint32_t scsi_read_capacity_cmd_exec(cls_105b7648 *param_1,int *param_2,uint param_3,int *param_4);
uint32_t scsi_read_capacity_cmd_continue(void);

#endif /* K10D_SCSI_READ_CAPACITY_CMD_H */
