#ifndef K10D_SCRIPT_RUNNER_TASK_H
#define K10D_SCRIPT_RUNNER_TASK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

cls_1059e128 * script_runner_task_new(cls_105b8354 *param_1);
void script_runner_task_delete(cls_105b8354 *param_1,uint param_2);
uint32_t script_runner_task_init(cls_105b8354 *param_1);
uint32_t script_runner_task_stub_one_a(void);
uint32_t script_runner_task_noop_a(uint32_t param_1);
void script_runner_task_reset_parser(cls_105b8354 *param_1);
void script_runner_task_signal_step(cls_105b8354 *param_1);
uint32_t script_runner_task_stub_one_b(void);
uint32_t script_runner_task_stub_one_c(void);
void script_runner_task_tick_engine(cls_105b8354 *param_1);
uint32_t script_runner_task_post_mode(cls_105b8354 *param_1,uint32_t param_2);
uint32_t script_runner_task_stub_zero(void);
uint32_t script_runner_task_has_script(int param_1);
uint32_t script_runner_task_noop_b(uint32_t param_1);
void script_runner_task_clear_engine_flag(cls_105b8354 *param_1);
uint32_t script_runner_task_noop_c(uint32_t param_1);
void script_runner_task_run(cls_105b8354 *param_1);
void script_runner_task_signal_stop(cls_105b8354 *param_1);
uint32_t script_runner_task_noop_d(uint32_t param_1);
void script_runner_task_start_timer(int param_1,int param_2);
void script_runner_task_stop_timer(int param_1);
bool script_runner_task_start_msg_box(int param_1,int param_2);
void script_runner_task_stop_msg_box(int param_1);
void script_runner_task_prepare(int param_1, uint32_t param_x1);
void script_runner_task_cleanup(int param_1, uint32_t param_x1);
uint32_t script_runner_task_load_script(int param_1);
uint script_runner_task_dispatch_opcode(int param_1,uint32_t param_2,uint32_t param_3,void *param_4);
uint32_t script_runner_task_noop_e(uint32_t r4_in);
uint32_t script_runner_task_op_end_0(uint32_t param_x0);
uint32_t script_runner_task_op_end_1(uint32_t param_x0);
uint32_t script_runner_task_op_status_sync(int param_1);
uint32_t script_runner_task_op_counter(int param_1,void *param_2);
bool script_runner_task_op_match_verb(int param_1,void *param_2);
uint script_runner_task_op_cond_call(int param_1,void *param_2);
uint32_t script_runner_task_op_clear_state(int param_1);
uint32_t script_runner_task_op_step_range(int param_1,void *param_2);
uint32_t script_runner_task_op_parse_path(int param_1,void *param_2,void *param_3,void *param_4);
uint32_t script_runner_task_op_set_byte_20(int param_1,void *param_2);
uint32_t script_runner_task_op_set_field_24(int param_1,uint32_t r5_in);
uint script_runner_task_op_repeat_shutter(int param_1,char *r5_in);
uint32_t script_runner_task_op_compound_assign(int param_1,char *r5_in);
uint script_runner_task_op_push_and_match(int param_1,void *param_2);
uint script_runner_task_op_cond_eval(int param_1,uint32_t r5_in);
uint script_runner_task_op_pop_line(int param_1);
uint script_runner_task_op_check_store(int param_1,byte *r5_in);
uint script_runner_task_op_if_cmd(int param_1,char *r5_in);
uint script_runner_task_op_two_stage(int param_1,byte *r5_in);
uint32_t script_runner_task_op_clamp_50(int param_1,uint32_t r5_in);
uint32_t script_runner_task_op_clamp_5000(int param_1,uint32_t r5_in);
uint32_t script_runner_task_op_open_autorun(int param_1,void *param_2,uint32_t param_3,uint32_t r7_in);
uint32_t script_runner_task_op_query_trigger(int param_1,void *r5_in);
uint32_t script_runner_task_op_wait_timer(int param_1,void *param_2,uint32_t param_3,void *r7_in);
uint32_t script_runner_task_op_stop_timer(int param_1);
uint32_t script_runner_task_handle_mode(int param_1);

#endif /* K10D_SCRIPT_RUNNER_TASK_H */
