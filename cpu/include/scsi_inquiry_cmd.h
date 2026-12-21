#ifndef K10D_SCSI_INQUIRY_CMD_H
#define K10D_SCSI_INQUIRY_CMD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiInquiryCmd {
    cls_105b7810 base;          /* +0x00..+0x1b (vtable@0x18=0x105b7588) */
    void *sense_sink;           /* +0x1c (cls_105b7748 field_0x1c) */
    uint8_t *inquiry_buf;       /* +0x20 (36B SCSI INQUIRY response) */
} ScsiInquiryCmd;

_Static_assert(sizeof(ScsiInquiryCmd) == 0x24, "ScsiInquiryCmd size");
_Static_assert(offsetof(ScsiInquiryCmd, base.field_0x18) == 0x18, "ScsiInquiryCmd.vtable");
_Static_assert(offsetof(ScsiInquiryCmd, inquiry_buf) == 0x20, "ScsiInquiryCmd.inquiry_buf");

ScsiInquiryCmd *scsi_inquiry_cmd_new(ScsiInquiryCmd *self);
void scsi_inquiry_cmd_delete(ScsiInquiryCmd *self, uint param_2);
void scsi_inquiry_cmd_exec(ScsiInquiryCmd *self);
void scsi_inquiry_cmd_set_dev_type(ScsiInquiryCmd *self, char param_2, byte param_3);
void scsi_inquiry_cmd_set_removable(ScsiInquiryCmd *self);
void scsi_inquiry_cmd_set_vendor(ScsiInquiryCmd *self, uint32_t param_2, int param_3);
void scsi_inquiry_cmd_set_product(ScsiInquiryCmd *self, uint32_t param_2, int param_3);
void scsi_inquiry_cmd_set_revision(ScsiInquiryCmd *self, uint param_2);

#endif /* K10D_SCSI_INQUIRY_CMD_H */
