#ifndef K10D_SCRIPT_RUNNER_MGR_H
#define K10D_SCRIPT_RUNNER_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "script_runner_task.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScriptRunnerMgr {
    uint32_t vtable;              /* +0x00 (DAT_105b857c) */
    ScriptRunnerTask *task;       /* +0x04 */
} ScriptRunnerMgr;

_Static_assert(sizeof(ScriptRunnerMgr) == 0x08, "ScriptRunnerMgr size");
_Static_assert(offsetof(ScriptRunnerMgr, vtable) == 0x00, "ScriptRunnerMgr.vtable");
_Static_assert(offsetof(ScriptRunnerMgr, task) == 0x04, "ScriptRunnerMgr.task");

ScriptRunnerMgr *script_runner_mgr_get_instance(void);
void script_runner_mgr_start(ScriptRunnerMgr *self);
uint32_t script_runner_mgr_step(ScriptRunnerMgr *self);
void script_runner_mgr_stop(ScriptRunnerMgr *self);
void script_runner_mgr_diag_stack(ScriptRunnerMgr *self);
ScriptRunnerMgr *script_runner_mgr_new(ScriptRunnerMgr *self);
void script_runner_mgr_delete(ScriptRunnerMgr *self, uint param_2);

#endif /* K10D_SCRIPT_RUNNER_MGR_H */
