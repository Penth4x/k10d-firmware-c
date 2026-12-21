#ifndef K10D_SCSI_VERIFY_CMD_H
#define K10D_SCSI_VERIFY_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7748 * scsi_verify_cmd_new(cls_105b77c0 *param_1);
void scsi_verify_cmd_delete(cls_105b77c0 *param_1,uint param_2);
uint32_t scsi_verify_cmd_exec(cls_105b77c0 *param_1,uint32_t param_2,uint32_t param_3,int *param_4);

#endif /* K10D_SCSI_VERIFY_CMD_H */
