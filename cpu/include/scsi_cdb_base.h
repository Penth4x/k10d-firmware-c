#ifndef K10D_SCSI_CDB_BASE_H
#define K10D_SCSI_CDB_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_105b7810 * scsi_cdb_base_new(cls_105b7810 *param_1);
void scsi_cdb_base_delete(cls_105b7810 *param_1,uint param_2);
uint32_t scsi_cdb_base_reset(int param_1);
int scsi_cdb_base_dispatch(int param_1,uint8_t *param_2,int param_3,uint32_t param_4,uint32_t param_5, uint32_t param_6);
uint32_t scsi_cdb_base_on_data_done(int param_1,int param_2);
uint32_t scsi_cdb_base_read_be(int param_1,int param_2,uint32_t param_3);
uint32_t scsi_cdb_base_recv_data(int *param_1,uint32_t param_2,int param_3,uint32_t param_4);
uint32_t scsi_cdb_base_send_data(int *param_1,void *param_2,int param_3);
void scsi_cdb_base_send_status_ok(int *param_1);
uint32_t scsi_cdb_base_send_status_fail(int *param_1);

#endif /* K10D_SCSI_CDB_BASE_H */
