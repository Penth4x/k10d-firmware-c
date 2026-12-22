#ifndef K10D_SCSI_READ_CAPACITY_CMD_H
#define K10D_SCSI_READ_CAPACITY_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiReadCapacityCmd {
    cls_105b7810 base;          /* +0x00..+0x1b (vtable@0x18=0x105b7648) */
    void *sense_sink;           /* +0x1c */
} ScsiReadCapacityCmd;

_Static_assert(sizeof(ScsiReadCapacityCmd) == 0x20, "ScsiReadCapacityCmd size");
_Static_assert(offsetof(ScsiReadCapacityCmd, base.field_0x18) == 0x18, "ScsiReadCapacityCmd.vtable");

ScsiReadCapacityCmd *scsi_read_capacity_cmd_new(ScsiReadCapacityCmd *self);
void scsi_read_capacity_cmd_delete(ScsiReadCapacityCmd *self, uint param_2);
uint32_t scsi_read_capacity_cmd_exec(ScsiReadCapacityCmd *self, int *param_2, uint param_3, int *param_4);
uint32_t scsi_read_capacity_cmd_continue(void);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7748 * cls_105b7648_new(cls_105b7648 *param_1);
void cls_105b7648_delete(cls_105b7648 *param_1,uint param_2);
uint32_t dispatch_state_transition_104adcea(cls_105b7648 *param_1,int *param_2,uint param_3,int *param_4);

#endif /* K10D_SCSI_READ_CAPACITY_CMD_H */
