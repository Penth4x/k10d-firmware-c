#ifndef K10D_SCSI_CMD_MGR_H
#define K10D_SCSI_CMD_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "scsi_cmd_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScsiStrDesc {
    uint8_t len;           /* +0x00 */
    uint8_t pad_01[3];     /* +0x01 */
    const uint8_t *data;   /* +0x04 */
} ScsiStrDesc;

_Static_assert(sizeof(ScsiStrDesc) == 0x08, "ScsiStrDesc size");
_Static_assert(offsetof(ScsiStrDesc, len) == 0x00, "ScsiStrDesc.len");
_Static_assert(offsetof(ScsiStrDesc, data) == 0x04, "ScsiStrDesc.data");

typedef struct ScsiCmdMgr {
    uint32_t field_00;           /* +0x00 */
    uint8_t *opcode_table;       /* +0x04: 13-byte opcode table */
    ScsiCmdBase **cmd_table;     /* +0x08: 13-entry ScsiCmdBase* table */
    ScsiCmdBase *fallback_ok;    /* +0x0c: ScsiUnsupportedOkCmd */
    ScsiCmdBase *fallback_fail;  /* +0x10: ScsiUnsupportedFailCmd */
} ScsiCmdMgr;

_Static_assert(sizeof(ScsiCmdMgr) == 0x14, "ScsiCmdMgr size");
_Static_assert(offsetof(ScsiCmdMgr, field_00) == 0x00, "ScsiCmdMgr.field_00");
_Static_assert(offsetof(ScsiCmdMgr, opcode_table) == 0x04, "ScsiCmdMgr.opcode_table");
_Static_assert(offsetof(ScsiCmdMgr, cmd_table) == 0x08, "ScsiCmdMgr.cmd_table");
_Static_assert(offsetof(ScsiCmdMgr, fallback_ok) == 0x0c, "ScsiCmdMgr.fallback_ok");
_Static_assert(offsetof(ScsiCmdMgr, fallback_fail) == 0x10, "ScsiCmdMgr.fallback_fail");

uint8_t scsi_str_desc_get_len(const ScsiStrDesc *self);
uint32_t scsi_str_desc_get_data(const ScsiStrDesc *self);
ScsiCmdMgr *scsi_cmd_mgr_get_instance(void);
void scsi_cmd_mgr_init(ScsiCmdMgr *self, int param_2);
uint32_t scsi_cmd_mgr_start_noop(ScsiCmdMgr *self);
void scsi_cmd_mgr_teardown(ScsiCmdMgr *self);
void scsi_cmd_mgr_set_transport(ScsiCmdMgr *self, void *transport);
void scsi_cmd_mgr_set_ext_arg(ScsiCmdMgr *self, uint32_t arg);
void scsi_cmd_mgr_bind_dispatcher(ScsiCmdMgr *self, int dispatcher);
void scsi_cmd_mgr_register_cmd(ScsiCmdMgr *self, int index, uint8_t opcode, ScsiCmdBase *cmd, ScsiSenseSinkBase *sense_sink);
void scsi_cmd_mgr_new(ScsiCmdMgr *self);
void scsi_cmd_mgr_delete(ScsiCmdMgr *self, uint param_2);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
uint8_t read_first_byte_104ae3fc(uint8_t *param_1);
uint32_t read_field_at_offset_four_104ae400(int param_1);
uint32_t get_or_init_sram_buffer_104ae40c(void);
void init_object_with_thirteen_members(int param_1,int param_2);
void destroy_object_and_free_members(int param_1);
void copy_struct_fields_and_call(int param_1,int param_2);
void store_value_and_byte(int param_1,int param_2,uint8_t param_3,int param_4,uint32_t param_5);
void alloc_and_zero_struct_104ae8ea(uint32_t *param_1);
void free_heap_if_flag_set_104ae916(int param_1,uint param_2);

#endif /* K10D_SCSI_CMD_MGR_H */
