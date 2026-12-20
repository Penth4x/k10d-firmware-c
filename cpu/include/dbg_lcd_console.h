/* ---------------------------------------------------------------------------
 * dbg_lcd_console.h — DbgLcdConsole (640x480 YUV420 debug/service-menu LCD text console + 12x24 ROM font renderer), 24 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef DBG_LCD_CONSOLE_H
#define DBG_LCD_CONSOLE_H

#include "frv_intrinsics.h"
#include "structs.h"

void dbg_lcd_console_init_panel(void);
void dbg_lcd_console_init_fb_geom(void);
void dbg_lcd_console_init_fb_pools(void);
void dbg_lcd_console_flush_display(void);
void dbg_lcd_console_bind_layer_b(void);
void dbg_lcd_console_set_bg_color(uint param_1);
void dbg_lcd_console_set_mode_lcd(void);
void dbg_lcd_console_set_mode_ntsc(void);
void dbg_lcd_console_set_mode_pal(void);
void dbg_lcd_console_set_output_mode(int param_1);
void dbg_lcd_console_open(uint32_t param_1);
void dbg_lcd_console_enable_panel(void);
void dbg_lcd_console_close(void);
void dbg_lcd_console_set_cursor(uint16_t param_1,uint16_t param_2);
void dbg_lcd_console_draw_glyph(int param_1,ushort param_2,uint param_3);
void dbg_lcd_console_putc(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2);
void dbg_lcd_console_putc_at(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint16_t param_5);
void dbg_lcd_console_puts(char *param_1,uint32_t param_2,void *param_3);
void dbg_lcd_console_puts_at(uint32_t param_1,uint32_t param_2,char *param_3,uint32_t param_4, ushort param_5);
void dbg_lcd_console_printf(void *param_1,char *param_2,uint32_t param_3,void *param_4);
void dbg_lcd_console_printf_at(uint32_t param_1,uint32_t param_2,void *param_3,char *param_4, uint16_t param_5,uint16_t param_6);
void dbg_lcd_console_fill_screen(uint32_t param_1,uint32_t param_2,uint32_t param_3);
void dbg_lcd_console_fill_line(uint32_t param_1,uint param_2,uint32_t param_3,uint32_t param_4, uint16_t param_5);
void dbg_lcd_console_clear_line(uint32_t param_1,uint32_t param_2);

#endif /* DBG_LCD_CONSOLE_H */
