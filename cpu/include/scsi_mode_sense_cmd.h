#ifndef K10D_SCSI_MODE_SENSE_CMD_H
#define K10D_SCSI_MODE_SENSE_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7748 * scsi_mode_sense_cmd_new(cls_105b75f8 *param_1,int param_2);
void scsi_mode_sense_cmd_delete(cls_105b75f8 *param_1,uint param_2);
uint32_t scsi_mode_sense_cmd_exec(cls_105b75f8 *param_1,void *param_2,int param_3);

#endif /* K10D_SCSI_MODE_SENSE_CMD_H */
