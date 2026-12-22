#ifndef K10D_SCSI_HANDLER_BASE_H
#define K10D_SCSI_HANDLER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiHandlerBase {
    uint32_t vtable; /* +0x00: 0x105b7500 */
} ScsiHandlerBase;

_Static_assert(sizeof(ScsiHandlerBase) == 0x04, "ScsiHandlerBase size");
_Static_assert(offsetof(ScsiHandlerBase, vtable) == 0x00, "ScsiHandlerBase.vtable");

void scsi_handler_base_new(ScsiHandlerBase *self);
void scsi_handler_base_delete(ScsiHandlerBase *self, uint param_2);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
void cls_105b7500_new(cls_105b7500 *param_1);
void cls_105b7500_delete(uint32_t *param_1,uint param_2);

#endif /* K10D_SCSI_HANDLER_BASE_H */
