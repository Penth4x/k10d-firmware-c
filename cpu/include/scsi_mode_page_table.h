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


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
uint32_t get_or_init_sram_block_104ad952(void);
uint dispatch_on_param_two_value(uint32_t param_1,int param_2,void *param_3,uint param_4);
uint copy_table_entry_by_id(uint32_t param_1,uint param_2,uint32_t *param_3,uint param_4);
uint loop_copy_four_chunks(uint32_t param_1,void *param_2,uint param_3);
void alloc_one_byte_if_null_104ada3c(int param_1);
void free_heap_if_flag_set_104ada50(int param_1,uint param_2);

#endif /* K10D_SCSI_MODE_PAGE_TABLE_H */
