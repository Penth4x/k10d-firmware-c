#ifndef K10D_SCRIPT_PARSER_H
#define K10D_SCRIPT_PARSER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "script_display_helper.h"
#include "script_shutter_ctrl.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct ScriptParser {
    ScriptShutterCtrl *shutter_ctrl; /* +0x00 */
    ScriptDisplayHelper *display; /* +0x04 */
    char *script_buf;             /* +0x08 */
    uint32_t script_len;          /* +0x0c */
    uint32_t line_start_pc;       /* +0x10 */
    uint32_t cur_line_end_pc;     /* +0x14 */
    uint8_t wait_active;          /* +0x18 */
    uint8_t pad_19[3];            /* +0x19..+0x1b */
    uint32_t wait_state;          /* +0x1c */
    uint8_t text_mode;            /* +0x20 */
    uint8_t pad_21;               /* +0x21 */
    uint16_t bg_color;            /* +0x22 */
    uint16_t fg_color;            /* +0x24 */
    uint16_t pad_26;              /* +0x26 */
    uint32_t row_cursor;          /* +0x28 */
    uint32_t delay_ms;            /* +0x2c */
    uint32_t tick_ms;             /* +0x30 */
    uint32_t wait_ticks;          /* +0x34 */
    uint32_t regs[26];            /* +0x38..+0x9f (13=T, 14=R, 15=K, 16=S, 17=argc, 18=argv) */
    int32_t label_offsets[80];    /* +0xa0..+0x1df */
    uint32_t pc;                  /* +0x1e0 */
    uint8_t if_skip_flag;         /* +0x1e4 */
    uint8_t pad_1e5[3];           /* +0x1e5..+0x1e7 */
    uint32_t saved_pc;            /* +0x1e8 */
    uint32_t next_pc;             /* +0x1ec */
    uint32_t call_sp;             /* +0x1f0 */
    uint32_t call_stack[8];       /* +0x1f4..+0x213 */
    uint8_t cond_result;          /* +0x214 */
    uint8_t else_flag;            /* +0x215 */
    uint8_t pad_216[2];           /* +0x216..+0x217 */
    uint32_t cur_cmd_arg;         /* +0x218 */
} ScriptParser;

_Static_assert(sizeof(ScriptParser) == 0x21c, "ScriptParser size");
_Static_assert(offsetof(ScriptParser, shutter_ctrl) == 0x00, "ScriptParser.shutter_ctrl");
_Static_assert(offsetof(ScriptParser, display) == 0x04, "ScriptParser.display");
_Static_assert(offsetof(ScriptParser, script_buf) == 0x08, "ScriptParser.script_buf");
_Static_assert(offsetof(ScriptParser, script_len) == 0x0c, "ScriptParser.script_len");
_Static_assert(offsetof(ScriptParser, line_start_pc) == 0x10, "ScriptParser.line_start_pc");
_Static_assert(offsetof(ScriptParser, cur_line_end_pc) == 0x14, "ScriptParser.cur_line_end_pc");
_Static_assert(offsetof(ScriptParser, wait_active) == 0x18, "ScriptParser.wait_active");
_Static_assert(offsetof(ScriptParser, wait_state) == 0x1c, "ScriptParser.wait_state");
_Static_assert(offsetof(ScriptParser, text_mode) == 0x20, "ScriptParser.text_mode");
_Static_assert(offsetof(ScriptParser, bg_color) == 0x22, "ScriptParser.bg_color");
_Static_assert(offsetof(ScriptParser, fg_color) == 0x24, "ScriptParser.fg_color");
_Static_assert(offsetof(ScriptParser, row_cursor) == 0x28, "ScriptParser.row_cursor");
_Static_assert(offsetof(ScriptParser, delay_ms) == 0x2c, "ScriptParser.delay_ms");
_Static_assert(offsetof(ScriptParser, tick_ms) == 0x30, "ScriptParser.tick_ms");
_Static_assert(offsetof(ScriptParser, wait_ticks) == 0x34, "ScriptParser.wait_ticks");
_Static_assert(offsetof(ScriptParser, regs) == 0x38, "ScriptParser.regs");
_Static_assert(offsetof(ScriptParser, label_offsets) == 0xa0, "ScriptParser.label_offsets");
_Static_assert(offsetof(ScriptParser, pc) == 0x1e0, "ScriptParser.pc");
_Static_assert(offsetof(ScriptParser, if_skip_flag) == 0x1e4, "ScriptParser.if_skip_flag");
_Static_assert(offsetof(ScriptParser, saved_pc) == 0x1e8, "ScriptParser.saved_pc");
_Static_assert(offsetof(ScriptParser, next_pc) == 0x1ec, "ScriptParser.next_pc");
_Static_assert(offsetof(ScriptParser, call_sp) == 0x1f0, "ScriptParser.call_sp");
_Static_assert(offsetof(ScriptParser, call_stack) == 0x1f4, "ScriptParser.call_stack");
_Static_assert(offsetof(ScriptParser, cond_result) == 0x214, "ScriptParser.cond_result");
_Static_assert(offsetof(ScriptParser, else_flag) == 0x215, "ScriptParser.else_flag");
_Static_assert(offsetof(ScriptParser, cur_cmd_arg) == 0x218, "ScriptParser.cur_cmd_arg");

