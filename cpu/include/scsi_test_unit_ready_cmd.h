#ifndef K10D_SCSI_TEST_UNIT_READY_CMD_H
#define K10D_SCSI_TEST_UNIT_READY_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "scsi_cmd_base.h"
#include "usb_msc_block_dev.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiTestUnitReadyCmd {
    ScsiCmdBase base; /* +0x00..+0x1f (vtable @ +0x18 = 0x105b7798) */
} ScsiTestUnitReadyCmd;

_Static_assert(sizeof(ScsiTestUnitReadyCmd) == 0x20, "ScsiTestUnitReadyCmd size");
_Static_assert(offsetof(ScsiTestUnitReadyCmd, base) == 0x00, "ScsiTestUnitReadyCmd.base");

ScsiTestUnitReadyCmd *scsi_test_unit_ready_cmd_new(ScsiTestUnitReadyCmd *self);
void scsi_test_unit_ready_cmd_delete(ScsiTestUnitReadyCmd *self, uint param_2);
uint32_t scsi_test_unit_ready_cmd_exec(ScsiTestUnitReadyCmd *self, uint32_t param_2, uint32_t param_3, UsbMscBlockDev *dev);

#endif /* K10D_SCSI_TEST_UNIT_READY_CMD_H */
