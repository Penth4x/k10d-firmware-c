#ifndef K10D_SCSI_VERIFY_CMD_H
#define K10D_SCSI_VERIFY_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "scsi_cmd_base.h"
#include "usb_msc_block_dev.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiVerifyCmd {
    ScsiCmdBase base; /* +0x00..+0x1f (vtable @ +0x18 = 0x105b77c0) */
} ScsiVerifyCmd;

_Static_assert(sizeof(ScsiVerifyCmd) == 0x20, "ScsiVerifyCmd size");
_Static_assert(offsetof(ScsiVerifyCmd, base) == 0x00, "ScsiVerifyCmd.base");

ScsiVerifyCmd *scsi_verify_cmd_new(ScsiVerifyCmd *self);
void scsi_verify_cmd_delete(ScsiVerifyCmd *self, uint param_2);
uint32_t scsi_verify_cmd_exec(ScsiVerifyCmd *self, uint32_t param_2, uint32_t param_3, UsbMscBlockDev *dev);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7748 * cls_105b77c0_new(cls_105b77c0 *param_1);
void cls_105b77c0_delete(cls_105b77c0 *param_1,uint param_2);
uint32_t dispatch_on_two_lookup_results(cls_105b77c0 *param_1,uint32_t param_2,uint32_t param_3,int *param_4);

#endif /* K10D_SCSI_VERIFY_CMD_H */
