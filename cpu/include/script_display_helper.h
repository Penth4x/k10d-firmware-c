#ifndef K10D_SCRIPT_DISPLAY_HELPER_H
#define K10D_SCRIPT_DISPLAY_HELPER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t script_display_helper_get_instance(void);
void script_display_helper_init_layers(int *param_1,int param_2,int param_3);
void script_display_helper_enable(uint32_t *param_1);
void script_display_helper_disable(int *param_1);
void script_display_helper_clear_fb(uint32_t *param_1);
void script_display_helper_draw_text(uint32_t *param_1,uint32_t param_2,uint32_t param_3,byte *param_4, uint16_t param_5,uint16_t param_6,char param_7);
void script_display_helper_clear_lines(uint32_t *param_1,uint param_2,void *param_3,void *param_4);
void script_display_helper_report_error(uint32_t *param_1,uint32_t param_2);
uint32_t * script_display_helper_new(uint32_t *param_1);
void script_display_helper_delete(int param_1,uint param_2);

#endif /* K10D_SCRIPT_DISPLAY_HELPER_H */