ScriptParser *script_parser_get_instance(void);
void script_parser_reset(ScriptParser *self);
void script_parser_disable_display(ScriptParser *self);
void script_parser_clear_screen(ScriptParser *self);
void script_parser_draw_lines(ScriptParser *self,char *param_2,void *r6_in,void *r7_in);
void script_parser_print_line(ScriptParser *self,void *param_2);
void script_parser_set_text_mode(ScriptParser *self,char *param_2,uint32_t param_3,void *r7_in);
void script_parser_set_fg_color(ScriptParser *self,char *param_2,uint32_t param_3,void *r7_in);
void script_parser_report_too_large(ScriptParser *self);
void script_parser_clear_timer_flag(ScriptParser *self);
void script_parser_set_timer_flag(ScriptParser *self);
void script_parser_set_status_reg(ScriptParser *self,int param_2);
void script_parser_set_buffer(ScriptParser *self,uint32_t param_2,uint32_t param_3);
void script_parser_scan_labels(ScriptParser *self);
void script_parser_seek_start(ScriptParser *self);
bool script_parser_goto_label(ScriptParser *self,int param_2);
uint script_parser_goto_if_true(ScriptParser *self,int param_2);
uint script_parser_gosub_if_true(ScriptParser *self,int param_2);
bool script_parser_push_call_stack(ScriptParser *self);
bool script_parser_pop_call_stack(ScriptParser *self);
uint32_t script_parser_next_instruction(ScriptParser *self,void *param_2,int *param_3);
void script_parser_set_key_wait(ScriptParser *self,uint32_t param_2);
uint8_t script_parser_is_key_waiting(ScriptParser *self);
void script_parser_on_key_event(ScriptParser *self,int param_2,uint32_t param_3);
void script_parser_wait_ticks(ScriptParser *self,void *param_2);
void script_parser_parse_quoted_str(ScriptParser *self,int param_2,uint8_t *param_3,void *param_4);
void script_parser_exec_assign(ScriptParser *self,char *param_2,uint32_t param_3,void *r7_in);
uint script_parser_eval_expr(ScriptParser *self,int param_2,char *param_3,void *param_4);
uint32_t script_parser_exec_while(ScriptParser *self,byte *param_2);
uint32_t script_parser_exec_if(ScriptParser *self,char *param_2);
uint32_t script_parser_exec_else(ScriptParser *self,byte *param_2);
uint32_t script_parser_read_line(ScriptParser *self,void *param_2,uint *param_3,uint *param_4);
uint32_t script_parser_set_delay_ms(ScriptParser *self,char *param_2,uint32_t param_3,void *r7_in);
uint32_t script_parser_set_tick_ms(ScriptParser *self,char *param_2,uint32_t param_3,void *r7_in);
uint32_t script_parser_get_tick_ms(ScriptParser *self);
bool script_parser_exec_cmd(ScriptParser *self,char *param_2,uint32_t param_3,void *r7_in);
void script_parser_init_shutter(ScriptParser *self);
void script_parser_teardown_shutter(ScriptParser *self);
uint32_t script_parser_get_result_reg(ScriptParser *self);
void script_parser_set_key_reg(ScriptParser *self,uint32_t param_2);
void script_parser_read_raw_line(ScriptParser *self,uint param_2,uint8_t *param_3);
uint32_t script_parser_strip_ws(ScriptParser *self,char *param_2);
uint32_t script_parser_parse_hex(ScriptParser *self,char *param_2,uint32_t param_3,void *param_4);
uint32_t script_parser_get_last_key(ScriptParser *self);
uint script_parser_ms_to_ticks(ScriptParser *self,char *param_2,uint32_t param_3,void *r7_in);
uint script_parser_parse_reg_id(ScriptParser *self,byte *param_2,uint32_t r6_in,uint32_t r7_in);
void script_parser_apply_shutter_arg(ScriptParser *self);
uint script_parser_eval_term(ScriptParser *self,char *param_2,uint32_t param_3,void *param_4);
uint32_t script_parser_eval_cond(ScriptParser *self,byte *param_2,uint32_t param_3,void *param_4);
uint32_t script_parser_wait_busy_bit16(ScriptParser *self);
uint32_t script_parser_wait_busy_bit1(ScriptParser *self);
uint32_t script_parser_wait_busy_mask(ScriptParser *self,int param_2,int param_3);
bool script_parser_dispatch_cmd(ScriptParser *self,uint32_t param_2,uint32_t param_3);
void script_parser_set_shutter_param(ScriptParser *self,int param_2);
void script_parser_handle_cmd_arg(ScriptParser *self,int param_2);
ScriptParser *script_parser_new(ScriptParser *self);
void script_parser_delete(ScriptParser *self, uint param_2);

#endif /* K10D_SCRIPT_PARSER_H */
