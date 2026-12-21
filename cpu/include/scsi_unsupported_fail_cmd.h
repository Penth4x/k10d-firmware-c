#ifndef K10D_SCSI_UNSUPPORTED_FAIL_CMD_H
#define K10D_SCSI_UNSUPPORTED_FAIL_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiUnsupportedFailCmd {
    cls_105b7810 base;          /* +0x00..+0x1b (vtable@0x18=0x105b76c0) */
    void *sense_sink;           /* +0x1c */
} ScsiUnsupportedFailCmd;

_Static_assert(sizeof(ScsiUnsupportedFailCmd) == 0x20, "ScsiUnsupportedFailCmd size");
_Static_assert(offsetof(ScsiUnsupportedFailCmd, base.field_0x18) == 0x18, "ScsiUnsupportedFailCmd.vtable");

ScsiUnsupportedFailCmd *scsi_unsupported_fail_cmd_new(ScsiUnsupportedFailCmd *self);
void scsi_unsupported_fail_cmd_delete(ScsiUnsupportedFailCmd *self, uint param_2);
void scsi_unsupported_fail_cmd_exec(ScsiUnsupportedFailCmd *self);

#endif /* K10D_SCSI_UNSUPPORTED_FAIL_CMD_H */
