#ifndef K10D_SCRIPT_RUNNER_TASK_H
#define K10D_SCRIPT_RUNNER_TASK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "script_file_loader.h"
#include "script_key_monitor.h"
#include "script_parser.h"
#include "rtos_alarm.h"
#include "rtos_cyclic.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct ScriptRunnerTask {
    uint32_t vtable_00;           /* +0x00 (DAT_105b8354) */
    uint32_t vtable_04;           /* +0x04 (DAT_105b841c) */
    uint32_t field_08;            /* +0x08 */
    uint8_t pad_0c[0x0c];         /* +0x0c..+0x17 */
    uint32_t vtable_18;           /* +0x18 (DAT_105b843c) */
    cls_105a2c1c task;            /* +0x1c..+0x2f (vtable_2c at +0x2c = DAT_105b846c) */
    uint32_t vtable_30;           /* +0x30 (DAT_105b8484) */
    uint32_t vtable_34;           /* +0x34 (DAT_105b84a4) */
    uint8_t pad_38[0x08];         /* +0x38..+0x3f */
    RtosAlarm timer_obj;          /* +0x40..+0x47 (vtable_44 at +0x44 = DAT_105b84e4) */
    RtosCyclic msg_box;           /* +0x48..+0x53 (vtable_50 at +0x50 = DAT_105b84fc) */
    uint32_t pending_mode;        /* +0x54 */
    ScriptKeyMonitor *engine;     /* +0x58 */
    ScriptParser *parser;         /* +0x5c */
    ScriptFileLoader *loader;     /* +0x60 */
    cls_105a2af8 evt_flag;        /* +0x64..+0x6b */
    void *script_buf;             /* +0x6c (heap-allocated script text) */
    void *work_buf_a;             /* +0x70 (0x96000 mempool block) */
    void *work_buf_b;             /* +0x74 (0x96000 mempool block) */
} ScriptRunnerTask;

_Static_assert(sizeof(ScriptRunnerTask) == 0x78, "ScriptRunnerTask size");
_Static_assert(offsetof(ScriptRunnerTask, vtable_00) == 0x00, "ScriptRunnerTask.vtable_00");
_Static_assert(offsetof(ScriptRunnerTask, vtable_04) == 0x04, "ScriptRunnerTask.vtable_04");
_Static_assert(offsetof(ScriptRunnerTask, field_08) == 0x08, "ScriptRunnerTask.field_08");
_Static_assert(offsetof(ScriptRunnerTask, vtable_18) == 0x18, "ScriptRunnerTask.vtable_18");
_Static_assert(offsetof(ScriptRunnerTask, task) == 0x1c, "ScriptRunnerTask.task");
_Static_assert(offsetof(ScriptRunnerTask, vtable_30) == 0x30, "ScriptRunnerTask.vtable_30");
_Static_assert(offsetof(ScriptRunnerTask, vtable_34) == 0x34, "ScriptRunnerTask.vtable_34");
_Static_assert(offsetof(ScriptRunnerTask, timer_obj) == 0x40, "ScriptRunnerTask.timer_obj");
_Static_assert(offsetof(ScriptRunnerTask, msg_box) == 0x48, "ScriptRunnerTask.msg_box");
_Static_assert(offsetof(ScriptRunnerTask, pending_mode) == 0x54, "ScriptRunnerTask.pending_mode");
_Static_assert(offsetof(ScriptRunnerTask, engine) == 0x58, "ScriptRunnerTask.engine");
_Static_assert(offsetof(ScriptRunnerTask, parser) == 0x5c, "ScriptRunnerTask.parser");
_Static_assert(offsetof(ScriptRunnerTask, loader) == 0x60, "ScriptRunnerTask.loader");
_Static_assert(offsetof(ScriptRunnerTask, evt_flag) == 0x64, "ScriptRunnerTask.evt_flag");
_Static_assert(offsetof(ScriptRunnerTask, script_buf) == 0x6c, "ScriptRunnerTask.script_buf");
_Static_assert(offsetof(ScriptRunnerTask, work_buf_a) == 0x70, "ScriptRunnerTask.work_buf_a");
_Static_assert(offsetof(ScriptRunnerTask, work_buf_b) == 0x74, "ScriptRunnerTask.work_buf_b");

