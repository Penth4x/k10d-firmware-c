#ifndef K10D_SCSI_MODE_SENSE_CMD_H
#define K10D_SCSI_MODE_SENSE_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "scsi_mode_page_table.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiModeSenseCmd {
    cls_105b7810 base;          /* +0x00..+0x1b (vtable@0x18=0x105b75f8) */
    void *sense_sink;           /* +0x1c */
    uint8_t alloc_len_off;      /* +0x20 */
    uint8_t alloc_len_sz;       /* +0x21 */
    uint8_t pad_22[2];          /* +0x22..+0x23 */
    ScsiModePageTable *pages;   /* +0x24 */
} ScsiModeSenseCmd;

_Static_assert(sizeof(ScsiModeSenseCmd) == 0x28, "ScsiModeSenseCmd size");
_Static_assert(offsetof(ScsiModeSenseCmd, base.field_0x18) == 0x18, "ScsiModeSenseCmd.vtable");
_Static_assert(offsetof(ScsiModeSenseCmd, pages) == 0x24, "ScsiModeSenseCmd.pages");

ScsiModeSenseCmd *scsi_mode_sense_cmd_new(ScsiModeSenseCmd *self, int param_2);
void scsi_mode_sense_cmd_delete(ScsiModeSenseCmd *self, uint param_2);
uint32_t scsi_mode_sense_cmd_exec(ScsiModeSenseCmd *self, void *param_2, int param_3);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7748 * cls_105b75f8_new(cls_105b75f8 *param_1,int param_2);
void cls_105b75f8_delete(cls_105b75f8 *param_1,uint param_2);
uint32_t process_buffer_with_two_params(cls_105b75f8 *param_1,void *param_2,int param_3);

#endif /* K10D_SCSI_MODE_SENSE_CMD_H */
