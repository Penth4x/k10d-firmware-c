#ifndef K10D_SCSI_CDB_BASE_H
#define K10D_SCSI_CDB_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiCdbBase {
    void *transport;      /* +0x00: BOT transport interface (vtable slots 1..4) */
    uint8_t *cdb_buf;     /* +0x04: 32-byte CDB staging buffer */
    uint32_t cdb_len;     /* +0x08: valid CDB length in bytes */
    int32_t xfer_len;     /* +0x0c: current data phase transfer length */
    int32_t xfer_done;    /* +0x10: cumulative bytes transferred */
    uint8_t status_ok;    /* +0x14: 1 = GOOD, 0 = CHECK CONDITION */
    uint8_t pad_15[3];    /* +0x15 */
    uint32_t vtable;      /* +0x18: 0x105b7810 */
} ScsiCdbBase;

_Static_assert(sizeof(ScsiCdbBase) == 0x1c, "ScsiCdbBase size");
_Static_assert(offsetof(ScsiCdbBase, transport) == 0x00, "ScsiCdbBase.transport");
_Static_assert(offsetof(ScsiCdbBase, cdb_buf) == 0x04, "ScsiCdbBase.cdb_buf");
_Static_assert(offsetof(ScsiCdbBase, cdb_len) == 0x08, "ScsiCdbBase.cdb_len");
_Static_assert(offsetof(ScsiCdbBase, xfer_len) == 0x0c, "ScsiCdbBase.xfer_len");
_Static_assert(offsetof(ScsiCdbBase, xfer_done) == 0x10, "ScsiCdbBase.xfer_done");
_Static_assert(offsetof(ScsiCdbBase, status_ok) == 0x14, "ScsiCdbBase.status_ok");
_Static_assert(offsetof(ScsiCdbBase, vtable) == 0x18, "ScsiCdbBase.vtable");

ScsiCdbBase *scsi_cdb_base_new(ScsiCdbBase *self);
void scsi_cdb_base_delete(ScsiCdbBase *self, uint param_2);
uint32_t scsi_cdb_base_reset(ScsiCdbBase *self);
int scsi_cdb_base_dispatch(ScsiCdbBase *self, uint8_t *cdb, int cdb_len, uint32_t arg4, uint32_t arg5, uint32_t arg6);
uint32_t scsi_cdb_base_on_data_done(ScsiCdbBase *self, int bytes);
uint32_t scsi_cdb_base_read_be(ScsiCdbBase *self, int offset, uint32_t width);
uint32_t scsi_cdb_base_recv_data(ScsiCdbBase *self, uint32_t buf, int len, uint32_t arg4);
uint32_t scsi_cdb_base_send_data(ScsiCdbBase *self, void *buf, int len);
void scsi_cdb_base_send_status_ok(ScsiCdbBase *self);
uint32_t scsi_cdb_base_send_status_fail(ScsiCdbBase *self);

#endif /* K10D_SCSI_CDB_BASE_H */
