#ifndef K10D_SCRIPT_SHUTTER_CTRL_H
#define K10D_SCRIPT_SHUTTER_CTRL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t script_shutter_ctrl_get_instance(void);
void script_shutter_ctrl_clear_words(int param_1);
void script_shutter_ctrl_set_word(int param_1,uint32_t param_2,int param_3);
uint32_t script_shutter_ctrl_get_word(int param_1,int r5_in);
uint32_t script_shutter_ctrl_data_ptr(int param_1);
bool script_shutter_ctrl_dispatch(int param_1,uint32_t param_2,uint32_t param_3);
void script_shutter_ctrl_set_arg_count(int param_1,uint32_t param_2);
uint32_t script_shutter_ctrl_get_last_status(int param_1);
uint32_t script_shutter_ctrl_on_event(cls_105b8a04 *param_1,int param_2,uint32_t param_3);
uint32_t script_shutter_ctrl_flag_to_code(uint32_t param_1,uint32_t param_2);
uint32_t script_shutter_ctrl_code_to_flag(uint32_t param_1,int param_2);
uint32_t * script_shutter_ctrl_new(cls_105b8a04 *param_1);
void script_shutter_ctrl_delete(cls_105b8a04 *param_1,uint param_2);

#endif /* K10D_SCRIPT_SHUTTER_CTRL_H */
