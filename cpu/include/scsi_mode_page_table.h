#ifndef K10D_SCSI_MODE_PAGE_TABLE_H
#define K10D_SCSI_MODE_PAGE_TABLE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiModePageTable {
    uint8_t dummy;              /* +0x00 (empty singleton object, 1B) */
} ScsiModePageTable;

_Static_assert(sizeof(ScsiModePageTable) == 1, "ScsiModePageTable size");

ScsiModePageTable *scsi_mode_page_table_get_instance(void);
uint scsi_mode_page_table_build(ScsiModePageTable *self, int param_2, void *param_3, uint param_4);
uint scsi_mode_page_table_copy_page(ScsiModePageTable *self, uint param_2, uint32_t *param_3, uint param_4);
uint scsi_mode_page_table_copy_all(ScsiModePageTable *self, void *param_2, uint param_3);
void scsi_mode_page_table_new(ScsiModePageTable *self);
void scsi_mode_page_table_delete(ScsiModePageTable *self, uint param_2);

#endif /* K10D_SCSI_MODE_PAGE_TABLE_H */
