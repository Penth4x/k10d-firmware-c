#ifndef K10D_SCSI_WRITE10_CMD_H
#define K10D_SCSI_WRITE10_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "scsi_cmd_base.h"
#include "usb_msc_block_dev.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiWrite10Cmd {
    ScsiCmdBase base;      /* +0x00..+0x1f (vtable @ +0x18 = 0x105b77e8) */
    uint32_t xfer_buf;     /* +0x20 */
    uint32_t chunk_bytes;  /* +0x24 */
    UsbMscBlockDev *dev;   /* +0x28 */
    uint32_t cur_lba;      /* +0x2c */
    int32_t rem_sectors;   /* +0x30 */
    uint32_t sector_size;  /* +0x34 */
} ScsiWrite10Cmd;

_Static_assert(sizeof(ScsiWrite10Cmd) == 0x38, "ScsiWrite10Cmd size");
_Static_assert(offsetof(ScsiWrite10Cmd, base) == 0x00, "ScsiWrite10Cmd.base");
_Static_assert(offsetof(ScsiWrite10Cmd, xfer_buf) == 0x20, "ScsiWrite10Cmd.xfer_buf");
_Static_assert(offsetof(ScsiWrite10Cmd, chunk_bytes) == 0x24, "ScsiWrite10Cmd.chunk_bytes");
_Static_assert(offsetof(ScsiWrite10Cmd, dev) == 0x28, "ScsiWrite10Cmd.dev");
_Static_assert(offsetof(ScsiWrite10Cmd, cur_lba) == 0x2c, "ScsiWrite10Cmd.cur_lba");
_Static_assert(offsetof(ScsiWrite10Cmd, rem_sectors) == 0x30, "ScsiWrite10Cmd.rem_sectors");
_Static_assert(offsetof(ScsiWrite10Cmd, sector_size) == 0x34, "ScsiWrite10Cmd.sector_size");

ScsiWrite10Cmd *scsi_write10_cmd_new(ScsiWrite10Cmd *self);
void scsi_write10_cmd_delete(ScsiWrite10Cmd *self, uint param_2);
void scsi_write10_cmd_exec(ScsiWrite10Cmd *self, int buf, uint max_bytes, UsbMscBlockDev *dev);
uint32_t scsi_write10_cmd_continue(ScsiWrite10Cmd *self);
uint32_t scsi_write10_cmd_write_chunk(ScsiWrite10Cmd *self, uint32_t lba, int buf, uint32_t count, UsbMscBlockDev *dev);
void scsi_write10_cmd_reset(ScsiWrite10Cmd *self);

#endif /* K10D_SCSI_WRITE10_CMD_H */
