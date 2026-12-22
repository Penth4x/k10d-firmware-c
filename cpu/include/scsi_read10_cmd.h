#ifndef K10D_SCSI_READ10_CMD_H
#define K10D_SCSI_READ10_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiRead10Cmd {
    cls_105b7810 base;          /* +0x00..+0x1b (vtable@0x18=0x105b7670, opcode 0x28) */
    void *sense_sink;           /* +0x1c */
    void *xfer_buf;             /* +0x20 */
    uint32_t buf_cap;           /* +0x24 */
    int *block_dev;             /* +0x28 */
    uint32_t next_lba;          /* +0x2c */
    uint32_t rem_blocks;        /* +0x30 */
    uint32_t block_size;        /* +0x34 */
} ScsiRead10Cmd;

_Static_assert(sizeof(ScsiRead10Cmd) == 0x38, "ScsiRead10Cmd size");
_Static_assert(offsetof(ScsiRead10Cmd, base.field_0x18) == 0x18, "ScsiRead10Cmd.vtable");
_Static_assert(offsetof(ScsiRead10Cmd, xfer_buf) == 0x20, "ScsiRead10Cmd.xfer_buf");
_Static_assert(offsetof(ScsiRead10Cmd, rem_blocks) == 0x30, "ScsiRead10Cmd.rem_blocks");
_Static_assert(offsetof(ScsiRead10Cmd, block_size) == 0x34, "ScsiRead10Cmd.block_size");

ScsiRead10Cmd *scsi_read10_cmd_new(ScsiRead10Cmd *self);
void scsi_read10_cmd_delete(ScsiRead10Cmd *self, uint param_2);
void scsi_read10_cmd_exec(ScsiRead10Cmd *self, uint32_t param_2, uint32_t param_3, int param_4);
uint32_t scsi_read10_cmd_continue(ScsiRead10Cmd *self);
uint32_t scsi_read10_cmd_transfer_chunk(ScsiRead10Cmd *self, int param_2, uint param_3);
void scsi_read10_cmd_reset(ScsiRead10Cmd *self);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7748 * cls_105b7670_new(cls_105b7670 *param_1);
void cls_105b7670_delete(cls_105b7670 *param_1,uint param_2);
void init_object_with_two_ids_104ade18(cls_105b7670 *param_1,uint32_t param_2,uint32_t param_3,int param_4);
uint32_t dispatch_on_offset_0x30(cls_105b7670 *param_1);
uint32_t dispatch_buffer_write_request(int param_1,int param_2,uint param_3);
void zero_struct_fields_20_to_30_104adfa2(int param_1);

#endif /* K10D_SCSI_READ10_CMD_H */
