#ifndef K10D_SCSI_CMD_BASE_H
#define K10D_SCSI_CMD_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "scsi_cdb_base.h"
#include "scsi_sense_sink_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiCmdBase {
    ScsiCdbBase base;              /* +0x00..+0x1b (vtable @ +0x18 = 0x105b7748) */
    ScsiSenseSinkBase *sense_sink; /* +0x1c: REQUEST SENSE sink */
} ScsiCmdBase;

_Static_assert(sizeof(ScsiCmdBase) == 0x20, "ScsiCmdBase size");
_Static_assert(offsetof(ScsiCmdBase, base) == 0x00, "ScsiCmdBase.base");
_Static_assert(offsetof(ScsiCmdBase, sense_sink) == 0x1c, "ScsiCmdBase.sense_sink");

ScsiCmdBase *scsi_cmd_base_new(ScsiCmdBase *self);
void scsi_cmd_base_delete(ScsiCmdBase *self, uint param_2);
uint32_t scsi_cmd_base_continue_ok(ScsiCmdBase *self);
uint32_t scsi_cmd_base_abort_noop(ScsiCmdBase *self);
void scsi_cmd_base_set_sense_ok(ScsiCmdBase *self);
void scsi_cmd_base_set_sense_invalid_op(ScsiCmdBase *self);
void scsi_cmd_base_set_sense_invalid_cdb(ScsiCmdBase *self);
void scsi_cmd_base_set_sense_medium_err(ScsiCmdBase *self);
void scsi_cmd_base_set_sense_no_medium(ScsiCmdBase *self);
void scsi_cmd_base_set_sense_medium_changed(ScsiCmdBase *self);
void scsi_cmd_base_set_sense_unit_attn(ScsiCmdBase *self);
void scsi_cmd_base_set_sense_read_err(ScsiCmdBase *self);
void scsi_cmd_base_set_sense_write_prot(ScsiCmdBase *self);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
int cls_105b7748_new(cls_105b7748 *param_1);
void cls_105b7748_delete(cls_105b7748 *param_1,uint param_2);
uint32_t call_single_helper_and_return_zero_104ae288(cls_105b77c0 *param_1);
void invoke_virtual_slot_two_104ae294(void *param_1);
void invoke_virtual_slot_two_104ae2bc(int param_1);
void invoke_virtual_slot_two_104ae2e4(void *param_1);
void invoke_virtual_slot_two_104ae30c(void *param_1);
void invoke_virtual_slot_two_104ae334(void *param_1);
void invoke_virtual_slot_two_104ae35c(void *param_1);
void invoke_virtual_slot_two_104ae384(int param_1);
void invoke_virtual_slot_two_104ae3ac(int param_1);
void invoke_virtual_slot_two_104ae3d4(int param_1);

#endif /* K10D_SCSI_CMD_BASE_H */
