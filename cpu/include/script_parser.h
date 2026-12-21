#ifndef K10D_SCRIPT_PARSER_H
#define K10D_SCRIPT_PARSER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t script_parser_get_instance(void);
void script_parser_reset(int param_1);
void script_parser_disable_display(int param_1);
void script_parser_clear_screen(int param_1);
void script_parser_draw_lines(int param_1,char *param_2,void *r6_in,void *r7_in);
void script_parser_print_line(int param_1,void *param_2);
void script_parser_set_text_mode(int param_1,char *param_2,uint32_t param_3,void *r7_in);
void script_parser_set_fg_color(int param_1,char *param_2,uint32_t param_3,void *r7_in);
void script_parser_report_too_large(int param_1);
void script_parser_clear_timer_flag(int param_1);
void script_parser_set_timer_flag(int param_1);
void script_parser_set_status_reg(uint32_t *param_1,int param_2);
void script_parser_set_buffer(int param_1,uint32_t param_2,uint32_t param_3);
void script_parser_scan_labels(int param_1);
void script_parser_seek_start(int param_1);
bool script_parser_goto_label(int param_1,int param_2);
uint script_parser_goto_if_true(int param_1,int param_2);
uint script_parser_gosub_if_true(int param_1,int param_2);
bool script_parser_push_call_stack(int param_1);
bool script_parser_pop_call_stack(int param_1);
uint32_t script_parser_next_instruction(int param_1,void *param_2,int *param_3);
void script_parser_set_key_wait(int param_1,uint32_t param_2);
uint8_t script_parser_is_key_waiting(int param_1);
void script_parser_on_key_event(int param_1,int param_2,uint32_t param_3);
void script_parser_wait_ticks(int param_1,void *param_2);
void script_parser_parse_quoted_str(uint32_t *param_1,int param_2,uint8_t *param_3,void *param_4);
void script_parser_exec_assign(uint32_t *param_1,char *param_2,uint32_t param_3,void *r7_in);
uint script_parser_eval_expr(uint32_t *param_1,int param_2,char *param_3,void *param_4);
uint32_t script_parser_exec_while(uint32_t *param_1,byte *param_2);
uint32_t script_parser_exec_if(uint32_t *param_1,char *param_2);
uint32_t script_parser_exec_else(uint32_t *param_1,byte *param_2);
uint32_t script_parser_read_line(int param_1,void *param_2,uint *param_3,uint *param_4);
uint32_t script_parser_set_delay_ms(int param_1,char *param_2,uint32_t param_3,void *r7_in);
uint32_t script_parser_set_tick_ms(int param_1,char *param_2,uint32_t param_3,void *r7_in);
uint32_t script_parser_get_tick_ms(int param_1);
bool script_parser_exec_cmd(uint32_t *param_1,char *param_2,uint32_t param_3,void *r7_in);
void script_parser_init_shutter(uint32_t *param_1);
void script_parser_teardown_shutter(uint32_t *param_1);
uint32_t script_parser_get_result_reg(int param_1);
void script_parser_set_key_reg(int param_1,uint32_t param_2);
void script_parser_read_raw_line(int param_1,uint param_2,uint8_t *param_3);
uint32_t script_parser_strip_ws(void *param_1,char *param_2);
uint32_t script_parser_parse_hex(int param_1,char *param_2,uint32_t param_3,void *param_4);
uint32_t script_parser_get_last_key(int param_1);
uint script_parser_ms_to_ticks(int param_1,char *param_2,uint32_t param_3,void *r7_in);
uint script_parser_parse_reg_id(uint32_t *param_1,byte *param_2,uint32_t r6_in,uint32_t r7_in);
void script_parser_apply_shutter_arg(uint32_t *param_1);
uint script_parser_eval_term(uint32_t *param_1,char *param_2,uint32_t param_3,void *param_4);
uint32_t script_parser_eval_cond(uint32_t *param_1,byte *param_2,uint32_t param_3,void *param_4);
uint32_t script_parser_wait_busy_bit16(uint32_t *param_1);
uint32_t script_parser_wait_busy_bit1(int *param_1);
uint32_t script_parser_wait_busy_mask(int *param_1,int param_2,int param_3);
bool script_parser_dispatch_cmd(int *param_1,uint32_t param_2,uint32_t param_3);
void script_parser_set_shutter_param(uint32_t *param_1,int param_2);
void script_parser_handle_cmd_arg(int *param_1,int param_2);
uint32_t * script_parser_new(uint32_t *param_1);
void script_parser_delete(int param_1,uint param_2);

#endif /* K10D_SCRIPT_PARSER_H */