ScriptRunnerTask *script_runner_task_new(ScriptRunnerTask *self);
void script_runner_task_delete(ScriptRunnerTask *self, uint param_2);
uint32_t script_runner_task_init(ScriptRunnerTask *self);
uint32_t script_runner_task_stub_one_a(void);
ScriptRunnerTask *script_runner_task_noop_a(ScriptRunnerTask *self);
void script_runner_task_reset_parser(ScriptRunnerTask *self);
void script_runner_task_signal_step(ScriptRunnerTask *self);
uint32_t script_runner_task_stub_one_b(void);
uint32_t script_runner_task_stub_one_c(void);
void script_runner_task_tick_engine(ScriptRunnerTask *self);
uint32_t script_runner_task_post_mode(ScriptRunnerTask *self, uint32_t mode);
uint32_t script_runner_task_stub_zero(void);
uint32_t script_runner_task_has_script(ScriptRunnerTask *self);
ScriptRunnerTask *script_runner_task_noop_b(ScriptRunnerTask *self);
void script_runner_task_clear_engine_flag(ScriptRunnerTask *self);
ScriptRunnerTask *script_runner_task_noop_c(ScriptRunnerTask *self);
void script_runner_task_run(ScriptRunnerTask *self);
void script_runner_task_signal_stop(ScriptRunnerTask *self);
ScriptRunnerTask *script_runner_task_noop_d(ScriptRunnerTask *self);
void script_runner_task_start_timer(ScriptRunnerTask *self, int param_2);
void script_runner_task_stop_timer(ScriptRunnerTask *self);
bool script_runner_task_start_msg_box(ScriptRunnerTask *self, int param_2);
void script_runner_task_stop_msg_box(ScriptRunnerTask *self);
void script_runner_task_prepare(ScriptRunnerTask *self, uint32_t param_x1);
void script_runner_task_cleanup(ScriptRunnerTask *self, uint32_t param_x1);
uint32_t script_runner_task_load_script(ScriptRunnerTask *self);
uint script_runner_task_dispatch_opcode(ScriptRunnerTask *self, uint32_t param_2, uint32_t param_3, void *param_4);
ScriptRunnerTask *script_runner_task_noop_e(ScriptRunnerTask *self);
uint32_t script_runner_task_op_end_0(ScriptRunnerTask *self);
uint32_t script_runner_task_op_end_1(ScriptRunnerTask *self);
uint32_t script_runner_task_op_status_sync(ScriptRunnerTask *self);
uint32_t script_runner_task_op_counter(ScriptRunnerTask *self, void *param_2);
bool script_runner_task_op_match_verb(ScriptRunnerTask *self, void *param_2);
uint script_runner_task_op_cond_call(ScriptRunnerTask *self, void *param_2);
uint32_t script_runner_task_op_clear_state(ScriptRunnerTask *self);
uint32_t script_runner_task_op_step_range(ScriptRunnerTask *self, void *param_2);
uint32_t script_runner_task_op_parse_path(ScriptRunnerTask *self, void *param_2, void *param_3, void *param_4);
uint32_t script_runner_task_op_set_byte_20(ScriptRunnerTask *self, void *param_2);
uint32_t script_runner_task_op_set_field_24(ScriptRunnerTask *self, uint32_t r5_in);
uint script_runner_task_op_repeat_shutter(ScriptRunnerTask *self, char *r5_in);
uint32_t script_runner_task_op_compound_assign(ScriptRunnerTask *self, char *r5_in);
uint script_runner_task_op_push_and_match(ScriptRunnerTask *self, void *param_2);
uint script_runner_task_op_cond_eval(ScriptRunnerTask *self, uint32_t r5_in);
uint script_runner_task_op_pop_line(ScriptRunnerTask *self);
uint script_runner_task_op_check_store(ScriptRunnerTask *self, byte *r5_in);
uint script_runner_task_op_if_cmd(ScriptRunnerTask *self, char *r5_in);
uint script_runner_task_op_two_stage(ScriptRunnerTask *self, byte *r5_in);
uint32_t script_runner_task_op_clamp_50(ScriptRunnerTask *self, uint32_t r5_in);
uint32_t script_runner_task_op_clamp_5000(ScriptRunnerTask *self, uint32_t r5_in);
uint32_t script_runner_task_op_open_autorun(ScriptRunnerTask *self, void *param_2, uint32_t param_3, uint32_t r7_in);
uint32_t script_runner_task_op_query_trigger(ScriptRunnerTask *self, void *r5_in);
uint32_t script_runner_task_op_wait_timer(ScriptRunnerTask *self, void *param_2, uint32_t param_3, void *r7_in);
uint32_t script_runner_task_op_stop_timer(ScriptRunnerTask *self);
uint32_t script_runner_task_handle_mode(ScriptRunnerTask *self);

#endif /* K10D_SCRIPT_RUNNER_TASK_H */
