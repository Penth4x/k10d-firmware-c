#ifndef K10D_SCSI_REQUEST_SENSE_CMD_H
#define K10D_SCSI_REQUEST_SENSE_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiRequestSenseCmd {
    cls_105b7810 base;          /* +0x00..+0x1b (vtable@0x18=0x105b76e8) */
    void *sense_sink;           /* +0x1c */
    uint32_t vtable_sink;       /* +0x20 (0x105b7718, derives cls_105b7730) */
    uint8_t *sense_buf;         /* +0x24 (20B heap buffer, 18B SPC-2 sense data) */
} ScsiRequestSenseCmd;

_Static_assert(sizeof(ScsiRequestSenseCmd) == 0x28, "ScsiRequestSenseCmd size");
_Static_assert(offsetof(ScsiRequestSenseCmd, base.field_0x18) == 0x18, "ScsiRequestSenseCmd.vtable");
_Static_assert(offsetof(ScsiRequestSenseCmd, vtable_sink) == 0x20, "ScsiRequestSenseCmd.vtable_sink");
_Static_assert(offsetof(ScsiRequestSenseCmd, sense_buf) == 0x24, "ScsiRequestSenseCmd.sense_buf");

ScsiRequestSenseCmd *scsi_request_sense_cmd_new(ScsiRequestSenseCmd *self);
void scsi_request_sense_cmd_delete(ScsiRequestSenseCmd *self, uint param_2);
void scsi_request_sense_cmd_exec(ScsiRequestSenseCmd *self);
void scsi_request_sense_cmd_set_sense(ScsiRequestSenseCmd *self, uint8_t param_2, uint8_t param_3, uint8_t param_4);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7748 * cls_105b76e8_new(cls_105b76e8 *param_1);
void cls_105b76e8_delete(cls_105b76e8 *param_1,uint param_2);
void call_helper_with_offset_and_constant(cls_105b76e8 *param_1);

#endif /* K10D_SCSI_REQUEST_SENSE_CMD_H */
