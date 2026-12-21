#ifndef K10D_SCSI_PREVENT_ALLOW_CMD_H
#define K10D_SCSI_PREVENT_ALLOW_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiPreventAllowCmd {
    cls_105b7810 base;          /* +0x00..+0x1b (vtable@0x18=0x105b7620, opcode 0x1e) */
    void *sense_sink;           /* +0x1c */
} ScsiPreventAllowCmd;

_Static_assert(sizeof(ScsiPreventAllowCmd) == 0x20, "ScsiPreventAllowCmd size");
_Static_assert(offsetof(ScsiPreventAllowCmd, base.field_0x18) == 0x18, "ScsiPreventAllowCmd.vtable");

ScsiPreventAllowCmd *scsi_prevent_allow_cmd_new(ScsiPreventAllowCmd *self);
void scsi_prevent_allow_cmd_delete(ScsiPreventAllowCmd *self, uint param_2);
uint32_t scsi_prevent_allow_cmd_exec(ScsiPreventAllowCmd *self, uint32_t param_2, uint32_t param_3, int *param_4);

#endif /* K10D_SCSI_PREVENT_ALLOW_CMD_H */
