#ifndef K10D_SCSI_START_STOP_CMD_H
#define K10D_SCSI_START_STOP_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "scsi_cmd_base.h"
#include "usb_msc_block_dev.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiStartStopCmd {
    ScsiCmdBase base; /* +0x00..+0x1f (vtable @ +0x18 = 0x105b7770) */
} ScsiStartStopCmd;

_Static_assert(sizeof(ScsiStartStopCmd) == 0x20, "ScsiStartStopCmd size");
_Static_assert(offsetof(ScsiStartStopCmd, base) == 0x00, "ScsiStartStopCmd.base");

ScsiStartStopCmd *scsi_start_stop_cmd_new(ScsiStartStopCmd *self);
void scsi_start_stop_cmd_delete(ScsiStartStopCmd *self, uint param_2);
uint32_t scsi_start_stop_cmd_exec(ScsiStartStopCmd *self, uint32_t param_2, uint32_t param_3, UsbMscBlockDev *dev);
bool scsi_start_stop_cmd_set_power_cond(ScsiStartStopCmd *self, uint param_2, UsbMscBlockDev *dev);
bool scsi_start_stop_cmd_set_loej_start(ScsiStartStopCmd *self, uint param_2, UsbMscBlockDev *dev);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7748 * cls_105b7770_new(cls_105b7770 *param_1);
void cls_105b7770_delete(cls_105b7770 *param_1,uint param_2);
uint32_t dispatch_state_transition_104ae99c(cls_105b7770 *param_1,uint32_t param_2,uint32_t param_3,int *param_4);
bool dispatch_mode_change_request_104aea08(void *param_1,uint param_2,int *param_3);
bool dispatch_operation_by_mode(void *param_1,uint param_2,int *param_3);

#endif /* K10D_SCSI_START_STOP_CMD_H */
