#ifndef K10D_SCSI_MODE_PAGE_TABLE_H
#define K10D_SCSI_MODE_PAGE_TABLE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t scsi_mode_page_table_get_instance(void);
uint scsi_mode_page_table_build(uint32_t param_1,int param_2,void *param_3,uint param_4);
uint scsi_mode_page_table_copy_page(uint32_t param_1,uint param_2,uint32_t *param_3,uint param_4);
uint scsi_mode_page_table_copy_all(uint32_t param_1,void *param_2,uint param_3);
void scsi_mode_page_table_new(int param_1);
void scsi_mode_page_table_delete(int param_1,uint param_2);

#endif /* K10D_SCSI_MODE_PAGE_TABLE_H */
