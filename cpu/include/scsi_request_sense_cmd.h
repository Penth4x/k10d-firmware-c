#ifndef K10D_SCSI_REQUEST_SENSE_CMD_H
#define K10D_SCSI_REQUEST_SENSE_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7748 * scsi_request_sense_cmd_new(cls_105b76e8 *param_1);
void scsi_request_sense_cmd_delete(cls_105b76e8 *param_1,uint param_2);
void scsi_request_sense_cmd_exec(cls_105b76e8 *param_1);
void scsi_request_sense_cmd_set_sense(int param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4);

#endif /* K10D_SCSI_REQUEST_SENSE_CMD_H */
