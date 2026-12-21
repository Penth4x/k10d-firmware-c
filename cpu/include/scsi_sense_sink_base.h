#ifndef K10D_SCSI_SENSE_SINK_BASE_H
#define K10D_SCSI_SENSE_SINK_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiSenseSinkBase {
    uint32_t vtable; /* +0x00: 0x105b7730 */
} ScsiSenseSinkBase;

_Static_assert(sizeof(ScsiSenseSinkBase) == 0x04, "ScsiSenseSinkBase size");
_Static_assert(offsetof(ScsiSenseSinkBase, vtable) == 0x00, "ScsiSenseSinkBase.vtable");

void scsi_sense_sink_base_new(ScsiSenseSinkBase *self);
void scsi_sense_sink_base_delete(ScsiSenseSinkBase *self, uint param_2);

#endif /* K10D_SCSI_SENSE_SINK_BASE_H */
