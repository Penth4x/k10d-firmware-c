#ifndef K10D_SCSI_UNSUPPORTED_FAIL_CMD_H
#define K10D_SCSI_UNSUPPORTED_FAIL_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7748 * scsi_unsupported_fail_cmd_new(cls_105b76c0 *param_1);
void scsi_unsupported_fail_cmd_delete(cls_105b76c0 *param_1,uint param_2);
void scsi_unsupported_fail_cmd_exec(cls_105b76c0 *param_1);

#endif /* K10D_SCSI_UNSUPPORTED_FAIL_CMD_H */
