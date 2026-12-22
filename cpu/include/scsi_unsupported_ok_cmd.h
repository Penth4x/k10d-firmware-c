#ifndef K10D_SCSI_UNSUPPORTED_OK_CMD_H
#define K10D_SCSI_UNSUPPORTED_OK_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiUnsupportedOkCmd {
    cls_105b7810 base;          /* +0x00..+0x1b (vtable@0x18=0x105b7698) */
    void *sense_sink;           /* +0x1c */
} ScsiUnsupportedOkCmd;

_Static_assert(sizeof(ScsiUnsupportedOkCmd) == 0x20, "ScsiUnsupportedOkCmd size");
_Static_assert(offsetof(ScsiUnsupportedOkCmd, base.field_0x18) == 0x18, "ScsiUnsupportedOkCmd.vtable");

ScsiUnsupportedOkCmd *scsi_unsupported_ok_cmd_new(ScsiUnsupportedOkCmd *self);
void scsi_unsupported_ok_cmd_delete(ScsiUnsupportedOkCmd *self, uint param_2);
void scsi_unsupported_ok_cmd_exec(ScsiUnsupportedOkCmd *self);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7748 * cls_105b7698_new(cls_105b7698 *param_1);
void cls_105b7698_delete(cls_105b7698 *param_1,uint param_2);
void call_two_helpers_with_param_104ae028(cls_105b7698 *param_1);

#endif /* K10D_SCSI_UNSUPPORTED_OK_CMD_H */
