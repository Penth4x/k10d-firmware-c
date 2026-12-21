#ifndef K10D_SCSI_CMD_MGR_H
#define K10D_SCSI_CMD_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint8_t scsi_str_desc_get_len(uint8_t *param_1);
uint32_t scsi_str_desc_get_data(int param_1);
uint32_t scsi_cmd_mgr_get_instance(void);
void scsi_cmd_mgr_init(int param_1,int param_2);
uint32_t scsi_cmd_mgr_start_noop(uint32_t param_1);
void scsi_cmd_mgr_teardown(int param_1);
void scsi_cmd_mgr_set_transport(int param_1,uint32_t param_2);
void scsi_cmd_mgr_set_ext_arg(int param_1,uint32_t param_2);
void scsi_cmd_mgr_bind_dispatcher(int param_1,int param_2);
void scsi_cmd_mgr_register_cmd(int param_1,int param_2,uint8_t param_3,int param_4,uint32_t param_5);
void scsi_cmd_mgr_new(uint32_t *param_1);
void scsi_cmd_mgr_delete(int param_1,uint param_2);

#endif /* K10D_SCSI_CMD_MGR_H */
