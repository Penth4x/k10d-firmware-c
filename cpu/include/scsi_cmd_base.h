#ifndef K10D_SCSI_CMD_BASE_H
#define K10D_SCSI_CMD_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int scsi_cmd_base_new(cls_105b7748 *param_1);
void scsi_cmd_base_delete(cls_105b7748 *param_1,uint param_2);
uint32_t scsi_cmd_base_continue_ok(cls_105b77c0 *param_1);
uint32_t scsi_cmd_base_abort_noop(uint32_t param_1);
void scsi_cmd_base_set_sense_ok(void *param_1);
void scsi_cmd_base_set_sense_invalid_op(int param_1);
void scsi_cmd_base_set_sense_invalid_cdb(void *param_1);
void scsi_cmd_base_set_sense_medium_err(void *param_1);
void scsi_cmd_base_set_sense_no_medium(void *param_1);
void scsi_cmd_base_set_sense_medium_changed(void *param_1);
void scsi_cmd_base_set_sense_unit_attn(int param_1);
void scsi_cmd_base_set_sense_read_err(int param_1);
void scsi_cmd_base_set_sense_write_prot(int param_1);

#endif /* K10D_SCSI_CMD_BASE_H */
