#ifndef K10D_SCSI_INQUIRY_CMD_H
#define K10D_SCSI_INQUIRY_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7748 * scsi_inquiry_cmd_new(cls_105b7588 *param_1);
void scsi_inquiry_cmd_delete(cls_105b7588 *param_1,uint param_2);
void scsi_inquiry_cmd_exec(cls_105b7588 *param_1);
void scsi_inquiry_cmd_set_dev_type(int param_1,char param_2,byte param_3);
void scsi_inquiry_cmd_set_removable(int param_1);
void scsi_inquiry_cmd_set_vendor(int param_1,uint32_t param_2,int param_3);
void scsi_inquiry_cmd_set_product(int param_1,uint32_t param_2,int param_3);
void scsi_inquiry_cmd_set_revision(int param_1,uint param_2);

#endif /* K10D_SCSI_INQUIRY_CMD_H */
