#ifndef K10D_TOP_LCD_CTRL_H
#define K10D_TOP_LCD_CTRL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t * top_lcd_ctrl_new(uint32_t *param_1);
void top_lcd_ctrl_delete(cls_105b6d94 *param_1,uint param_2);
uint32_t top_lcd_ctrl_init(cls_105b6d94 *param_1);
uint32_t top_lcd_ctrl_is_ready(void);
uint32_t top_lcd_ctrl_shutdown(uint32_t param_1);
uint32_t top_lcd_ctrl_on_event_noop(void);
uint32_t top_lcd_ctrl_on_cpucom_event(cls_105b6d94 *param_1,int param_2,uint32_t param_3);
uint32_t top_lcd_ctrl_on_reply_noop(void);
uint32_t top_lcd_ctrl_set_listener(void *param_1,int param_2,uint32_t param_3);
void top_lcd_ctrl_start_timer(int param_1);
void top_lcd_ctrl_stop_timer(int param_1);
void top_lcd_ctrl_set_timer_ms(int param_1,uint32_t param_2);
uint8_t top_lcd_ctrl_is_timer_expired(int param_1);
void top_lcd_ctrl_set_backlight(uint32_t param_1,uint8_t param_2,int param_3);
void top_lcd_ctrl_set_mode_flag(uint32_t param_1,uint8_t param_2);
uint32_t top_lcd_ctrl_get_mode_flag(uint32_t param_1);
void top_lcd_ctrl_set_header_fields(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void top_lcd_ctrl_set_icon_pair(uint32_t param_1,int param_2);
void top_lcd_ctrl_set_numeric_pair(uint32_t param_1,uint param_2,uint param_3);
void top_lcd_ctrl_get_numeric_pair(uint32_t param_1,ushort *param_2,ushort *param_3);
void top_lcd_ctrl_flush(int param_1);
uint32_t top_lcd_ctrl_get_pkt_x_field0(int param_1);
uint32_t top_lcd_ctrl_get_pkt_x_flags(int param_1);
uint32_t top_lcd_ctrl_get_pkt_x_field3(int param_1);
void top_lcd_ctrl_on_timer(cls_105b6d94 *param_1);
void top_lcd_ctrl_set_bitfield(int param_1,int param_2,int param_3);
int top_lcd_ctrl_get_bitfield(int param_1,int param_2);

#endif /* K10D_TOP_LCD_CTRL_H */
